#include "platform.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>
typedef struct MissionVoice {
    struct MissionVoice *next;
    uint32_t descriptor, frames, position, repeats;
    int16_t samples[];
} MissionVoice;
static void discard(MissionVoice **head) {
    while(*head){MissionVoice *v=*head;*head=v->next;free(v);}
}
static void mix(void *userdata,Uint8 *stream,int len) {
    PcRuntime *m=userdata;int16_t *out=(int16_t*)stream;
    for(int i=0;i<len/2;i++) {
        int sum=0;
        for(unsigned c=0;c<8;c++) {
            MissionVoice *v=m->voices[c];
            if(!v)continue;
            if(v->position==v->frames) {
                if(v->repeats==0 || --v->repeats!=0)v->position=0;
                else {m->voices[c]=v->next;free(v);v=m->voices[c];if(!v)continue;}
            }
            sum+=v->samples[v->position++];
        }
        if(sum>32767)sum=32767;
        if(sum< -32768)sum= -32768;
        out[i]=(int16_t)(sum*(int)m->volume/100);
        m->audio_samples++;if(out[i])m->audio_nonzero++;
    }
}
void mission_audio_close(PcRuntime *m) {
    if(m->audio_device){SDL_CloseAudioDevice(m->audio_device);m->audio_device=0;}
    for(unsigned i=0;i<8;i++)discard(&m->voices[i]);
}
int mission_audio(PcRuntime *m,unsigned off,uint32_t *result) {
    uint32_t a=m->arguments[0],b=m->arguments[1],c=m->arguments[2],d=m->arguments[3];*result=1;
    switch(off) {
    case 0x58: {
        if(m->audio_device)return 1;
        SDL_InitSubSystem(SDL_INIT_AUDIO);SDL_AudioSpec want={0};want.freq=(int)mission_ld32(m,a);want.format=AUDIO_S16SYS;want.channels=1;want.samples=512;want.callback=mix;want.userdata=m;
        m->audio_device=SDL_OpenAudioDevice(NULL,0,&want,NULL,0);*result=m->audio_device!=0;
        if(!*result)fprintf(stderr,"SDL audio: %s\n",SDL_GetError());
        return 1;
    }
    case 0x60:if(m->audio_device)SDL_PauseAudioDevice(m->audio_device,0);return 1;
    case 0x64:if(m->audio_device)SDL_PauseAudioDevice(m->audio_device,1);return 1;
    case 0x68:mission_audio_close(m);return 1;
    case 0x44:*result=m->volume;return 1;
    case 0x40:if(m->audio_device)SDL_LockAudioDevice(m->audio_device);m->volume=a>100?100:a;if(m->audio_device)SDL_UnlockAudioDevice(m->audio_device);return 1;
    case 0x50:return 1;
    case 0x54:
        if(m->audio_device)SDL_LockAudioDevice(m->audio_device);
        for(unsigned i=0;i<8;i++)for(MissionVoice **p=&m->voices[i];*p;) {
            if((*p)->descriptor==a){MissionVoice *v=*p;*p=v->next;free(v);}else p=&(*p)->next;
        }
        if(m->audio_device)SDL_UnlockAudioDevice(m->audio_device);
        return 1;
    case 0x5c: {
        if(a>=8){*result=0;return 1;}
        MissionVoice *v=NULL;
        if(b) {
            uint32_t p=mission_ld32(m,b),bytes=mission_ld32(m,b+4);
            if(!p||bytes<2||bytes>0x2000000){*result=0;return 1;}
            v=malloc(sizeof(*v)+bytes);if(!v){*result=0;return 1;}
            *v=(MissionVoice){NULL,b,bytes/2,0,c};memcpy(v->samples,mission_ptr(m,p,bytes),bytes);
        }
        if(m->audio_device)SDL_LockAudioDevice(m->audio_device);
        if(!b||(d&1))discard(&m->voices[a]);
        if(v){MissionVoice **p=&m->voices[a];while(*p)p=&(*p)->next;*p=v;}
        if(m->audio_device)SDL_UnlockAudioDevice(m->audio_device);
        return 1;
    }
    default:return 0;
    }
}
