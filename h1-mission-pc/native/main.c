#include "platform.h"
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
 fprintf(stderr,"Native exception %08lx at %p\n",e->ExceptionRecord->ExceptionCode,e->ExceptionRecord->ExceptionAddress);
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
 if(data!=(void *)0x83c00000u){fprintf(stderr,"Unable to reserve original data layout: %lu\n",GetLastError());return 1;}
 memcpy((void *)0x83c6a2d0u,game_initial_data,game_initial_data_size);
 relocate_callbacks((uint32_t *)0x83c6a2d0u,game_initial_data_size);
 *(H1GuiApi **)0x83c00004u=&native_gui;*(H1FileApi **)0x83c00008u=&native_files;
 *(H1SystemApi **)0x83c0000cu=&native_sys;*(H1ResourceApi **)0x83c00014u=&native_resources;
 m->host=h1_pc_open("H1 Mission - Native C / SDL2",2);if(!m->host){fprintf(stderr,"%s\n",h1_pc_error());return 1;}
 m->trace=fopen("native-trace.log","w");m->volume=99;m->screen=m->frames[0]=calloc(480*272,4);
 for(int i=0;i<64;i++)m->ctx_font[i]=12;
 if(argc>1)m->limit_ms=strtoull(argv[1],NULL,10);
 if(argc>3){m->script=fopen(argv[3],"r");if(!m->script){perror(argv[3]);return 1;}}
 if(!setjmp(m->exit_point))game_entry();
 mission_audio_close(m);
 fprintf(stderr,"SDL video=%s audio=%s\n",SDL_GetCurrentVideoDriver(),SDL_GetCurrentAudioDriver());
 fprintf(stderr,"Native C exit: ms=%llu failed=%d camera=%u,%u audio=%llu nonzero=%llu\n",(unsigned long long)h1_pc_ticks_ms(m->host),m->failed,*(uint16_t*)0x83c7941cu,*(uint16_t*)0x83c7946au,(unsigned long long)m->audio_samples,(unsigned long long)m->audio_nonzero);
 if(argc>2){SDL_Surface *s=SDL_CreateRGBSurfaceWithFormatFrom(m->screen,480,272,32,1920,SDL_PIXELFORMAT_RGB888);SDL_SaveBMP(s,argv[2]);SDL_FreeSurface(s);}
 if(m->trace)fclose(m->trace);if(m->script)fclose(m->script);
 for(unsigned i=0;i<64;i++){if(m->files[i])fclose(m->files[i]);free(m->frames[i]);}
 h1_pc_close(m->host);VirtualFree(data,0,MEM_RELEASE);return m->failed?1:0;
}
