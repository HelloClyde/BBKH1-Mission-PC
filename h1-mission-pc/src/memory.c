#include "mission.h"
#include <string.h>
#include <limits.h>
uint32_t mission_fault(Mission *m, uint32_t pc, const char *why) {
    fprintf(stderr, "FAULT pc=%08x ra=%08x sp=%08x: %s\n", pc, m->r[31], m->r[29], why);
    m->failed = m->quit = 1; return 0;
}
uint8_t *mission_ptr(Mission *m, uint32_t a, uint32_t n) {
    uint32_t off = a - 0x80000000u;
    if (off > 0x4000000u || n > 0x4000000u-off) {
        char msg[100]; snprintf(msg, sizeof(msg), "memory %08x size %u", a, n);
        mission_fault(m, m->pc, msg); return m->ram;
    }
    return m->ram + off;
}
uint8_t mission_ld8(Mission *m, uint32_t a) { return *mission_ptr(m,a,1); }
uint16_t mission_ld16(Mission *m, uint32_t a) { uint8_t *p=mission_ptr(m,a,2); return p[0]|p[1]<<8; }
uint32_t mission_ld32(Mission *m, uint32_t a) { uint8_t *p=mission_ptr(m,a,4); return p[0]|p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24; }
void mission_st8(Mission *m, uint32_t a, uint32_t v) { *mission_ptr(m,a,1)=(uint8_t)v; }
void mission_st16(Mission *m, uint32_t a, uint32_t v) { uint8_t *p=mission_ptr(m,a,2); p[0]=(uint8_t)v; p[1]=(uint8_t)(v>>8); }
void mission_st32(Mission *m, uint32_t a, uint32_t v) { uint8_t *p=mission_ptr(m,a,4); for(int i=0;i<4;i++)p[i]=(uint8_t)(v>>(i*8)); }
uint32_t mission_lwlr(Mission *m,uint32_t a,uint32_t v,int left) {
    unsigned s=(a&3)*8; uint32_t w=mission_ld32(m,a&~3u);
    return left ? (v & (0x00ffffffu>>s)) | (w<<(24-s)) : (v & (0xffffff00u<<(24-s))) | (w>>s);
}
void mission_swlr(Mission *m,uint32_t a,uint32_t v,int left) {
    unsigned b=a&3; uint32_t p=a&~3u;
    if(left) { for(unsigned i=0;i<=b;i++)mission_st8(m,p+i,v>>((3-b+i)*8)); }
    else { for(unsigned i=b;i<4;i++)mission_st8(m,p+i,v>>((i-b)*8)); }
}
void mission_div(Mission *m,uint32_t a,uint32_t b,int sign) {
    if(!b) { m->lo=sign && (int32_t)a<0 ? 1u:UINT32_MAX; m->hi=a; }
    else if(sign) { m->lo=(uint32_t)((int64_t)(int32_t)a/(int32_t)b); m->hi=(uint32_t)((int64_t)(int32_t)a%(int32_t)b); }
    else { m->lo=a/b; m->hi=a%b; }
}
uint32_t mission_clz(uint32_t v) { uint32_t n=0; if(!v)return 32; while(!(v&0x80000000u)){n++;v<<=1;} return n; }
uint32_t mission_alloc(Mission *m,uint32_t size) {
    if(!size || size>0x2000000u)return 0;
    size=(size+15)&~15u;
    for(uint32_t p=0x81000000;p<m->heap;) {
        uint32_t n=mission_ld32(m,p);
        if(!mission_ld32(m,p+4) && n>=size) {
            if(n>=size+32) { mission_st32(m,p+size+16,n-size-16); mission_st32(m,p+size+20,0); mission_st32(m,p,size); }
            mission_st32(m,p+4,1); return p+16;
        }
        p+=n+16;
    }
    if(m->heap+size+16>0x83b00000u)return 0;
    uint32_t p=m->heap; mission_st32(m,p,size);mission_st32(m,p+4,1);m->heap+=size+16;return p+16;
}
void mission_free(Mission *m,uint32_t ptr) {
    if(!ptr)return;
    mission_st32(m,ptr-12,0);
    for(uint32_t p=0x81000000;p<m->heap;) {
        uint32_t n=mission_ld32(m,p), next=p+n+16;
        if(next<m->heap && !mission_ld32(m,p+4) && !mission_ld32(m,next+4)) {
            mission_st32(m,p,n+16+mission_ld32(m,next));continue;
        }
        p=next;
    }
}
