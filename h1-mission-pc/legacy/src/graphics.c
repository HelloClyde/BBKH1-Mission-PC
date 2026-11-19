#include "mission.h"
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
static uint32_t arg(Mission *m,unsigned n) { return n<4?m->r[4+n]:mission_ld32(m,m->r[29]+n*4); }
static uint32_t rgb(uint32_t c) { return (c&255)<<16|(c&0xff00)|(c>>16&255); }
static void pixel(Mission *m,int x,int y,uint32_t c) { if(x>=0&&x<480&&y>=0&&y<272)m->screen[y*480+x]=c; }
static void fill(Mission *m,int x,int y,int w,int h,uint32_t color) {
    for(int j=0;j<h;j++)for(int i=0;i<w;i++)pixel(m,x+i,y+j,color);
}
static void line(Mission *m,int x,int y,int x2,int y2,uint32_t color) {
    int dx=abs(x2-x),sx=x<x2?1:-1,dy=-abs(y2-y),sy=y<y2?1:-1,err=dx+dy;
    for(;;){pixel(m,x,y,color);if(x==x2&&y==y2)break;int e=2*err;if(e>=dy){err+=dy;x+=sx;}if(e<=dx){err+=dx;y+=sy;}}
}
static void copy(Mission *m,uint32_t source,int dx,int dy,int w,int h,int sx,int sy) {
    if(source>=64||!m->frames[source]){mission_fault(m,m->pc,"invalid source canvas");return;}
    uint32_t *tmp=malloc(480*272*4);if(!tmp)return;memcpy(tmp,m->frames[source],480*272*4);
    for(int y=0;y<h;y++)for(int x=0;x<w;x++)if(sx+x>=0&&sx+x<480&&sy+y>=0&&sy+y<272)pixel(m,dx+x,dy+y,tmp[(sy+y)*480+sx+x]);
    free(tmp);
}
void mission_present(Mission *m) {
    uint16_t fb[480*272];
    for(int i=0;i<480*272;i++){uint32_t c=m->screen[i];fb[i]=(uint16_t)((c>>8&0xf800)|(c>>5&0x7e0)|(c>>3&31));}
    h1_pc_blit(m->host,0,0,480,272,fb);h1_pc_present(m->host,0,0,0,0);
}
static uint32_t get24(Mission *m,uint32_t p) { return mission_ld8(m,p)|(uint32_t)mission_ld8(m,p+1)<<8|(uint32_t)mission_ld8(m,p+2)<<16; }
static void text(Mission *m,int x,int y,uint32_t p,int transparent) {
    static FILE *hzk,*ascii,*cjk16;
    if(!hzk)hzk=fopen("data/HZK_LIB.BIN","rb");
    if(!ascii)ascii=fopen("data/ascii.bin","rb");
    if(!cjk16)cjk16=fopen("data/cjk16.bin","rb");
    for(unsigned a=mission_ld8(m,p);a;a=mission_ld8(m,p)) {
        unsigned height=m->font,width=height/2,stride=(width+7)/8;uint8_t glyph[72]={0};
        if(a>=128) {
            unsigned b=mission_ld8(m,p+1),idx=a*190+b-(b<128?0x5ffe:0x5fff);width=height;stride=(width+7)/8;
            FILE *f=height==16?cjk16:hzk;long base=height==12?0x1a84b0:0;
            if(f){fseek(f,base+idx*stride*height,SEEK_SET);fread(glyph,1,stride*height,f);}p+=2;
        } else {
            unsigned size=height==12?12:height==16?16:48,base=height==12?0:height==16?3072:7168;
            if(ascii){fseek(ascii,base+a*size,SEEK_SET);fread(glyph,1,size,ascii);}p++;
        }
        for(unsigned j=0;j<height;j++)for(unsigned i=0;i<width;i++) {
            int on=glyph[j*stride+i/8]&(0x80>>(i%8));if(on||!transparent)pixel(m,x+i,y+j,on?m->fg:m->bg);
        }
        x+=width;
    }
}
uint32_t mission_text_dialog(Mission *m,uint32_t title,uint32_t destination,uint32_t capacity) {
    char value[256];if(capacity>250)capacity=250;
    uint32_t *saved=malloc(480*272*4);if(!saved)return 0;
    memcpy(saved,m->frames[0],480*272*4);m->screen=m->frames[0];
    snprintf(value,sizeof(value),"%.*s",(int)capacity,(char*)mission_ptr(m,destination,capacity+1));
    SDL_StartTextInput();SDL_Rect rect={100,125,280,28};SDL_SetTextInputRect(&rect);uint32_t result=0;
    while(!m->quit) {
        memcpy(m->screen,saved,480*272*4);fill(m,75,85,330,100,0x3a260f);fill(m,92,120,296,32,0x111111);
        m->font=16;m->fg=0xffffff;m->bg=0x111111;
        text(m,95,95,title,1);memcpy(mission_ptr(m,0x80009000,256),value,strlen(value)+1);text(m,100,128,0x80009000,1);mission_present(m);
        mission_pump(m);SDL_Event event;if(!SDL_WaitEventTimeout(&event,16))continue;
        if(event.type==SDL_QUIT){m->quit=1;break;}
        if(event.type==SDL_KEYDOWN) {
            if(event.key.keysym.scancode==SDL_SCANCODE_ESCAPE)break;
            if(event.key.keysym.scancode==SDL_SCANCODE_RETURN){result=1;break;}
            if(event.key.keysym.scancode==SDL_SCANCODE_BACKSPACE) {
                size_t n=strlen(value),i=0,last=0;while(i<n){last=i;i+=(uint8_t)value[i]>=128?2:1;}value[last]=0;
            }
        }
        if(event.type==SDL_TEXTINPUT) {
            char *gbk=mission_to_gbk(event.text.text);
            if(gbk){if(strlen(value)+strlen(gbk)<=capacity)strcat(value,gbk);free(gbk);}
        }
    }
    if(result)memcpy(mission_ptr(m,destination,capacity+1),value,strlen(value)+1);
    SDL_StopTextInput();memcpy(m->frames[0],saved,480*272*4);free(saved);mission_present(m);return result;
}
static void bitmap(Mission *m,int x,int y,int w,int h,int sx,int sy,uint32_t p,int transparent,unsigned alpha) {
    unsigned tw=mission_ld16(m,p),th=mission_ld16(m,p+2),bpp=mission_ld8(m,p+4),flags=mission_ld8(m,p+5),totalw=mission_ld16(m,p+8);
    if(!tw||!th||tw>4096||th>4096)return;
    uint32_t data=p+12;
    if(flags&4) { unsigned tx=(unsigned)sx/tw,ty=(unsigned)sy/th;data=p+mission_ld32(m,p+12+(ty*(totalw/tw)+tx)*4);sx%=tw;sy%=th; }
    uint32_t count=tw*th,*pixels=malloc((size_t)count*4);if(!pixels)return;
    if(flags&2) {
        for(uint32_t i=0;i<count;) {
            unsigned run=mission_ld16(m,data);data+=2;unsigned n=run&0x7fff;
            if(!n){free(pixels);mission_fault(m,m->pc,"invalid bitmap RLE");return;}
            if(n>count-i)n=count-i; /* Encoder may include a trailing guard pixel. */
            for(unsigned j=0;j<n;j++) {
                uint32_t c=bpp==24?get24(m,data):mission_ld16(m,data);
                if(bpp==16)c=((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
                pixels[i++]=c;if(run&0x8000)data+=bpp/8;
            }
            if(!(run&0x8000))data+=bpp/8;
        }
    } else {
        for(unsigned i=0;i<count;i++) {
            uint32_t c=bpp==24?get24(m,data+i*3):mission_ld16(m,data+i*2);
            if(bpp==16)c=((c&0xf800)<<8)|((c&0x7e0)<<5)|((c&31)<<3);
            pixels[i]=c;
        }
    }
    for(int j=0;j<h;j++)for(int i=0;i<w;i++)if(sx+i>=0&&sy+j>=0&&(unsigned)(sx+i)<tw&&(unsigned)(sy+j)<th) {
        uint32_t c=pixels[(sy+j)*tw+sx+i];if(!transparent||c!=0xff00ff) {
            if(alpha<100 && x+i>=0&&x+i<480&&y+j>=0&&y+j<272) {
                uint32_t prev=m->screen[(y+j)*480+x+i],mixed=0;
                for(unsigned s=0;s<24;s+=8)mixed|=((((c>>s&255)*alpha+(prev>>s&255)*(100-alpha))/100)<<s);
                c=mixed;
            }
            pixel(m,x+i,y+j,c);
        }
    }
    free(pixels);
}
static int graphics_do(Mission *m,unsigned off,uint32_t *result) {
    uint32_t a=arg(m,0),b=arg(m,1),c=arg(m,2),d=arg(m,3);
    *result=1;
    switch(off) {
    case 0x898:
        *result=0;for(unsigned i=1;i<64;i++)if(!m->frames[i]) {uint32_t p=mission_alloc(m,480*272*4);if(p){m->frames[i]=(uint32_t*)mission_ptr(m,p,480*272*4);memset(m->frames[i],0,480*272*4);m->ctx_fg[i]=m->ctx_bg[i]=0;m->ctx_font[i]=12;*result=i;}break;}return 1;
    case 0x89c:if(a&&a<64&&m->frames[a]){mission_free(m,(uint32_t)((uint8_t*)m->frames[a]-m->ram)+0x80000000u);m->frames[a]=NULL;}return 1;
    case 0x8a0:copy(m,b,0,0,480,272,0,0);return 1;
    case 0x8a8:copy(m,arg(m,7),(int16_t)a,(int16_t)b,(int)c,(int)d,(int16_t)arg(m,4),(int16_t)arg(m,5));return 1;
    /* V1.41: +8FC writes HDC+14 (background); +900 writes HDC+50 (text).
       GUI+910 reads those same fields as the glyph background/foreground. */
    case 0x8fc:m->bg=rgb(a);return 1;
    case 0x900:m->fg=rgb(a);return 1;
    case 0x904:return 1;
    case 0x908:m->font=a<3?12:a<6?16:24;return 1;
    case 0x8f8:return 1;
    case 0x8f4:
        if(a){mission_st16(m,a+2,480);mission_st16(m,a+4,272);mission_st16(m,a+6,1920);mission_st16(m,a+10,32);}
        *result=(uint32_t)((uint8_t*)m->screen-m->ram)+0x80000000u;return 1;
    case 0x8bc:fill(m,0,0,480,272,0xffffff);return 1;
    case 0x8b8:case 0x8e4: {
        int x=(int16_t)a,y=(int16_t)b,x2=(int16_t)c,y2=(int16_t)d;
        if(x>x2){int t=x;x=x2;x2=t;}if(y>y2){int t=y;y=y2;y2=t;}
        fill(m,x,y,x2-x+1,y2-y+1,rgb(arg(m,4)));return 1;
    }
    case 0x8e0: {
        int x=(int16_t)a,y=(int16_t)b,x2=(int16_t)c,y2=(int16_t)d;uint32_t color=rgb(arg(m,4));
        fill(m,x,y,x2-x+1,1,color);fill(m,x,y2,x2-x+1,1,color);fill(m,x,y,1,y2-y+1,color);fill(m,x2,y,1,y2-y+1,color);return 1;
    }
    case 0x8dc:line(m,(int16_t)a,(int16_t)b,(int16_t)c,(int16_t)d,rgb(arg(m,4)));return 1;
    case 0x8c0:
        for(int y=(int16_t)b;y<=(int16_t)d;y++)for(int x=(int16_t)a;x<=(int16_t)c;x++)if(x>=0&&x<480&&y>=0&&y<272)m->screen[y*480+x]^=0xffffff;
        return 1;
    case 0x8c4:case 0x8c8:bitmap(m,(int16_t)a,(int16_t)b,(int16_t)c,(int16_t)d,(int16_t)arg(m,4),(int16_t)arg(m,5),arg(m,6),arg(m,10)==1,off==0x8c8?arg(m,11):100);return 1;
    case 0x8d0:if(a){mission_st32(m,d,mission_ld16(m,a+8));mission_st32(m,arg(m,4),mission_ld16(m,a+10));}return 1;
    case 0x8d4:pixel(m,(int16_t)a,(int16_t)b,rgb(c));return 1;
    case 0x8d8:*result=rgb(m->screen[((int16_t)b%272)*480+(int16_t)a%480]);return 1;
    case 0x90c:mission_st16(m,a,m->font/2);mission_st16(m,a+2,m->font);return 1;
    case 0x910:case 0x914:text(m,(int16_t)a,(int16_t)b,c,off==0x914?arg(m,4)==1:1);return 1;
    default:return 0;
    }
}
int mission_graphics(Mission *m,unsigned off,uint32_t *result) {
    uint32_t target=0;
    switch(off) {
    case 0x8a0:case 0x8bc:target=arg(m,0);break;
    case 0x8a8:target=arg(m,6);break;
    case 0x8fc:case 0x900:case 0x904:case 0x908:case 0x90c:target=arg(m,1);break;
    case 0x8c4:case 0x8c8:target=arg(m,9);break;
    case 0x8b8:case 0x8e4:target=arg(m,5);break;
    case 0x8dc:case 0x8e0:target=arg(m,6);break;
    case 0x8f4:target=arg(m,1);break;
    case 0x8c0:target=arg(m,4);break;
    case 0x8d4:case 0x910:case 0x914:target=arg(m,3);break;
    case 0x8d8:target=arg(m,2);break;
    }
    if(target>=64||!m->frames[target]) {mission_fault(m,m->pc,"invalid destination canvas");return 1;}
    m->screen=m->frames[target];m->fg=m->ctx_fg[target];m->bg=m->ctx_bg[target];m->font=m->ctx_font[target];
    int result_code=graphics_do(m,off,result);
    m->ctx_fg[target]=m->fg;m->ctx_bg[target]=m->bg;m->ctx_font[target]=m->font;
    m->screen=m->frames[0];return result_code;
}
