#include <stddef.h>
#include "stb_truetype.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "platform/runtime.h"
SdlGameRuntime g_sdl_runtime;
#define CHECK(v) do{if(!(v)){fprintf(stderr,"FAIL font subset line %d point U+%04X: %s\n",__LINE__,point,#v);return 1;}}while(0)
static unsigned point;
static unsigned char *load(const char *name)
{FILE *f=fopen(name,"rb");if(!f)return NULL;fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);
 unsigned char *p=malloc(n);if(!p || fread(p,1,n,f)!=n){free(p);p=NULL;}fclose(f);return p;}

/** Compare every runtime-addressable glyph through the actual stb renderer, including missing glyphs. */
int main(int argc,char **argv)
{
    CHECK(argc==4);unsigned char *before=load(argv[1]),*after=load(argv[2]),*mapping=load(argv[3]);CHECK(before && after && mapping);
    CHECK(!memcmp(mapping,"H1GM\1\0\0\0",8));stbtt_fontinfo a,b;CHECK(stbtt_InitFont(&a,before,0) && stbtt_InitFont(&b,after,0));
    int aa,ad,ag,ba,bd,bg;stbtt_GetFontVMetrics(&a,&aa,&ad,&ag);stbtt_GetFontVMetrics(&b,&ba,&bd,&bg);CHECK(aa==ba && ad==bd && ag==bg);
    unsigned checked=0;uint64_t raster_bytes=0;
    for(unsigned i=0;i<128+23940;++i) {
        point=i<128?i:mapping[8+(i-128)*2]|(unsigned)mapping[9+(i-128)*2]<<8;
        int aw,al,bw,bl;stbtt_GetCodepointHMetrics(&a,point,&aw,&al);stbtt_GetCodepointHMetrics(&b,point,&bw,&bl);CHECK(aw==bw && al==bl);
        stbtt_vertex *av=NULL,*bv=NULL;int an=stbtt_GetCodepointShape(&a,point,&av),bn=stbtt_GetCodepointShape(&b,point,&bv);CHECK(an==bn);
        for(int j=0;j<an;++j)CHECK(av[j].type==bv[j].type && av[j].x==bv[j].x && av[j].y==bv[j].y &&
            av[j].cx==bv[j].cx && av[j].cy==bv[j].cy && av[j].cx1==bv[j].cx1 && av[j].cy1==bv[j].cy1);
        stbtt_FreeShape(&a,av);stbtt_FreeShape(&b,bv);
        float scale=stbtt_ScaleForPixelHeight(&a,32);int ah,ax,ay,bh,bx,by;
        unsigned char *ap=stbtt_GetCodepointBitmap(&a,scale,scale,point,&aw,&ah,&ax,&ay),*bp=stbtt_GetCodepointBitmap(&b,scale,scale,point,&bw,&bh,&bx,&by);
        CHECK(aw==bw && ah==bh && ax==bx && ay==by && (!aw || !ah || (ap && bp && !memcmp(ap,bp,(size_t)aw*ah))));
        raster_bytes+=(size_t)aw*ah;stbtt_FreeBitmap(ap,NULL);stbtt_FreeBitmap(bp,NULL);++checked;
    }
    printf("{\"runtime_character_slots\":%u,\"exact_raster_bytes\":%llu,\"outlines_exact\":true,\"metrics_exact\":true}\n",checked,(unsigned long long)raster_bytes);
    free(before);free(after);free(mapping);return 0;
}
