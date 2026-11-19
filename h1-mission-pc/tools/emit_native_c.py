"""Turn the typed function recovery into a directly compiled native C project.

There is no instruction decoder, register file, program counter or block
dispatcher in this backend. Legacy addresses describe the original data ABI.
"""
from pathlib import Path
import argparse
import re
import struct

ROOT=Path(__file__).resolve().parents[1]
TEXT_END=0x83c6a2d0
NAMES={0x83c00020:'game_entry',0x83c00050:'game_initialize',0x83c1c5dc:'game_run',
       0x83c164d0:'game_session_loop',0x83c17290:'title_menu_run',
       0x83c15f54:'ui_draw_tooltip',0x83c1c6f0:'resource_load',
       0x83c1c854:'resource_allocate',0x83c1c8b0:'resource_read',
       0x83c1daf8:'resource_draw',0x83c1dcc4:'resource_draw_blended',
       0x83c1da20:'resource_release',0x83c1da80:'resources_release_all',
       0x83c2bdc0:'map_sync_viewport',0x83c3c110:'audio_play_sample'}

def write_output(path,text):
    data=('\n'.join(line.rstrip() for line in text.splitlines()).rstrip()+'\n').encode('utf-8')
    if not path.exists() or path.read_bytes()!=data:path.write_bytes(data)

def rename(s):
    return re.sub(r'FUN_([0-9a-f]{8})',lambda m:NAMES.get(int(m[1],16),'game_'+m[1]),s)

def api_tables(java):
    definitions={}
    for name in ('gui','sys'):
        block=re.search(r'int\[\]\[\] '+name+r'=\{(.*?)\};',java,re.S)[1]
        definitions[name]=[(int(a,16),int(n)) for a,n in re.findall(r'\{0x([0-9a-f]+),(\d+)\}',block)]
    definitions['files']=[(0x48,2)];definitions['resources']=[(0x94,2)]
    return definitions

def compile_text(s):
    s=rename(s)
    # This firmware flush operation ignores its historical optional arguments.
    s=s.replace('api_8f8)()', 'api_8f8)(0,0)')
    # Ghidra's byte-piece notation becomes an explicit little-endian lvalue.
    s=re.sub(r'(\w+(?:\[[^\]\n]+\])?)\._(\d+)_(\d+)_',
             lambda m:f'FIELD{m[3]}({m[1]},{m[2]})',s)
    return s

def recover_stack_layout(s):
    """Keep adjacent address-taken locals in their actual C storage layout.

    The decompiler may split a 16-byte output structure into four independent
    locals. A single aligned C frame preserves aliasing for that output API;
    compiler temporaries and all function calls still use the native ABI.
    """
    declarations=list(re.finditer(
        r'^  ((?:undefined[12348]?|uint|int|char|byte|uchar|ushort|short|ulonglong|longlong|ulong|long|float|double|bool|code|H1\w+)[ *]+)(local_[0-9a-f]+|\w+Stack_[0-9a-f]+)[ ]*(\[\d+\])?;',s,re.M))
    if not declarations:return s
    frame_size=max(int(m[2].rsplit('_',1)[1],16) for m in declarations)
    aliases={}
    for m in declarations:
        offset=frame_size-int(m[2].rsplit('_',1)[1],16)
        typ=m[1].strip()
        cast=f'{typ} (*){m[3]}' if m[3] else f'{typ} *'
        aliases[m[2]]=f'(*({cast})(native_locals+{offset}))'
    for m in reversed(declarations):s=s[:m.start()]+s[m.end():]
    # Include a small tail for aligned structures whose last field was split.
    s=s.replace('{','{\n  _Alignas(16) byte native_locals['+str(frame_size+16)+'];',1)
    return re.sub(r'\b(?:local_[0-9a-f]+|\w+Stack_[0-9a-f]+)\b',lambda m:aliases.get(m[0],m[0]),s)

def main():
    p=argparse.ArgumentParser();p.add_argument('recovery',type=Path);p.add_argument('--image',type=Path,required=True)
    p.add_argument('--out',type=Path,required=True,help='Empty scratch output directory; never native/')
    a=p.parse_args();out=a.out.resolve()
    if out.is_relative_to((ROOT/'native').resolve()) or (out.exists() and any(out.iterdir())):
        raise SystemExit('Use an empty scratch directory outside the maintained native source tree')
    out.mkdir(parents=True,exist_ok=True)
    apis=api_tables((ROOT/'tools/TypeMissionApis.java').read_text())
    table_names={'gui':'H1GuiApi','sys':'H1SystemApi','files':'H1FileApi','resources':'H1ResourceApi'}
    api=['#ifndef NATIVE_APIS_H','#define NATIVE_APIS_H','#include <stdint.h>']
    wrappers=['#include "platform.h"','#include "native_apis.h"']
    for table,entries in apis.items():
        table_id={'gui':0,'files':1,'sys':2,'resources':4}[table]
        api.append(f'typedef struct {table_names[table]} {{')
        cursor=0
        for off,n in sorted(entries):
            if off>cursor:api.append(f'uint8_t reserved_{cursor:x}[{off-cursor}];')
            params=', '.join('uint32_t argument'+str(i) for i in range(n)) or 'void'
            api.append(f'uint32_t (*api_{off:x})({params});')
            args=','.join('argument'+str(i) for i in range(n)) or '0'
            wrappers.append(f'static uint32_t {table}_{off:x}({params}) {{ const uint32_t args[12]={{{args}}}; return platform_call({table_id},0x{off:x},args); }}')
            cursor=off+4
        api.append(f'}} {table_names[table]};')
        wrappers.append(f'{table_names[table]} native_{table} = {{')
        wrappers += [f'.api_{off:x} = {table}_{off:x},' for off,n in sorted(entries)]
        wrappers.append('};')
        api.append(f'extern {table_names[table]} native_{table};')
    typedefs=[]
    for table,entries in apis.items():
        for off,n in entries:
            params=', '.join('uint32_t' for _ in range(n)) or 'void'
            typedefs.append(f'typedef uint32_t {table_names[table]}_{off:x}({params});')
    api[3:3]=typedefs
    api+=['#endif'];write_output(out/'native_apis.h','\n'.join(api)+'\n')
    write_output(out/'native_apis.c','\n'.join(wrappers)+'\n')

    types=['#ifndef RECOVERED_TYPES_H','#define RECOVERED_TYPES_H',
           '#include <stdint.h>','#include <stdbool.h>','#include <stddef.h>','#include "native_apis.h"',
           'typedef uint8_t undefined,undefined1,byte,uchar; typedef uint16_t undefined2,ushort; typedef uint32_t undefined3,undefined4,uint,ulong; typedef uint64_t undefined8,ulonglong; typedef int64_t longlong; typedef uint32_t code();',
           'typedef struct __attribute__((packed)) { unsigned value:24; } packed24;',
           '#define FIELD1(v,n) (*(uint8_t *)((uint8_t *)&(v)+(n)))',
           '#define FIELD2(v,n) (*(uint16_t *)((uint8_t *)&(v)+(n)))',
           '#define FIELD3(v,n) (((packed24 *)((uint8_t *)&(v)+(n)))->value)',
           '#define FIELD4(v,n) (*(uint32_t *)((uint8_t *)&(v)+(n)))',
           '#define FIELD8(v,n) (*(uint64_t *)((uint8_t *)&(v)+(n)))',
           'void native_trap(unsigned reason);', '#define trap(n) native_trap(n)']
    concat=set()
    overrides=ROOT/'tools/recovery-overrides'
    recovered={f.name:f for f in a.recovery.glob('FUN_*.c')}
    recovered.update({f.name:f for f in overrides.glob('FUN_*.c')})
    recovered_files=list(recovered.values())
    for line in (a.recovery/'functions.tsv').read_text().splitlines():
        if '\tFAILED\t' in line and f'FUN_{line.split(chr(9))[0]}.c' not in recovered:
            raise RuntimeError('Unresolved recovery failure: '+line)
    expected={rename(f.stem)+'.c' for f in recovered_files}
    for f in out.glob('game_*.c'):
        if f.name not in expected:f.unlink()
    for f in recovered_files:
        text=f.read_text();concat.update(re.findall(r'CONCAT(\d)(\d)',text))
        generated='#include "recovered.h"\n'+recover_stack_layout(compile_text(text))
        if '(*(code *)(&PTR_LAB_' in generated or 'Could not recover jumptable' in generated:
            raise RuntimeError('Unresolved code-address jump in '+f.name)
        write_output(out/(rename(f.stem)+'.c'),generated)
    for hi,lo in sorted(concat):
        h,l=int(hi),int(lo);cast='uint64_t' if h+l>4 else 'uint32_t'
        mask=(1<<(l*8))-1
        types.append(f'#define CONCAT{hi}{lo}(a,b) ((({cast})(a)<<{l*8}) | (({cast})(b)&0x{mask:x}u))')
    types.append('#endif');write_output(out/'recovered_types.h','\n'.join(types)+'\n')

    globs=['#ifndef RECOVERED_GLOBALS_H','#define RECOVERED_GLOBALS_H']
    global_rows=(a.recovery/'globals.tsv').read_text().splitlines()+(overrides/'globals.tsv').read_text().splitlines()
    for row in global_rows:
        name,address,size,typ=row.split('\t',3)
        name=re.sub(r'[^A-Za-z0-9_]','_',name)
        if not re.fullmatch('[0-9a-fA-F]+',address):continue
        typ=typ.replace(' *32',' *')
        # The shared global is a bytecode cursor, even when an early clear
        # makes Ghidra infer a scalar before its dereferencing uses.
        if name=='DAT_83c79480':typ='uchar *'
        if typ=='string':expr=f'((char *)0x{address}u)'
        else:expr=f'(*({typ} *)0x{address}u)'
        globs.append(f'#define {name} {expr}')
        if name.startswith('DAT_'):
            globs.append(f'#define _{name} (*(uint32_t *)0x{address}u)')
    globs.append('#define uRam83c78ac8 (*(uint32_t *)0x83c78ac8u)')
    globs.append('#endif');write_output(out/'recovered_globals.h','\n'.join(globs)+'\n')
    prototypes='\n'.join(line for line in (a.recovery/'prototypes.h').read_text().splitlines() if '::' not in line)
    prototypes+='\n'+(overrides/'prototypes.h').read_text()
    write_output(out/'recovered.h','#include "recovered_types.h"\n#include "recovered_globals.h"\n'+compile_text(prototypes))

    image=a.image.read_bytes();offset=TEXT_END-0x83c00020;data=image[offset:]
    data_c=['#include <stdint.h>',f'const uint8_t game_initial_data[{len(data)}]={{']
    data_c += [','.join(f'0x{x:02x}' for x in data[i:i+24])+',' for i in range(0,len(data),24)]
    data_c+=['};',f'const uint32_t game_initial_data_size={len(data)};']
    write_output(out/'initial_data.c','\n'.join(data_c)+'\n')
    reloc=['#include "recovered.h"','typedef struct {uint32_t original;code *native;} FunctionRelocation;', 'const FunctionRelocation game_functions[]={']
    for f in recovered_files:
        address=f.stem[4:]
        reloc.append(f'{{0x{address}u,(code *){rename(f.stem)}}},')
    reloc+=['};','const uint32_t game_function_count=sizeof(game_functions)/sizeof(game_functions[0]);']
    write_output(out/'relocations.c','\n'.join(reloc)+'\n')
    print(f'Emitted {len(list(out.glob("game_*.c")))} native functions and named entry points into {out}')

if __name__=='__main__':main()
