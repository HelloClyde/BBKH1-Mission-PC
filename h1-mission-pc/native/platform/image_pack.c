#include "platform/image_pack.h"
#include "platform/file_io.h"
#include "zstd.h"
#include "webp/decode.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>

/* Resource 3026 has a 149 MB logical canvas; retain it without reducing its accepted resolution. */
enum { HEADER_BYTES=32, ENTRY_BYTES=48, MAX_IMAGE_BYTES=256*1024*1024, TILE_CACHE=16 };
typedef struct ImageEntry {
    uint64_t logical, length, physical;
    uint32_t stored, codec, width, height, alpha_crc, pixel_crc;
} ImageEntry;
typedef struct WorldTile {
    uint64_t physical;
    uint32_t stored, alpha_crc, width, height;
} WorldTile;
typedef struct TileCache {
    uint32_t index;
    uint64_t age;
    unsigned char *pixels;
} TileCache;
struct ImagePack {
    FILE *source;
    uint64_t physical_bytes, logical_bytes, clock;
    uint32_t kind, count, current, columns, rows, tile_size, border, width, height;
    ImageEntry *entries;
    unsigned char *prefix, *decoded;
    WorldTile *tiles;
    TileCache cache[TILE_CACHE];
};

/** Wire integers never depend on the compiler's alignment or native pointer width. */
static uint32_t u32(const unsigned char *p) { return p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24; }
static uint64_t u64(const unsigned char *p) { return u32(p)|(uint64_t)u32(p+4)<<32; }
static void put32(unsigned char *p,uint32_t n) { for(int i=0;i<4;++i)p[i]=(unsigned char)(n>>(8*i)); }

/** CRC32 uses the same polynomial as Python zlib; stride four checks just the exact alpha plane. */
static uint32_t crc32_bytes(const unsigned char *p,size_t count,size_t stride)
{
    uint32_t crc=~0u;
    uint32_t table[256];
    for(uint32_t i=0;i<256;++i) {uint32_t value=i;for(int bit=0;bit<8;++bit)value=(value>>1)^(0xedb88320u&-(value&1));table[i]=value;}
    for(size_t i=0;i<count;++i)crc=(crc>>8)^table[(crc^p[i*stride])&255];
    return ~crc;
}

/** All offsets and allocation limits are checked before physical IO. */
static unsigned char *read_stored(ImagePack *pack,uint64_t offset,uint32_t bytes)
{
    uint64_t directory=HEADER_BYTES+(uint64_t)pack->count*ENTRY_BYTES;
    if(offset<directory || offset>pack->physical_bytes || !bytes || bytes>MAX_IMAGE_BYTES ||
       bytes>pack->physical_bytes-offset || mission_file_seek(pack->source,offset,SEEK_SET))return NULL;
    unsigned char *result=malloc(bytes);
    if(result && fread(result,1,bytes,pack->source)!=bytes) { free(result); result=NULL; }
    return result;
}

/** Checksummed Zstd contains image bytes or exact metadata, never a partially decoded stream. */
static unsigned char *unpack(ImagePack *pack,uint64_t offset,uint32_t bytes,size_t *length)
{
    unsigned char *stored=read_stored(pack,offset,bytes); if(!stored)return NULL;
    unsigned long long size=ZSTD_getFrameContentSize(stored,bytes);
    if(size==ZSTD_CONTENTSIZE_ERROR || size==ZSTD_CONTENTSIZE_UNKNOWN || !size || size>MAX_IMAGE_BYTES) { free(stored);return NULL; }
    unsigned char *raw=malloc((size_t)size);
    size_t decoded=raw?ZSTD_decompress(raw,(size_t)size,stored,bytes):ZSTD_CONTENTSIZE_ERROR;
    free(stored);
    if(decoded!=size) { free(raw); return NULL; }
    *length=(size_t)size; return raw;
}

/** Decode into caller storage when supplied; cached/partial readers may request owned storage. */
static unsigned char *decode_image(ImagePack *pack,uint64_t offset,uint32_t stored,uint32_t width,
                                    uint32_t height,uint32_t alpha_crc,uint32_t pixel_crc,
                                    unsigned char *destination)
{
    uint64_t pixels=(uint64_t)width*height;
    if(!width || !height || width>16383 || height>16383 || pixels>MAX_IMAGE_BYTES/4)return NULL;
    size_t size; unsigned char *raw=unpack(pack,offset,stored,&size);
    if(!raw)return NULL;
    unsigned char *image=NULL;
    if(size<16 || memcmp(raw,"WPI1",4))goto done;
    uint32_t webp=u32(raw+4),mask=u32(raw+8),patch=u32(raw+12);
    if((uint64_t)webp+mask+patch+16!=size || (mask && mask!=(pixels+7)/8) || (!mask && patch))goto done;
    WebPBitstreamFeatures features;
    if(WebPGetFeatures(raw+16,webp,&features)!=VP8_STATUS_OK || features.width!=width ||
       features.height!=height || features.has_animation || features.format<1 || features.format>2)goto done;
    image=destination?destination:malloc((size_t)pixels*4);
    if(!image || !WebPDecodeBGRAInto(raw+16,webp,image,(size_t)pixels*4,width*4))goto invalid;
    if(crc32_bytes(image+3,(size_t)pixels,4)!=alpha_crc)goto invalid;
    if(mask) {
        const unsigned char *bits=raw+16+webp,*rgb=bits+mask,*end=rgb+patch;
        for(size_t i=0;i<pixels;++i)if(bits[i/8]&(1u<<(i%8))) {
            if((size_t)(end-rgb)<3)goto invalid;
            memcpy(image+i*4,rgb,3);rgb+=3;
        }
        if(rgb!=end)goto invalid;
    }
    if(pixel_crc && crc32_bytes(image,(size_t)pixels*4,1)!=pixel_crc)goto invalid;
    goto done;
invalid:
    if(!destination)free(image);
    image=NULL;
done:
    free(raw); return image;
}

/** Recreate the original canonical alpha-run stream, keeping frame lengths and directories exact. */
static unsigned char *sparse_frame(unsigned char *pixels,size_t count,size_t expected)
{
    if(expected>MAX_IMAGE_BYTES)return NULL;
    unsigned char *result=malloc(expected); if(!result)return NULL;
    size_t cursor=0;
    for(size_t first=0;first<count;) {
        size_t last=first+1; int transparent=pixels[first*4+3]==0;
        while(last<count && (pixels[last*4+3]==0)==transparent && last-first<0x7fffffffu)++last;
        size_t literal=transparent?0:(last-first)*4;
        if(cursor>expected || expected-cursor<4+literal) { free(result);return NULL; }
        put32(result+cursor,(uint32_t)(last-first)|(transparent?0x80000000u:0));cursor+=4;
        if(literal) { memcpy(result+cursor,pixels+first*4,literal);cursor+=literal; }
        first=last;
    }
    if(cursor!=expected) { free(result);return NULL; }
    return result;
}

/** Load the small world tile directory; decoded images stay in a bounded LRU cache. */
static int open_world(ImagePack *pack)
{
    ImageEntry *plane=&pack->entries[1];
    uint64_t bytes=plane->stored;
    unsigned char *raw=read_stored(pack,plane->physical,plane->stored); if(!raw)return 0;
    int okay=0;
    if(bytes<20)goto done;
    pack->columns=u32(raw);pack->rows=u32(raw+4);pack->tile_size=u32(raw+8);pack->border=u32(raw+12);
    uint64_t tiles=(uint64_t)pack->columns*pack->rows;
    if(pack->tile_size<64 || pack->tile_size>2048 || !pack->border || pack->border>32 ||
       pack->border*2>=pack->tile_size || !tiles || tiles>65536 || bytes!=20+tiles*24 ||
       crc32_bytes(raw+20,(size_t)bytes-20,1)!=u32(raw+16) ||
       pack->columns!=(pack->width+pack->tile_size-1)/pack->tile_size ||
       pack->rows!=(pack->height+pack->tile_size-1)/pack->tile_size)goto done;
    pack->tiles=calloc((size_t)tiles,sizeof(*pack->tiles));if(!pack->tiles)goto done;
    for(size_t i=0;i<tiles;++i) {
        const unsigned char *p=raw+20+i*24;WorldTile *tile=&pack->tiles[i];
        tile->physical=u64(p);tile->stored=u32(p+8);tile->alpha_crc=u32(p+12);tile->width=u32(p+16);tile->height=u32(p+20);
        uint32_t x=(uint32_t)(i%pack->columns)*pack->tile_size,y=(uint32_t)(i/pack->columns)*pack->tile_size;
        uint32_t left=x>pack->border?x-pack->border:0,top=y>pack->border?y-pack->border:0;
        uint32_t right=x+pack->tile_size+pack->border,bottom=y+pack->tile_size+pack->border;
        if(right>pack->width)right=pack->width;if(bottom>pack->height)bottom=pack->height;
        if(tile->width!=right-left || tile->height!=bottom-top || !tile->stored || tile->stored>MAX_IMAGE_BYTES ||
           tile->physical<HEADER_BYTES+(uint64_t)pack->count*ENTRY_BYTES || tile->physical>pack->physical_bytes ||
           tile->stored>pack->physical_bytes-tile->physical)goto done;
    }
    okay=1;
done:
    free(raw);return okay;
}

ImagePack *image_pack_open(FILE *source,uint64_t physical_bytes)
{
    unsigned char header[HEADER_BYTES];
    if(mission_file_seek(source,0,SEEK_SET) || fread(header,1,sizeof(header),source)!=sizeof(header) ||
       memcmp(header,"H1IP",4) || u32(header+4)!=1 || u32(header+28))return NULL;
    ImagePack *pack=calloc(1,sizeof(*pack));if(!pack)return NULL;
    pack->source=source;pack->physical_bytes=physical_bytes;pack->kind=u32(header+8);pack->count=u32(header+12);
    pack->logical_bytes=u64(header+16);pack->current=UINT32_MAX;
    for(int i=0;i<TILE_CACHE;++i)pack->cache[i].index=UINT32_MAX;
    if(pack->kind<1 || pack->kind>3 || pack->count<2 || pack->count>65537 || !pack->logical_bytes ||
       pack->logical_bytes>INT64_MAX || HEADER_BYTES+(uint64_t)pack->count*ENTRY_BYTES>physical_bytes)goto invalid;
    size_t table_bytes=(size_t)pack->count*ENTRY_BYTES;
    unsigned char *table=malloc(table_bytes); if(!table)goto invalid;
    if(fread(table,1,table_bytes,source)!=table_bytes || crc32_bytes(table,table_bytes,1)!=u32(header+24)) {free(table);goto invalid;}
    pack->entries=calloc(pack->count,sizeof(*pack->entries));if(!pack->entries) {free(table);goto invalid;}
    uint64_t end=0;
    for(uint32_t i=0;i<pack->count;++i) {
        const unsigned char *p=table+i*ENTRY_BYTES;ImageEntry *entry=&pack->entries[i];
        entry->logical=u64(p);entry->length=u64(p+8);entry->physical=u64(p+16);entry->stored=u32(p+24);
        entry->codec=u32(p+28);entry->width=u32(p+32);entry->height=u32(p+36);entry->alpha_crc=u32(p+40);entry->pixel_crc=u32(p+44);
        if(entry->logical!=end || !entry->length || entry->length>pack->logical_bytes-end || !entry->stored ||
           entry->stored>MAX_IMAGE_BYTES || entry->physical<HEADER_BYTES+table_bytes || entry->physical>physical_bytes ||
           entry->stored>physical_bytes-entry->physical ||
           entry->codec!=(i==0?1:pack->kind==1?2:pack->kind==2?3:4)) { free(table);goto invalid; }
        end+=entry->length;
    }
    free(table);
    if(end!=pack->logical_bytes || pack->entries[0].length>1024*1024)goto invalid;
    size_t prefix_size;
    pack->prefix=unpack(pack,pack->entries[0].physical,pack->entries[0].stored,&prefix_size);
    if(!pack->prefix || prefix_size!=pack->entries[0].length)goto invalid;
    if(pack->kind==1 || pack->kind==2) {
        size_t minimum=pack->kind==1?32:44;
        if(prefix_size<minimum || memcmp(pack->prefix,pack->kind==1?"H1TX":"H1AN",4) || u32(pack->prefix+4)!=1)goto invalid;
        pack->width=u32(pack->prefix+16);pack->height=u32(pack->prefix+20);
        uint64_t pixels=(uint64_t)pack->width*pack->height;
        if(!pixels || pixels>MAX_IMAGE_BYTES/4)goto invalid;
        if(pack->kind==1) {
            if(prefix_size!=32 || (uint64_t)u32(pack->prefix+24)*u32(pack->prefix+28)!=pack->count-1)goto invalid;
        } else {
            uint32_t edges=u32(pack->prefix+36),frames=u32(pack->prefix+40);
            if(frames!=pack->count-1 || 44+(uint64_t)edges*8+(uint64_t)frames*8!=prefix_size)goto invalid;
            for(uint32_t i=0;i<frames;++i)if(u32(pack->prefix+44+edges*8+i*8)!=pack->entries[i+1].logical ||
                u32(pack->prefix+48+edges*8+i*8)!=pack->entries[i+1].length)goto invalid;
        }
        for(uint32_t i=1;i<pack->count;++i)if(pack->entries[i].width!=pack->width || pack->entries[i].height!=pack->height ||
            pack->entries[i].length>MAX_IMAGE_BYTES || (pack->kind==1 && pack->entries[i].length!=pixels*4))goto invalid;
    } else {
        if(prefix_size!=44 || pack->count!=2 || memcmp(pack->prefix,"H1WG",4) || u32(pack->prefix+4)!=1)goto invalid;
        pack->width=u32(pack->prefix+28);pack->height=u32(pack->prefix+32);
        if(!pack->width || !pack->height || pack->width>65536 || pack->height>65536 ||
           pack->entries[1].length!=(uint64_t)pack->width*pack->height*4 || !open_world(pack))goto invalid;
    }
    return pack;
invalid:
    image_pack_close(pack);return NULL;
}

uint64_t image_pack_size(const ImagePack *pack) { return pack->logical_bytes; }

/** Locate one overlapping tile and update its cache age once per requested row span. */
static unsigned char *world_tile(ImagePack *pack,uint32_t index)
{
    TileCache *slot=&pack->cache[0];
    for(int i=0;i<TILE_CACHE;++i) {
        if(pack->cache[i].index==index) {pack->cache[i].age=++pack->clock;return pack->cache[i].pixels;}
        if(pack->cache[i].age<slot->age)slot=&pack->cache[i];
    }
    WorldTile *tile=&pack->tiles[index];
    unsigned char *pixels=decode_image(pack,tile->physical,tile->stored,tile->width,tile->height,tile->alpha_crc,0,NULL);
    if(!pixels)return NULL;
    free(slot->pixels);slot->pixels=pixels;slot->index=index;slot->age=++pack->clock;return pixels;
}

/** Choose at most two tiles per axis; fixed global weights remove storage-tile discontinuities. */
static void world_axis(uint32_t point,uint32_t size,uint32_t border,uint32_t count,uint32_t *first,uint32_t *second,uint32_t *weight)
{
    uint32_t cell=point/size,within=point%size;
    *first=*second=cell;*weight=0;
    if(within<border && cell) {*first=cell-1;*weight=within+border;}
    else if(within>=size-border && cell+1<count) {*second=cell+1;*weight=within-(size-border);}
}

/** Read one plane row segment; common non-overlap spans use memcpy rather than pixel lookup. */
static int world_row(ImagePack *pack,uint32_t x,uint32_t y,uint32_t count,unsigned char *destination)
{
    uint32_t ya,yb,wy;world_axis(y,pack->tile_size,pack->border,pack->rows,&ya,&yb,&wy);
    while(count) {
        uint32_t xa,xb,wx;world_axis(x,pack->tile_size,pack->border,pack->columns,&xa,&xb,&wx);
        uint32_t within=x%pack->tile_size,span;
        if(xa!=xb)span=within<pack->border?pack->border-within:pack->tile_size-within;
        else span=within<pack->tile_size-pack->border?pack->tile_size-pack->border-within:pack->tile_size-within;
        if(span>count)span=count;
        unsigned char *parts[4];uint32_t widths[4],ids[4]={ya*pack->columns+xa,ya*pack->columns+xb,yb*pack->columns+xa,yb*pack->columns+xb};
        for(int k=0;k<4;++k) {
            uint32_t tx=(k%2?xb:xa)*pack->tile_size,ty=(k/2?yb:ya)*pack->tile_size;
            uint32_t left=tx>pack->border?tx-pack->border:0,top=ty>pack->border?ty-pack->border:0;
            unsigned char *pixels=world_tile(pack,ids[k]);if(!pixels)return 0;
            widths[k]=pack->tiles[ids[k]].width;
            parts[k]=pixels+((size_t)(y-top)*widths[k]+x-left)*4;
        }
        if(xa==xb && ya==yb)memcpy(destination,parts[0],span*4);
        else {
            uint32_t denominator=pack->border*2;
            for(uint32_t i=0;i<span;++i) {
                uint32_t horizontal=xa==xb?0:wx+i;
                for(int c=0;c<3;++c) {
                    uint32_t top=parts[0][i*4+c]*(denominator-horizontal)+parts[1][i*4+c]*horizontal;
                    uint32_t bottom=parts[2][i*4+c]*(denominator-horizontal)+parts[3][i*4+c]*horizontal;
                    destination[i*4+c]=(unsigned char)((top*(denominator-wy)+bottom*wy+denominator*denominator/2)/(denominator*denominator));
                }
                destination[i*4+3]=parts[0][i*4+3];
            }
        }
        x+=span;count-=span;destination+=span*4;
    }
    return 1;
}

size_t image_pack_read(ImagePack *pack,uint64_t position,void *destination,size_t bytes)
{
    size_t received=0;
    if(position>pack->logical_bytes)return 0;
    if(bytes>pack->logical_bytes-position)bytes=(size_t)(pack->logical_bytes-position);
    while(received<bytes) {
        uint32_t lo=0,hi=pack->count;
        while(lo+1<hi) {uint32_t mid=lo+(hi-lo)/2;if(pack->entries[mid].logical<=position)lo=mid;else hi=mid;}
        ImageEntry *entry=&pack->entries[lo];size_t within=(size_t)(position-entry->logical);
        size_t take=bytes-received;if(take>entry->length-within)take=(size_t)(entry->length-within);
        unsigned char *out=(unsigned char *)destination+received;
        if(!lo)memcpy(out,pack->prefix+within,take);
        else if(pack->kind==3) {
            size_t done=0;
            while(done<take) {
                uint64_t at=(uint64_t)within+done;uint32_t x=(uint32_t)(at/4%pack->width),y=(uint32_t)(at/4/pack->width);
                size_t row=take-done;if(row>(size_t)(pack->width-x)*4-at%4)row=(size_t)(pack->width-x)*4-at%4;
                if(at%4 || row%4) {
                    unsigned char pixel[4];if(!world_row(pack,x,y,1,pixel))return received+done;
                    size_t part=4-at%4;if(part>row)part=row;memcpy(out+done,pixel+at%4,part);done+=part;
                } else {if(!world_row(pack,x,y,(uint32_t)(row/4),out+done))return received+done;done+=row;}
            }
        } else if(pack->kind==1 && !within && take==entry->length && pack->current!=lo) {
            /* Texture loading already owns the complete output frame; avoid a second RGBA copy. */
            free(pack->decoded);pack->decoded=NULL;pack->current=UINT32_MAX;
            if(!decode_image(pack,entry->physical,entry->stored,entry->width,entry->height,
                             entry->alpha_crc,entry->pixel_crc,out))break;
        } else {
            if(pack->current!=lo) {
                free(pack->decoded);pack->decoded=NULL;pack->current=UINT32_MAX;
                unsigned char *pixels=decode_image(pack,entry->physical,entry->stored,entry->width,entry->height,entry->alpha_crc,entry->pixel_crc,NULL);
                if(!pixels)break;
                if(pack->kind==2) {pack->decoded=sparse_frame(pixels,(size_t)entry->width*entry->height,(size_t)entry->length);free(pixels);}
                else pack->decoded=pixels;
                if(!pack->decoded)break;pack->current=lo;
            }
            memcpy(out,pack->decoded+within,take);
        }
        position+=take;received+=take;
    }
    return received;
}

void image_pack_close(ImagePack *pack)
{
    if(!pack)return;
    for(int i=0;i<TILE_CACHE;++i)free(pack->cache[i].pixels);
    free(pack->entries);free(pack->prefix);free(pack->decoded);free(pack->tiles);free(pack);
}
