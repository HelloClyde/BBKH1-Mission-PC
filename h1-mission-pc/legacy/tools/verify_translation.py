"""Differentially check the C instruction emitter against Unicorn MIPS32.

Exercises real loads/stores, unaligned pairs, HI/LO, conditional moves,
branches (including likely branches) and delay slots with deterministic inputs.
"""
import ctypes
import json
import os
from pathlib import Path
import random
import struct
import shutil
import subprocess
import sys
from translate import instruction, BASE
from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_MIPS32, UC_MODE_LITTLE_ENDIAN
from unicorn.mips_const import UC_MIPS_REG_0, UC_MIPS_REG_HI, UC_MIPS_REG_LO, UC_MIPS_REG_PC

ROOT=Path(__file__).resolve().parents[1]
OUT=ROOT.parent/'build/h1-mission-pc/translation-check'
OUT.mkdir(parents=True,exist_ok=True)
rng=random.Random(0x9588)
cases=[]
for fn in [0,2,3,4,6,7,8,9,10,11,16,17,18,19,24,25,26,27,32,33,34,35,36,37,38,39,42,43]:
    for sh in ([0,1,16,31] if fn in (0,2,3) else [0]):
        rs,rt,rd=8,9,10
        if fn in (0,2,3,16,18):rs=0
        if fn in (8,9,16,17,18,19):rt=0
        if fn in (8,17,19,24,25,26,27):rd=0
        if fn==9:rd=31
        cases.append((rs<<21|rt<<16|rd<<11|sh<<6|fn,False))
for op in [2,3,4,5,6,7,8,9,10,11,12,13,14,15,20,21,22,23,32,33,34,35,36,37,38,40,41,42,43,46]:
    for imm in ([0,1,2,3] if op in (34,38,42,46) else [0,4,0xfffc]):
        w=op<<26|8<<21|9<<16|imm
        if op in (6,7,22,23):w=op<<26|8<<21|imm
        if op in (2,3): w=op<<26|((BASE+64)>>2&0x3ffffff)
        cases.append((w,op>=32))
for rt in [0,1,2,3,16,17,18,19]:cases.append((1<<26|8<<21|rt<<16|3,False))
for fn in [2,32,33]:cases.append((28<<26|8<<21|(9<<16 if fn==2 else 0)|10<<11|fn,False))
delay='r[11] = r[11] + 7u;'
lines=['#include "mission.h"','#include <string.h>',
       '__declspec(dllexport) void probe(unsigned id,uint32_t *state,uint8_t *ram) {',
       'Mission m0={0}; Mission *m=&m0;uint32_t *r=m->r;memcpy(r,state,128);m->hi=state[32];m->lo=state[33];m->ram=ram;uint32_t next=0x83c00024u;',
       'switch(id) {']
for i,(w,_) in enumerate(cases):
    v=instruction(w,BASE);lines.append(f'case {i}: {{')
    if isinstance(v,str):lines.append(v)
    elif v[0]=='jump':
        lines.append(f'next={v[1]};')
        if v[2]:lines.append(f'r[{v[2]}]=0x{BASE+8:08x}u;')
        lines.append(delay)
    else:
        _,cond,target,likely,link=v
        lines.append(f'int taken=({cond});')
        if link:lines.append(f'r[31]=0x{BASE+8:08x}u;')
        lines.append(f'if(taken){{{delay}}}' if likely else delay)
        lines.append(f'next=taken?0x{target:08x}u:0x{BASE+8:08x}u;')
    lines.append('break;}')
lines+=['}memcpy(state,r,128);state[32]=m->hi;state[33]=m->lo;state[34]=next;}']
(OUT/'probe.c').write_text('\n'.join(lines))
compiler=os.environ.get('MISSION_CC') or shutil.which('gcc')
if not compiler:raise SystemExit('Set MISSION_CC or put GCC on PATH')
gcc=Path(compiler)
subprocess.run([str(gcc),'-shared','-O1','-I'+str(ROOT/'src'),'-I'+str(ROOT.parent/'h1-sdl-runtime/include'),str(OUT/'probe.c'),str(ROOT/'src/memory.c'),'-o',str(OUT/'probe.dll')],check=True)
lib=ctypes.CDLL(str(OUT/'probe.dll'));lib.probe.argtypes=[ctypes.c_uint,ctypes.POINTER(ctypes.c_uint32),ctypes.c_void_p]
ram=(ctypes.c_uint8*0x4000000)()
u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN);u.mem_map(0,0x4000000)
count=0
for idx,(w,mem) in enumerate(cases):
    for iteration in range(32):
        state=(ctypes.c_uint32*35)(*[rng.getrandbits(32) for _ in range(35)])
        state[0]=0
        if mem:state[8]=0x80020100
        if w>>26==0 and w&63 in (8,9):state[8]=BASE+64
        if iteration<4:
            state[8]=[0,1,0xffffffff,0x80000000][iteration] if not mem and not(w>>26==0 and w&63 in (8,9)) else state[8]
            state[9]=[0,1,0xffffffff,0x7fffffff][iteration]
        if w>>26==0 and w&63 in (26,27) and state[9]==0:state[9]=1
        if w>>26==8 or w>>26==0 and w&63 in (32,34):state[8]=123456;state[9]=76543
        for r in range(32):u.reg_write(UC_MIPS_REG_0+r,state[r])
        u.reg_write(UC_MIPS_REG_HI,state[32]);u.reg_write(UC_MIPS_REG_LO,state[33])
        data=rng.randbytes(512);ctypes.memmove(ctypes.addressof(ram)+0x20000,data,len(data));u.mem_write(0x20000,data)
        u.mem_write(BASE-0x80000000,struct.pack('<II',w,0x256b0007))
        u.ctl_remove_cache(BASE,BASE+0x100)
        try:u.emu_start(BASE,BASE+0x100,count=1)
        except Exception as ex:raise RuntimeError(f'Unicorn word={w:08x} case={idx} iteration={iteration}') from ex
        lib.probe(idx,state,ram)
        expected=[u.reg_read(UC_MIPS_REG_0+r) for r in range(32)]+[u.reg_read(UC_MIPS_REG_HI),u.reg_read(UC_MIPS_REG_LO),u.reg_read(UC_MIPS_REG_PC)]
        if list(state)!=expected or bytes(ram[0x20000:0x20200])!=bytes(u.mem_read(0x20000,512)):
            diffs=[(r,hex(a),hex(b)) for r,(a,b) in enumerate(zip(state,expected)) if a!=b]
            raise AssertionError(f'word={w:08x} case={idx} iteration={iteration} differences={diffs}')
        count+=1
report={'engine':'Unicorn MIPS32 little endian','templates':len(cases),'cases_passed':count,'seed':'0x9588','checks':['GPR','HI/LO','PC','512-byte memory region','branch delay slots','branch likely annulment']}
(ROOT.parent/'evidence/translation-check.json').write_text(json.dumps(report,indent=2)+'\n')
print(json.dumps(report))
