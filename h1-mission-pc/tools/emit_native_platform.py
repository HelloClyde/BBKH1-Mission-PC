"""Adapt the SDL services to typed C calls, with no CPU/register interface."""
from pathlib import Path
import re
import argparse
ROOT=Path(__file__).resolve().parents[1]
parser=argparse.ArgumentParser(description='Historical flat platform snapshot; not the maintained module tree')
parser.add_argument('--out',type=Path,required=True)
OUT=parser.parse_args().out.resolve()
if OUT.is_relative_to((ROOT/'native').resolve()) or (OUT.exists() and any(OUT.iterdir())):
    raise SystemExit('Use an empty scratch directory outside the maintained native source tree')
OUT.mkdir(parents=True,exist_ok=True)

header='''#ifndef PLATFORM_H
#define PLATFORM_H
#include <stdint.h>
#include <stdio.h>
#include <setjmp.h>
#include "h1_pc.h"
typedef struct PcRuntime {
 H1Pc *host; FILE *files[64], *trace; uint32_t seen[5][1024];
 uint64_t limit_ms; int quit,failed; uint32_t timer_ms,next_timer;
 uint32_t *screen,*frames[64],ctx_fg[64],ctx_bg[64],ctx_font[64],rng;
 uint32_t fg,bg,font,events[64][3],event_read,event_write;
 FILE *script;unsigned script_ms,script_down,script_code;
 uint32_t audio_device,volume;struct MissionVoice *voices[8];
 uint64_t audio_samples,audio_nonzero; const uint32_t *arguments;
 jmp_buf exit_point;
} PcRuntime;
extern PcRuntime platform;
uint32_t platform_call(unsigned table,unsigned offset,const uint32_t *arguments);
uint32_t platform_invoke(PcRuntime *,unsigned,unsigned,const uint32_t *);
uint8_t *mission_ptr(PcRuntime *,uint32_t,uint32_t);
uint8_t mission_ld8(PcRuntime *,uint32_t);uint16_t mission_ld16(PcRuntime *,uint32_t);uint32_t mission_ld32(PcRuntime *,uint32_t);
void mission_st8(PcRuntime *,uint32_t,uint32_t);void mission_st16(PcRuntime *,uint32_t,uint32_t);void mission_st32(PcRuntime *,uint32_t,uint32_t);
uint32_t mission_alloc(PcRuntime *,uint32_t);void mission_free(PcRuntime *,uint32_t);
uint32_t mission_fault(PcRuntime *,uint32_t,const char *);
void mission_pump(PcRuntime *);int mission_graphics(PcRuntime *,unsigned,uint32_t *);void mission_present(PcRuntime *);
uint32_t mission_text_dialog(PcRuntime *,uint32_t,uint32_t,uint32_t);char *mission_to_gbk(const char *);
int mission_audio(PcRuntime *,unsigned,uint32_t *);void mission_audio_close(PcRuntime *);
#endif
'''
(OUT/'platform.h').write_text(header)
for name in ['graphics.c','audio.c','services.c']:
    s=(ROOT/'legacy/src'/name).read_text(encoding='utf-8').replace('#include "mission.h"','#include "platform.h"')
    s=re.sub(r'\bMission\b','PcRuntime',s).replace('m->pc','0')
    if name=='graphics.c':
        s=re.sub(r'static uint32_t arg\(.*?\n', 'static uint32_t arg(PcRuntime *m,unsigned n) { return m->arguments[n]; }\n',s,count=1)
        s=s.replace('(uint32_t)((uint8_t*)m->frames[a]-m->ram)+0x80000000u','(uint32_t)(uintptr_t)m->frames[a]')
        s=s.replace('(uint32_t)((uint8_t*)m->screen-m->ram)+0x80000000u','(uint32_t)(uintptr_t)m->screen')
    if name=='services.c':
        start=s.index('uint32_t mission_service(')
        end=s.index('    if(!m->seen',start)
        s=s[:start]+'''uint32_t platform_invoke(PcRuntime *m,unsigned t,unsigned off,const uint32_t *args) {
    m->arguments=args;
    uint32_t a=args[0],b=args[1],c=args[2],d=args[3],v=0;
'''+s[end:]
        s=s.replace('r[31]','0').replace('mission_ld32(m,r[29]+16)','args[4]').replace('mission_ld32(m,r[29]+20)','args[5]')
        s=s.replace('return mission_fault(m,pc,','return mission_fault(m,0,')
        s=s.replace('    r[2]=v; return 0;','    return v;')
        s=s.replace('ra=%08x args=', 'args=').replace('t,off,0,a,b,c,d,', 't,off,a,b,c,d,').replace(' stack=', ' more=')
    if name=='audio.c':
        s=s.replace('m->r[4]','m->arguments[0]').replace('m->r[5]','m->arguments[1]').replace('m->r[6]','m->arguments[2]').replace('m->r[7]','m->arguments[3]')
    (OUT/name).write_text(s,encoding='utf-8')

(OUT/'memory.c').write_text('''#include "platform.h"
#include <stdlib.h>
uint8_t *mission_ptr(PcRuntime *m,uint32_t a,uint32_t n){(void)m;(void)n;return (uint8_t *)(uintptr_t)a;}
uint8_t mission_ld8(PcRuntime *m,uint32_t a){return *mission_ptr(m,a,1);}
uint16_t mission_ld16(PcRuntime *m,uint32_t a){uint8_t *p=mission_ptr(m,a,2);return p[0]|p[1]<<8;}
uint32_t mission_ld32(PcRuntime *m,uint32_t a){uint8_t *p=mission_ptr(m,a,4);return p[0]|p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
void mission_st8(PcRuntime *m,uint32_t a,uint32_t v){*mission_ptr(m,a,1)=(uint8_t)v;}
void mission_st16(PcRuntime *m,uint32_t a,uint32_t v){uint8_t *p=mission_ptr(m,a,2);p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);}
void mission_st32(PcRuntime *m,uint32_t a,uint32_t v){uint8_t *p=mission_ptr(m,a,4);for(int i=0;i<4;i++)p[i]=(uint8_t)(v>>(i*8));}
uint32_t mission_alloc(PcRuntime *m,uint32_t size){(void)m;return (uint32_t)(uintptr_t)malloc(size);}
void mission_free(PcRuntime *m,uint32_t pointer){(void)m;free((void *)(uintptr_t)pointer);}
uint32_t mission_fault(PcRuntime *m,uint32_t where,const char *why){fprintf(stderr,"Native runtime error %08x: %s\\n",where,why);m->failed=1;longjmp(m->exit_point,1);}
void native_trap(unsigned n){mission_fault(&platform,n,"invalid arithmetic");}
uint32_t platform_call(unsigned t,unsigned off,const uint32_t *args){uint32_t v=platform_invoke(&platform,t,off,args);if(platform.quit)longjmp(platform.exit_point,1);return v;}
''')

(OUT/'main.c').write_text('''#include "platform.h"
#include "recovered/recovered.h"
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#include <windows.h>
PcRuntime platform;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size,game_function_count;
typedef struct {uint32_t original;code *native;} FunctionRelocation;
extern const FunctionRelocation game_functions[];
static LONG WINAPI crash_report(EXCEPTION_POINTERS *e){
 fprintf(stderr,"Native exception %08lx at %p\\n",e->ExceptionRecord->ExceptionCode,e->ExceptionRecord->ExceptionAddress);
 fflush(NULL);ExitProcess(1);return EXCEPTION_EXECUTE_HANDLER;
}
static void relocate_callbacks(uint32_t *data,size_t bytes){
 for(size_t i=0;i<bytes/4;i++)for(unsigned j=0;j<game_function_count;j++)
  if(data[i]==game_functions[j].original){data[i]=(uint32_t)(uintptr_t)game_functions[j].native;break;}
}
int main(int argc,char **argv){
 SetErrorMode(SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);SetUnhandledExceptionFilter(crash_report);
 PcRuntime *m=&platform;
 void *data=VirtualAlloc((void *)0x83c00000u,0xe0000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
 if(data!=(void *)0x83c00000u){fprintf(stderr,"Unable to reserve original data layout: %lu\\n",GetLastError());return 1;}
 memcpy((void *)0x83c6a2d0u,game_initial_data,game_initial_data_size);
 relocate_callbacks((uint32_t *)0x83c6a2d0u,game_initial_data_size);
 *(H1GuiApi **)0x83c00004u=&native_gui;*(H1FileApi **)0x83c00008u=&native_files;
 *(H1SystemApi **)0x83c0000cu=&native_sys;*(H1ResourceApi **)0x83c00014u=&native_resources;
 m->host=h1_pc_open("H1 Mission - Native C / SDL2",2);if(!m->host){fprintf(stderr,"%s\\n",h1_pc_error());return 1;}
 m->trace=fopen("native-trace.log","w");m->volume=99;m->screen=m->frames[0]=calloc(480*272,4);
 for(int i=0;i<64;i++)m->ctx_font[i]=12;
 if(argc>1)m->limit_ms=strtoull(argv[1],NULL,10);
 if(argc>3){m->script=fopen(argv[3],"r");if(!m->script){perror(argv[3]);return 1;}}
 if(!setjmp(m->exit_point))game_entry();
 mission_audio_close(m);
 fprintf(stderr,"SDL video=%s audio=%s\\n",SDL_GetCurrentVideoDriver(),SDL_GetCurrentAudioDriver());
 fprintf(stderr,"Native C exit: ms=%llu failed=%d camera=%u,%u audio=%llu nonzero=%llu\\n",(unsigned long long)h1_pc_ticks_ms(m->host),m->failed,*(uint16_t*)0x83c7941cu,*(uint16_t*)0x83c7946au,(unsigned long long)m->audio_samples,(unsigned long long)m->audio_nonzero);
 if(argc>2){SDL_Surface *s=SDL_CreateRGBSurfaceWithFormatFrom(m->screen,480,272,32,1920,SDL_PIXELFORMAT_RGB888);SDL_SaveBMP(s,argv[2]);SDL_FreeSurface(s);}
 if(m->trace)fclose(m->trace);if(m->script)fclose(m->script);
 for(unsigned i=0;i<64;i++){if(m->files[i])fclose(m->files[i]);free(m->frames[i]);}
 h1_pc_close(m->host);VirtualFree(data,0,MEM_RELEASE);return m->failed?1:0;
}
''')
print('Emitted direct SDL/C platform, without CPU state or program-counter dispatch')
