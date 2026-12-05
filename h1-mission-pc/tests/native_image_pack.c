#include "platform/asset_file.h"
#include "platform/game_file.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define CHECK(v) do {if(!(v)){fprintf(stderr,"FAIL image pack line %d: %s\n",__LINE__,#v);return 1;}}while(0)
static unsigned u32(const unsigned char *p){return p[0]|(unsigned)p[1]<<8|(unsigned)p[2]<<16|(unsigned)p[3]<<24;}

/** The independent raw fixture checks alpha, UI and metadata; RGB error is intentionally bounded. */
static int pixels_equal(const unsigned char *before,const unsigned char *after,size_t bytes,int exact)
{
    unsigned long long error=0;
    for(size_t i=0;i<bytes;++i) {
        if(exact || i%4==3) {if(before[i]!=after[i])return 0;}
        else {int delta=(int)before[i]-after[i];error+=(unsigned)(delta<0?-delta:delta);}
    }
    return error<bytes*8;
}

/** Random partition reads must agree with one full native decode, including overlapping world tiles. */
static int verify(const char *folder,const char *name,int exact)
{
    char path[1024];snprintf(path,sizeof(path),"%s/%s.raw",folder,name);
    FILE *raw=fopen(path,"rb");CHECK(raw);CHECK(!fseek(raw,0,SEEK_END));long length=ftell(raw);CHECK(length>0 && !fseek(raw,0,SEEK_SET));
    unsigned char *before=malloc(length),*after=malloc(length),chunk[2053];CHECK(before && after);
    CHECK(fread(before,1,length,raw)==length);fclose(raw);
    snprintf(path,sizeof(path),"%s/%s.h1ip",folder,name);AssetFile *file=asset_file_open(path,"rb");CHECK(file);
    CHECK(!asset_file_seek(file,0,SEEK_END) && asset_file_tell(file)==length && !asset_file_seek(file,0,SEEK_SET));
    CHECK(asset_file_read(after,1,length,file)==length && asset_file_getc(file)==EOF);
    size_t prefix=!memcmp(before,"H1TX",4)?32:44;
    if(!memcmp(before,"H1AN",4))prefix+=u32(before+36)*8+u32(before+40)*8;
    CHECK(!memcmp(before,after,prefix));
    if(!memcmp(before,"H1AN",4)) {
        size_t at=prefix;
        while(at<(size_t)length) {
            unsigned command=u32(before+at);CHECK(command==u32(after+at));at+=4;
            if(!(command&0x80000000u)) {size_t span=(size_t)command*4;CHECK(at+span<=(size_t)length);
                CHECK(pixels_equal(before+at,after+at,span,0));at+=span;}
        }
        CHECK(at==(size_t)length);
    } else CHECK(pixels_equal(before+prefix,after+prefix,length-prefix,exact));
    unsigned random=20261124;
    for(int i=0;i<300;++i) {
        random=random*1664525u+1013904223u;size_t at=random%(unsigned)length,take=sizeof(chunk);
        if(take>(size_t)length-at)take=length-at;
        CHECK(!asset_file_seek(file,at,SEEK_SET));CHECK(asset_file_read(chunk,1,take,file)==take && !memcmp(chunk,after+at,take));
    }
    /* A full read after random seeks must preserve caller ownership and both buffer guards. */
    unsigned char *roundtrip=malloc((size_t)length+8);CHECK(roundtrip);memset(roundtrip,0xa5,(size_t)length+8);
    CHECK(!asset_file_seek(file,0,SEEK_SET));CHECK(asset_file_read(roundtrip+4,1,length,file)==length);
    CHECK(!memcmp(roundtrip+4,after,length));
    for(unsigned i=0;i<4;++i)CHECK(roundtrip[i]==0xa5 && roundtrip[(size_t)length+4+i]==0xa5);
    free(roundtrip);
    asset_file_close(file);free(before);free(after);printf("PASS %s metadata/alpha/random/full rereads/guards\n",name);return 0;
}
typedef struct PixelStats {uint64_t pixels, channels, squared, absolute;unsigned maximum;} PixelStats;

/** Failed full-frame validation must reject data without freeing the caller's output buffer. */
static int bad_full_read(const char *path)
{
    AssetFile *file=asset_file_open(path,"rb");CHECK(file);
    CHECK(!asset_file_seek(file,0,SEEK_END));int64_t length=asset_file_tell(file);CHECK(length>32 && length<1048576);
    unsigned char *buffer=malloc((size_t)length+8);CHECK(buffer);memset(buffer,0xa5,(size_t)length+8);
    CHECK(!asset_file_seek(file,0,SEEK_SET));CHECK(asset_file_read(buffer+4,1,(size_t)length,file)<(size_t)length);
    for(unsigned i=0;i<4;++i)CHECK(buffer[i]==0xa5 && buffer[(size_t)length+4+i]==0xa5);
    free(buffer);asset_file_close(file);return 0;
}

/** Full product validation compares independent old/new native decoders, not encoder declarations. */
static int compare_pixels(const unsigned char *before,const unsigned char *after,size_t bytes,int exact,PixelStats *stats)
{
    CHECK(bytes%4==0);
    for(size_t at=0;at<bytes;at+=4) {
        CHECK(before[at+3]==after[at+3]);++stats->pixels;
        for(int channel=0;channel<3;++channel) {
            int delta=(int)before[at+channel]-after[at+channel];unsigned error=(unsigned)(delta<0?-delta:delta);
            if(exact)CHECK(!error);
            if(before[at+3]) {++stats->channels;stats->squared+=(uint64_t)error*error;stats->absolute+=error;
                if(error>stats->maximum)stats->maximum=error;}
        }
    }
    return 0;
}

static int compare_range(AssetFile *before,AssetFile *after,uint64_t offset,size_t bytes,int exact,PixelStats *stats)
{
    unsigned char a[65536],b[65536];
    CHECK(!asset_file_seek(before,offset,SEEK_SET) && !asset_file_seek(after,offset,SEEK_SET));
    while(bytes) {size_t take=bytes>sizeof(a)?sizeof(a):bytes;
        CHECK(asset_file_read(a,1,take,before)==take && asset_file_read(b,1,take,after)==take);
        CHECK(!compare_pixels(a,b,take,exact,stats));bytes-=take;}
    return 0;
}

static int compare_product(const char *original,const char *candidate,int exact)
{
    AssetFile *before=asset_file_open(original,"rb"),*after=asset_file_open(candidate,"rb");CHECK(before && after);
    CHECK(!asset_file_seek(before,0,SEEK_END) && !asset_file_seek(after,0,SEEK_END));
    uint64_t bytes=asset_file_tell(before);CHECK(bytes==(uint64_t)asset_file_tell(after));
    CHECK(!asset_file_seek(before,0,SEEK_SET) && !asset_file_seek(after,0,SEEK_SET));
    unsigned char a[44],b[44];CHECK(asset_file_read(a,1,32,before)==32 && asset_file_read(b,1,32,after)==32 && !memcmp(a,b,32));
    PixelStats stats={0};unsigned images=0;
    if(!memcmp(a,"H1TX",4)) {
        CHECK(!compare_range(before,after,32,(size_t)(bytes-32),exact,&stats));images=u32(a+24)*u32(a+28);
    } else if(!memcmp(a,"H1AN",4)) {
        CHECK(asset_file_read(a+32,1,12,before)==12 && asset_file_read(b+32,1,12,after)==12 && !memcmp(a,b,44));
        unsigned edges=u32(a+36),frames=u32(a+40);size_t directory=edges*8+(size_t)frames*8;
        unsigned char *aa=malloc(directory),*bb=malloc(directory);CHECK(aa && bb);
        CHECK(asset_file_read(aa,1,directory,before)==directory && asset_file_read(bb,1,directory,after)==directory && !memcmp(aa,bb,directory));
        for(unsigned i=0;i<frames;++i) {
            uint32_t offset=u32(aa+edges*8+i*8),length=u32(aa+edges*8+i*8+4);size_t at=0;
            CHECK(!asset_file_seek(before,offset,SEEK_SET) && !asset_file_seek(after,offset,SEEK_SET));
            while(at<length) {
                unsigned char ca[4],cb[4];CHECK(asset_file_read(ca,1,4,before)==4 && asset_file_read(cb,1,4,after)==4 && !memcmp(ca,cb,4));at+=4;
                uint32_t command=u32(ca);
                if(!(command&0x80000000u)) {size_t literal=(size_t)command*4;CHECK(literal<=length-at);
                    CHECK(!compare_range(before,after,offset+at,literal,0,&stats));at+=literal;}
                else {stats.pixels+=command&0x7fffffffu;}
            }
            CHECK(at==length);
        }
        free(aa);free(bb);images=frames;
    } else {
        CHECK(!memcmp(a,"H1WG",4));
        CHECK(asset_file_read(a+32,1,12,before)==12 && asset_file_read(b+32,1,12,after)==12 && !memcmp(a,b,44));
        unsigned width=u32(a+28),height=u32(a+32);
        /* Tile traversal avoids decoding an entire 19k-wide tile row again for each scanline. */
        for(unsigned y=0;y<height;y+=512)for(unsigned x=0;x<width;x+=512) {
            unsigned w=width-x<512?width-x:512,h=height-y<512?height-y:512;
            for(unsigned line=0;line<h;++line)CHECK(!compare_range(before,after,44+((uint64_t)(y+line)*width+x)*4,w*4,0,&stats));
            ++images;
        }
    }
    asset_file_close(before);asset_file_close(after);
    double psnr=stats.squared?10*log10((double)stats.channels*65025/stats.squared):999;
    printf("{\"logical_bytes\":%llu,\"images\":%u,\"alpha_pixels\":%llu,\"rgb_channels\":%llu,\"rgb_squared_error\":%llu,\"rgb_absolute_error\":%llu,\"maximum_rgb_error\":%u,\"psnr\":%.4f,\"exact\":%s}\n",
        (unsigned long long)bytes,images,(unsigned long long)stats.pixels,(unsigned long long)stats.channels,
        (unsigned long long)stats.squared,(unsigned long long)stats.absolute,stats.maximum,psnr,exact?"true":"false");
    return 0;
}

int main(int argc,char **argv)
{
    if(argc==5 && !strcmp(argv[1],"--verify"))return compare_product(argv[2],argv[3],!strcmp(argv[4],"exact"));
    CHECK(argc==2);
    CHECK(!verify(argv[1],"ui",1));CHECK(!verify(argv[1],"terrain",0));
    CHECK(!verify(argv[1],"animation",0));CHECK(!verify(argv[1],"world",0));
    char path[1024];snprintf(path,sizeof(path),"%s/bad-table.h1ip",argv[1]);CHECK(!asset_file_open(path,"rb"));
    snprintf(path,sizeof(path),"%s/bad-alpha.h1ip",argv[1]);AssetFile *file=asset_file_open(path,"rb");CHECK(file);
    unsigned char pixel[4];CHECK(!asset_file_seek(file,32,SEEK_SET) && asset_file_read(pixel,1,4,file)==0);asset_file_close(file);
    CHECK(!bad_full_read(path));
    snprintf(path,sizeof(path),"%s/bad-payload.h1ip",argv[1]);file=asset_file_open(path,"rb");CHECK(file);
    CHECK(!asset_file_seek(file,32,SEEK_SET) && asset_file_read(pixel,1,4,file)==0);asset_file_close(file);
    CHECK(!bad_full_read(path));
    /* Guest file services must preserve writable saves while allowing compressed DataLib reads. */
    snprintf(path,sizeof(path),"%s/ui.h1ip",argv[1]);GameFile *game=game_file_open(path,"rb");CHECK(game);
    CHECK(game_file_read(pixel,1,4,game)==4 && !memcmp(pixel,"H1TX",4));
    CHECK(game_file_write(pixel,1,4,game)==0 && game_file_putc('x',game)==EOF);
    CHECK(!game_file_seek(game,32,SEEK_SET) && game_file_tell(game)==32);CHECK(!game_file_close(game));
    game=game_file_open("compact-save-probe.tmp","wb+");CHECK(game);
    CHECK(game_file_write("saved",1,5,game)==5 && game_file_putc('!',game)=='!');
    CHECK(!game_file_seek(game,-2,SEEK_END) && game_file_read(pixel,1,2,game)==2 && !memcmp(pixel,"d!",2));
    CHECK(!game_file_close(game));game=game_file_open("compact-save-probe.tmp","rb");CHECK(game);
    CHECK(!game_file_seek(game,0,SEEK_END) && game_file_tell(game)==6);CHECK(!game_file_close(game));
    CHECK(!remove("compact-save-probe.tmp"));
    return 0;
}
