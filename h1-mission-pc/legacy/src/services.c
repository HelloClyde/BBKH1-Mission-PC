#include "mission.h"
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#ifdef _WIN32
#include <windows.h>
#endif
static char *utf8(const char *gbk) {
#ifdef _WIN32
    int n=MultiByteToWideChar(936,0,gbk,-1,NULL,0);wchar_t *w=malloc(n*sizeof(*w));
    MultiByteToWideChar(936,0,gbk,-1,w,n);n=WideCharToMultiByte(CP_UTF8,0,w,-1,NULL,0,NULL,NULL);char *s=malloc(n);
    WideCharToMultiByte(CP_UTF8,0,w,-1,s,n,NULL,NULL);free(w);return s;
#else
    return SDL_iconv_string("UTF-8","GBK",gbk,strlen(gbk)+1);
#endif
}
char *mission_to_gbk(const char *input) {
#ifdef _WIN32
    int n=MultiByteToWideChar(CP_UTF8,0,input,-1,NULL,0);wchar_t *w=malloc(n*sizeof(*w));
    MultiByteToWideChar(CP_UTF8,0,input,-1,w,n);n=WideCharToMultiByte(936,0,w,-1,NULL,0,NULL,NULL);char *s=malloc(n);
    WideCharToMultiByte(936,0,w,-1,s,n,NULL,NULL);free(w);return s;
#else
    return SDL_iconv_string("GBK","UTF-8",input,strlen(input)+1);
#endif
}
static char *str(Mission *m,uint32_t p) { return (char*)mission_ptr(m,p,1); }
static uint32_t open_file(Mission *m,uint32_t p,uint32_t mode) {
    char path[512]; const char *src=str(m,p), *name=src;
    for(const char *s=src;*s;s++)if(*s=='/'||*s=='\\')name=s+1;
    snprintf(path,sizeof(path),"data/%s",name);
    for(unsigned i=1;i<64;i++)if(!m->files[i]) {
        m->files[i]=fopen(path,str(m,mode));
        if(m->trace){fprintf(m->trace,"FILE %s %s -> %u\n",path,str(m,mode),m->files[i]?i:0);fflush(m->trace);}
        return m->files[i]?i:0;
    }
    return 0;
}
static uint32_t native_key(unsigned key) {
    static const uint8_t codes[H1_PC_KEY_COUNT]={0,16,17,18,19,20,21,22,30,31,32,33,34,35,36,104,44,45,46,47,48,49,109,57,1,28,105,108,106,23,24,25,37,38,86,106,50,103,111,28,105,1,42};
    return key<H1_PC_KEY_COUNT?codes[key]:0;
}
void mission_pump(Mission *m) {
    uint32_t now=(uint32_t)h1_pc_ticks_ms(m->host);
    if(m->limit_ms && now>=m->limit_ms)m->quit=1;
    while(m->script && now>=m->script_ms) {
        if(m->script_code) {
            SDL_Event e;SDL_zero(e);e.type=m->script_down?SDL_KEYDOWN:SDL_KEYUP;e.key.windowID=SDL_GetWindowID(SDL_GetWindowFromID(1));e.key.keysym.scancode=(SDL_Scancode)m->script_code;
            SDL_PushEvent(&e);
            fprintf(m->trace,"INPUT %u %u %u\n",now,m->script_code,m->script_down);fflush(m->trace);
        }
        if(fscanf(m->script,"%u %u %u",&m->script_ms,&m->script_code,&m->script_down)!=3){fclose(m->script);m->script=NULL;}
    }
}
uint32_t mission_service(Mission *m, uint32_t pc) {
    unsigned t=(pc-0x90000000u)>>12, off=pc&0xfff;
    uint32_t *r=m->r, a=r[4],b=r[5],c=r[6],d=r[7],v=0;
    if(t>=5 || off%4)return mission_fault(m,pc,"unmapped call");
    if(!m->seen[t][off/4]++ && m->trace) {
        fprintf(m->trace,"API %u+%03x ra=%08x args=%08x %08x %08x %08x stack=%08x %08x\n",t,off,r[31],a,b,c,d,mission_ld32(m,r[29]+16),mission_ld32(m,r[29]+20)); fflush(m->trace);
    }
    if(t==4 && off==0x94) { /* Original diagnostic logger. */ }
    else if(t==2 && mission_audio(m,off,&v)) { }
    else if(t==2 && off==0x8c)v=0;
    else if(t==2 && off==0x90)v=0x80008000;
    else if(t==0 && (off==0x6e0 || off==0x6a8 || off==0xaa4 || off==0x84c || off==0x850 || off==0xaa8)) v=1;
    else if(t==0 && off==0xadc)v=0;
    else if(t==0 && off==0x9d8)v=h1_pc_native_key_down(m->host,a);
    else if(t==0 && off==0x890) { m->timer_ms=b?b:30; m->next_timer=(uint32_t)h1_pc_ticks_ms(m->host)+m->timer_ms;v=1; }
    else if(t==0 && off==0x888)m->rng=a;
    else if(t==0 && off==0x88c) { m->rng=m->rng*0x41c64e6du+0x3039u;v=m->rng/0xffffu&0x7fff; }
    else if(t==0 && off==0x894)v=1;
    else if(t==0 && (off==0x998 || off==0xad8))v=1;
    /* The physical CC2500 network has no peers on a standalone PC. */
    else if(t==0 && (off==0x99c || off==0x9a0 || off==0x9a4))v=1;
    else if(t==0 && off==0x9bc)v=0;
    else if(t==0 && off==0x9c0)v=0xffffffffu;
    else if(t==0 && off==0x9c4)v=1;
    else if(t==0 && off==0x9e8)v=mission_text_dialog(m,a,b,c);
    else if(t==0 && (off==0x9dc || off==0x2b8)) {
        char *message=utf8(str(m,off==0x2b8?b:a)),*title=utf8(str(m,off==0x2b8?c:b));
        SDL_MessageBoxButtonData buttons[2]={{SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT,1,"OK"},{SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT,2,"Cancel"}};
        unsigned flags=off==0x2b8?d:c;int kind=flags&15;
        if(kind==4){buttons[0].buttonid=6;buttons[0].text="Yes";buttons[1].buttonid=7;buttons[1].text="No";}
        SDL_MessageBoxData box={SDL_MESSAGEBOX_INFORMATION,SDL_GetWindowFromID(1),title,message,kind?2:1,buttons,NULL};int choice=2;
        SDL_ShowMessageBox(&box,&choice);v=(uint32_t)choice;free(message);free(title);
    }
    else if(t==0 && off==0x85c)m->event_read=m->event_write=0;
    else if(t==0 && off==0x858) {
        unsigned i=m->event_write++%64;m->events[i][0]=a;m->events[i][1]=b;m->events[i][2]=c;v=1;
    }
    else if(t==0 && off==0x884) { uint16_t val[8]={480,272,0,0,480,272,0,0};for(int i=0;i<8;i++)mission_st16(m,a+i*2,val[i]); }
    else if((t==0 && off==0x860)||(t==3 && off==8))v=mission_alloc(m,a);
    else if((t==0 && off==0x864)||(t==3 && off==12))mission_free(m,a);
    else if(t==0 && off==0x878) { memmove(mission_ptr(m,a,c),mission_ptr(m,b,c),c);v=a; }
    else if(t==0 && off==0x87c) { memset(mission_ptr(m,a,c),(int)b,c);v=a; }
    else if(t==0 && off==0x86c) { v=a;strcpy(str(m,a),str(m,b)); }
    else if(t==0 && off==0x870)v=(uint32_t)strlen(str(m,a));
    else if(t==0 && off==0x874)v=(uint32_t)strcmp(str(m,a),str(m,b));
    else if(t==0 && off==0x880) { snprintf(str(m,b),40,c==16?"%x":c==8?"%o":"%d",a);v=b; }
    else if(t==0 && (off==0x98c || off==0x988)) {
        uint32_t n=off==0x98c?d:((uint32_t)mission_ld16(m,b+8)*mission_ld8(m,b+4)/8)*mission_ld16(m,b+10)+12;
        uint32_t p=mission_alloc(m,n+22);mission_st32(m,a,p);
        if(p){memcpy(mission_ptr(m,p,n),mission_ptr(m,b,n),n);mission_st32(m,a+8,mission_ld8(m,b+5)&&c?1:0);v=1;}
    }
    else if(t==0 && off==0x990) { mission_free(m,mission_ld32(m,a));v=1; }
    else if(t==0 && (off==0x994 || off==0x9f4)) {
        uint32_t p=mission_ld32(m,b);if(p){mission_st16(m,a+2,mission_ld16(m,p+8));mission_st16(m,a+4,mission_ld16(m,p+10));mission_st16(m,a+10,mission_ld8(m,p+4));mission_st16(m,a+6,mission_ld16(m,p+8)*mission_ld8(m,p+4)/8);v=p+12;}
    }
    else if(t==0 && off==0x934)v=open_file(m,a,b);
    else if(t==0 && off==0x91c) {
        const char *name=str(m,a);for(const char *s=name;*s;s++)if(*s=='/'||*s=='\\')name=s+1;
        char path[512];snprintf(path,sizeof(path),"data/%s",name);v=(uint32_t)remove(path);
    }
    else if(t==0 && off==0x938) { v=b<64&&m->files[b]?(uint32_t)fputc((int)a,m->files[b]):0xffffffffu; }
    else if(t==0 && off==0x940) { if(d<64 && m->files[d])v=(uint32_t)fread(mission_ptr(m,a,b*c),b,c,m->files[d]); }
    else if(t==0 && off==0x944) { if(a<64&&m->files[a]) { int res=fseek(m->files[a],(int32_t)b,c);v=res?0xffffffffu:(uint32_t)ftell(m->files[a]); }else v=0xffffffffu; }
    else if(t==0 && off==0x924) { if(a<64&&m->files[a]){v=fclose(m->files[a]);m->files[a]=NULL;} }
    else if(t==0 && off==0x948) { v=a<64&&m->files[a]?(uint32_t)ftell(m->files[a]):0xffffffffu; }
    else if(t==0 && off==0x94c) {
        if(m->seen[t][off/4]==1){fprintf(m->trace,"WORLD save camera=%u,%u\n",mission_ld16(m,0x83c7941c),mission_ld16(m,0x83c7946a));fflush(m->trace);}
        if(d<64&&m->files[d])v=(uint32_t)fwrite(mission_ptr(m,a,b*c),b,c,m->files[d]);
    }
    else if(t==0 && off==0x854) {
        mission_pump(m);
        mission_st32(m,a,0);mission_st32(m,a+4,0);mission_st32(m,a+8,0);
        H1PcEvent ev;
        if(m->event_read!=m->event_write) {
            unsigned i=m->event_read++%64;for(unsigned j=0;j<3;j++)mission_st32(m,a+j*4,m->events[i][j]);v=1;
        }
        SDL_Event mouse;SDL_PumpEvents();
        if(!v && SDL_PeepEvents(&mouse,1,SDL_GETEVENT,SDL_MOUSEBUTTONDOWN,SDL_MOUSEBUTTONUP)==1 && mouse.button.button==SDL_BUTTON_LEFT) {
            float x,y;SDL_Window *win=SDL_GetWindowFromID(mouse.button.windowID);
            SDL_RenderWindowToLogical(SDL_GetRenderer(win),mouse.button.x,mouse.button.y,&x,&y);
            mission_st32(m,a,mouse.type==SDL_MOUSEBUTTONDOWN?1:2);mission_st32(m,a+4,0);mission_st32(m,a+8,((uint32_t)(uint16_t)(int)y<<16)|(uint16_t)(int)x);v=1;
        }
        while(!v&&h1_pc_poll_event(m->host,&ev)) {
            if(ev.type==H1_PC_EVENT_QUIT){m->quit=1;break;}
            mission_st32(m,a,ev.type==H1_PC_EVENT_KEY_DOWN?0x10:0x12);
            mission_st32(m,a+4,native_key(ev.key));mission_st32(m,a+8,0);v=1;break;
        }
        uint32_t now=(uint32_t)h1_pc_ticks_ms(m->host);
        if(!v && m->timer_ms && (int32_t)(now-m->next_timer)>=0) {
            mission_st32(m,a,0x144);mission_st32(m,a+4,1);mission_st32(m,a+8,0);m->next_timer=now+m->timer_ms;v=1;mission_present(m);
        }
        if(!v)h1_pc_delay(1);
    }
    else if(t==1 && off==0x48) { mission_st32(m,b,65536);mission_st32(m,b+4,65536);mission_st32(m,b+8,1);mission_st32(m,b+12,512); }
    else if(t==0 && mission_graphics(m,off,&v)) { }
    else return mission_fault(m,pc,"unimplemented service");
    r[2]=v; return r[31];
}
