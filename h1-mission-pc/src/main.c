#include "mission.h"
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
int main(int argc, char **argv) {
    Mission m = {0};
    m.ram = calloc(1, 0x4000000);
    if (!m.ram) return 1;
    m.trace = fopen("mission-trace.log", "w");
    m.volume=99;
    m.screen=(uint32_t*)mission_ptr(&m,0x80800000,480*272*4); m.frames[0]=m.screen;m.font=12;
    for(int i=0;i<64;i++)m.ctx_font[i]=12;
    m.host = h1_pc_open("H1 Mission - C / SDL2", 2);
    if (!m.host) { fprintf(stderr,"%s\n",h1_pc_error()); return 1; }
    FILE *f = fopen("mission.bin", "rb");
    if (!f) { fprintf(stderr,"mission.bin missing; run from the packaged directory\n"); return 1; }
    size_t n=fread(mission_ptr(&m,0x83c00020,0x100000),1,0x100000,f); fclose(f);
    if(n!=496500) { fprintf(stderr,"Unexpected image length %zu\n",n); return 1; }
    for(unsigned t=0;t<5;t++) {
        mission_st32(&m,0x83c00004+t*4,0x80010000+t*0x1000);
        for(unsigned i=0;i<0x1000;i+=4)mission_st32(&m,0x80010000+t*0x1000+i,0x90000000+t*0x1000+i);
    }
    m.r[29]=0x83efff00; m.r[31]=0; m.pc=0x83c00020; m.heap=0x81000000;
    if(argc>1)m.limit_ms=strtoull(argv[1],NULL,10);
    if(argc>3) { m.script=fopen(argv[3],"r");if(!m.script){perror(argv[3]);return 1;}m.script_ms=0; }
    while(m.pc && !m.quit) {
        m.pc=mission_dispatch(&m,m.pc); m.r[0]=0; m.blocks++;
        if(!(m.blocks&4095)) {
            SDL_PumpEvents();
            if(m.limit_ms && h1_pc_ticks_ms(m.host)>=m.limit_ms)m.quit=1;
        }
    }
    fprintf(stderr,"exit pc=%08x blocks=%llu ms=%llu failed=%d\n",m.pc,(unsigned long long)m.blocks,(unsigned long long)h1_pc_ticks_ms(m.host),m.failed);
    fprintf(stderr,"WORLD camera=%u,%u\n",mission_ld16(&m,0x83c7941c),mission_ld16(&m,0x83c7946a));
    mission_audio_close(&m);
    fprintf(stderr,"SDL video=%s audio=%s samples=%llu nonzero=%llu\n",SDL_GetCurrentVideoDriver(),SDL_GetCurrentAudioDriver(),(unsigned long long)m.audio_samples,(unsigned long long)m.audio_nonzero);
    if(argc>2) {
        /* Guest pixels are 0x00RRGGBB: the high byte is unused, not alpha. */
        SDL_Surface *shot=SDL_CreateRGBSurfaceWithFormatFrom(m.screen,480,272,32,480*4,SDL_PIXELFORMAT_RGB888);
        SDL_SaveBMP(shot,argv[2]);SDL_FreeSurface(shot);
    }
    if(m.trace)fclose(m.trace);
    for(unsigned i=1;i<64;i++)if(m.files[i])fclose(m.files[i]);
    if(m.script)fclose(m.script);
    h1_pc_close(m.host);free(m.ram); return m.failed ? 1:0;
}
