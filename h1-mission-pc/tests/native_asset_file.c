#include "platform/asset_file.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif
#define CHECK(value) do { if (!(value)) { fprintf(stderr,"FAIL asset file line %d: %s\n",__LINE__,#value); return 1; } } while (0)

/** Compare complete real game resources through the native decoder, not the Python encoder. */
static int compare_resource(const char *original, const char *compressed)
{
    FILE *raw=fopen(original,"rb"); AssetFile *packed=asset_file_open(compressed,"rb");
    CHECK(raw && packed);
    unsigned char *before=malloc(1048576), *after=malloc(1048576); CHECK(before && after);
    uint64_t bytes=0; size_t count; clock_t started=clock();
    while((count=fread(before,1,1048576,raw))) {
        CHECK(asset_file_read(after,1,count,packed)==count && !memcmp(before,after,count)); bytes+=count;
    }
    CHECK(asset_file_getc(packed)==EOF && asset_file_tell(packed)==(int64_t)bytes);
    printf("PASS exact native decode: %llu bytes, %.1f ms\n",(unsigned long long)bytes,
           (double)(clock()-started)*1000/CLOCKS_PER_SEC);
    free(before); free(after); fclose(raw); asset_file_close(packed); return 0;
}

/** Load an independent raw fixture, compare cross-block reads, seek backwards and reject corruption. */
int main(int argc, char **argv)
{
    /* Streaming export is used by offline format converters; errors never become a short successful file. */
    if(argc==3 && !strcmp(argv[1],"--extract")) {
#ifdef _WIN32
        _setmode(_fileno(stdout),_O_BINARY);
#endif
        AssetFile *file=asset_file_open(argv[2],"rb"); CHECK(file);
        CHECK(!asset_file_seek(file,0,SEEK_END)); uint64_t remaining=asset_file_tell(file);
        CHECK(!asset_file_seek(file,0,SEEK_SET)); unsigned char *buffer=malloc(1048576); CHECK(buffer);
        while(remaining) { size_t take=remaining>1048576?1048576:(size_t)remaining;
            CHECK(asset_file_read(buffer,1,take,file)==take && fwrite(buffer,1,take,stdout)==take); remaining-=take;
        }
        free(buffer); asset_file_close(file); CHECK(!fflush(stdout)); return 0;
    }
    if(argc==4 && !strcmp(argv[1],"--compare"))return compare_resource(argv[2],argv[3]);
    CHECK(argc == 2);
    char path[1024];
    snprintf(path,sizeof(path),"%s/reference.raw",argv[1]);
    FILE *raw=fopen(path,"rb"); CHECK(raw);
    unsigned char expected[12305], actual[12305];
    CHECK(fread(expected,1,sizeof(expected),raw)==sizeof(expected)); CHECK(fgetc(raw)==EOF); fclose(raw);
    snprintf(path,sizeof(path),"%s/packed.h1cz",argv[1]);
    AssetFile *packed=asset_file_open(path,"rb"); CHECK(packed);
    CHECK(!asset_file_seek(packed,0,SEEK_END)); CHECK(asset_file_tell(packed)==sizeof(expected));
    CHECK(!asset_file_seek(packed,0,SEEK_SET));
    for (size_t offset=0;offset<sizeof(expected);) {
        size_t count=sizeof(expected)-offset; if(count>137)count=137;
        CHECK(asset_file_read(actual+offset,1,count,packed)==count); offset+=count;
    }
    CHECK(!memcmp(expected,actual,sizeof(expected)) && asset_file_getc(packed)==EOF);
    const unsigned positions[]={4090,8000,1,12288,0,4096,8191};
    for(unsigned i=0;i<sizeof(positions)/sizeof(*positions);++i) {
        size_t count=sizeof(expected)-positions[i]; if(count>500)count=500;
        CHECK(!asset_file_seek(packed,positions[i],SEEK_SET));
        CHECK(asset_file_read(actual,1,count,packed)==count && !memcmp(actual,expected+positions[i],count));
    }
    CHECK(asset_file_seek(packed,INT64_MIN,SEEK_CUR)!=0);
    CHECK(asset_file_seek(packed,1,SEEK_END)!=0);
    CHECK(!asset_file_close(packed));
    const char *versions[]={"predicted.h1cz","webp.h1cz"};
    for(unsigned version=0;version<2;++version) {
        snprintf(path,sizeof(path),"%s/%s",argv[1],versions[version]);
        packed=asset_file_open(path,"rb"); CHECK(packed);
        CHECK(asset_file_read(actual,1,sizeof(actual),packed)==sizeof(actual) && !memcmp(actual,expected,sizeof(actual)));
        CHECK(!asset_file_seek(packed,4090,SEEK_SET));
        CHECK(asset_file_read(actual,1,500,packed)==500 && !memcmp(actual,expected+4090,500));
        CHECK(!asset_file_seek(packed,-17,SEEK_END));
        CHECK(asset_file_read(actual,1,17,packed)==17 && !memcmp(actual,expected+12288,17));
        asset_file_close(packed);
        snprintf(path,sizeof(path),"%s/corrupt-%s",argv[1],versions[version]);
        packed=asset_file_open(path,"rb"); CHECK(packed);
        CHECK(!asset_file_seek(packed,-17,SEEK_END) && asset_file_read(actual,1,17,packed)==0);
        CHECK(!asset_file_seek(packed,0,SEEK_SET) && asset_file_read(actual,1,8,packed)==8 && !memcmp(actual,expected,8));
        asset_file_close(packed);
    }
    const char *rejected[]={"lossy-webp.h1cz","oversized-webp.h1cz"};
    for(unsigned i=0;i<2;++i) {
        snprintf(path,sizeof(path),"%s/%s",argv[1],rejected[i]);
        packed=asset_file_open(path,"rb"); CHECK(packed);
        CHECK(asset_file_read(actual,1,8,packed)==0); asset_file_close(packed);
    }
    snprintf(path,sizeof(path),"%s/reference.raw",argv[1]);
    packed=asset_file_open(path,"rb"); CHECK(packed);
    CHECK(asset_file_read(actual,1,sizeof(actual),packed)==sizeof(actual) && !memcmp(actual,expected,sizeof(actual)));
    CHECK(!asset_file_seek(packed,-5,SEEK_END) && asset_file_getc(packed)==expected[sizeof(expected)-5]);
    asset_file_close(packed);
    snprintf(path,sizeof(path),"%s/corrupt.h1cz",argv[1]);
    packed=asset_file_open(path,"rb"); CHECK(packed);
    CHECK(asset_file_read(actual,1,8,packed)==8 && !memcmp(actual,expected,8));
    CHECK(!asset_file_seek(packed,8192,SEEK_SET)); CHECK(asset_file_read(actual,1,4096,packed)==0);
    CHECK(!asset_file_seek(packed,0,SEEK_SET));
    CHECK(asset_file_read(actual,1,8,packed)==8 && !memcmp(actual,expected,8));
    asset_file_close(packed);
    snprintf(path,sizeof(path),"%s/truncated.h1cz",argv[1]);
    packed=asset_file_open(path,"rb"); CHECK(packed);
    CHECK(!asset_file_seek(packed,-17,SEEK_END)); CHECK(asset_file_read(actual,1,17,packed)==0);
    asset_file_close(packed);
    snprintf(path,sizeof(path),"%s/invalid.h1cz",argv[1]);
    CHECK(!asset_file_open(path,"rb"));
    /* A sparse directory tests a true >4 GiB logical offset with bounded installed data. */
    snprintf(path,sizeof(path),"%s/packed.h1cz",argv[1]);
    raw=fopen(path,"rb"); CHECK(raw);
    uint64_t tail_offset; uint32_t tail_bytes, tail_codec; unsigned char tail[256];
    CHECK(!fseek(raw,24+3*16,SEEK_SET) && fread(&tail_offset,8,1,raw)==1 &&
          fread(&tail_bytes,4,1,raw)==1 && fread(&tail_codec,4,1,raw)==1);
    CHECK(tail_bytes <= sizeof(tail) && tail_codec==1 && !fseek(raw,(long)tail_offset,SEEK_SET) &&
          fread(tail,1,tail_bytes,raw)==tail_bytes); fclose(raw);
    FILE *large=fopen("asset-large-probe.tmp","wb"); CHECK(large);
    uint32_t prefix[]={0x5a433148,1,1048576,4097}; uint64_t bytes=UINT64_C(4294967296)+17;
    CHECK(fwrite(prefix,4,4,large)==4 && fwrite(&bytes,8,1,large)==1);
    uint64_t entry[2]={0,0};
    for(unsigned i=0;i<4096;++i)CHECK(fwrite(entry,16,1,large)==1);
    uint64_t last_offset=24+4097*16; uint32_t last[]={tail_bytes,1};
    CHECK(fwrite(&last_offset,8,1,large)==1 && fwrite(last,4,2,large)==2 && fwrite(tail,1,tail_bytes,large)==tail_bytes);
    fclose(large);
    packed=asset_file_open("asset-large-probe.tmp","rb"); CHECK(packed);
    CHECK(!asset_file_seek(packed,UINT64_C(4294967296),SEEK_SET));
    CHECK(asset_file_tell(packed)==UINT64_C(4294967296));
    CHECK(asset_file_read(actual,1,17,packed)==17 && !memcmp(actual,expected+12288,17));
    asset_file_close(packed); remove("asset-large-probe.tmp");
    puts("PASS raw, v1/v2 prediction and exact WebP, random seeks, corruption/lossy rejection and >4 GiB offsets");
    return 0;
}
