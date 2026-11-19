"""Migrate the already validated SDL adapter to the named platform module."""
from pathlib import Path
import argparse
import re
from native_api_symbols import APIS
from organize_native import replace_identifiers, write

ROOT=Path(__file__).resolve().parents[1]
PLATFORM_NAMES={
    'PcRuntime':'SdlGameRuntime','platform':'g_sdl_runtime',
    'mission_ptr':'native_pointer','mission_ld8':'native_read_u8',
    'mission_ld16':'native_read_u16','mission_ld32':'native_read_u32',
    'mission_st8':'native_write_u8','mission_st16':'native_write_u16',
    'mission_st32':'native_write_u32','mission_alloc':'native_allocate',
    'mission_free':'native_release','mission_fault':'runtime_fail',
    'mission_pump':'sdl_pump_events','mission_graphics':'sdl_graphics_dispatch',
    'mission_present':'sdl_present_frame','mission_text_dialog':'sdl_text_input_dialog',
    'mission_to_gbk':'text_utf8_to_gbk','mission_audio':'sdl_audio_dispatch',
    'mission_audio_close':'sdl_audio_shutdown','platform_call':'sdl_api_call',
    'platform_invoke':'sdl_api_dispatch',
}


def main():
    parser=argparse.ArgumentParser();parser.add_argument('--source',type=Path,required=True)
    parser.add_argument('--output',type=Path,required=True,help='Empty scratch directory for the platform migration snapshot');args=parser.parse_args()
    out=args.output.resolve()
    if out.is_relative_to((ROOT/'native').resolve()) or (out.exists() and any(out.iterdir())):
        raise SystemExit('The maintained modules must be edited directly; migration requires an empty scratch directory')
    header=['#ifndef MISSION_API_TABLES_H','#define MISSION_API_TABLES_H','#include <stdint.h>',
            '/* Typed host services retain the original 32-bit table offsets. */']
    wrappers=['#include "platform/runtime.h"','#include "platform/api_tables.h"']
    original=(args.source/'recovered/native_apis.h').read_text()
    for table,struct_name,instance,namespace in [('gui','H1GuiApi','native_gui',0),
            ('system','H1SystemApi','native_sys',2),('files','H1FileApi','native_files',1),
            ('resources','H1ResourceApi','native_resources',4)]:
        body=re.search(r'typedef struct '+struct_name+r' \{(.*?)\} '+struct_name,original,re.S)[1]
        entries=[]
        for entry in re.finditer(r'uint32_t \(\*api_([0-9a-f]+)\)\((.*?)\);',body):
            offset=int(entry[1],16);contract=APIS[table,offset]
            count=0 if entry[2]=='void' else entry[2].count(',')+1
            roles=contract['parameters'][:count]
            roles+=['reserved_'+str(i) for i in range(len(roles),count)]
            parameters=', '.join('uint32_t '+role for role in roles) or 'void'
            fn_type=struct_name+'_'+contract['name']+'_Fn'
            header+=['/** '+contract['summary']+' */',f'typedef uint32_t {fn_type}({parameters});']
            wrapper='sdl_'+table+'_'+contract['name']
            values=','.join(roles) or '0'
            wrappers+=['/** '+contract['summary']+' */',f'static uint32_t {wrapper}({parameters})',
                       '{',f'    const uint32_t arguments[12]={{{values}}};',
                       f'    return sdl_api_call({namespace},0x{offset:x},arguments);','}']
            entries.append((offset,contract['name'],fn_type,wrapper))
        header+=['',f'typedef struct {struct_name} {{'];cursor=0
        for offset,name,fn_type,wrapper in entries:
            if offset>cursor:header.append(f'    uint8_t reserved_{cursor:x}[{offset-cursor}];')
            header.append(f'    {fn_type} *{name};');cursor=offset+4
        header+=[f'}} {struct_name};',f'extern {struct_name} {instance};','']
        wrappers+=[f'{struct_name} {instance}={{']+[f'    .{name}={wrapper},' for _,name,_,wrapper in entries]+['};','']
    header.append('#endif');write(out/'api_tables.h','\n'.join(header));write(out/'api_tables.c','\n'.join(wrappers))
    platform_header=(args.source/'platform.h').read_text()
    platform_header=replace_identifiers(platform_header,PLATFORM_NAMES).replace('PLATFORM_H','MISSION_SDL_RUNTIME_H')
    write(out/'runtime.h',platform_header)
    for name in ['graphics','audio','services']:
        text=(args.source/(name+'.c')).read_text(encoding='utf-8').replace('#include "platform.h"','#include "platform/runtime.h"')
        write(out/(name+'.c'),replace_identifiers(text,PLATFORM_NAMES))
    # Graphics probe exercises the same adapter through its public C interface.
    probe=(ROOT/'tests/native_graphics.c').read_text(encoding='utf-8').replace('#include "platform.h"','#include "platform/runtime.h"')
    write(out/'native_graphics_probe.c',replace_identifiers(probe,PLATFORM_NAMES))
    print('Wrote named SDL API tables and platform modules')


if __name__=='__main__':main()
