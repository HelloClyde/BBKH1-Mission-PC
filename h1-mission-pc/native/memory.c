#include "platform.h"
#include <stdlib.h>
uint8_t *mission_ptr(PcRuntime *m,uint32_t a,uint32_t n){(void)m;(void)n;return (uint8_t *)(uintptr_t)a;}
uint8_t mission_ld8(PcRuntime *m,uint32_t a){return *mission_ptr(m,a,1);}
uint16_t mission_ld16(PcRuntime *m,uint32_t a){uint8_t *p=mission_ptr(m,a,2);return p[0]|p[1]<<8;}
uint32_t mission_ld32(PcRuntime *m,uint32_t a){uint8_t *p=mission_ptr(m,a,4);return p[0]|p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
void mission_st8(PcRuntime *m,uint32_t a,uint32_t v){*mission_ptr(m,a,1)=(uint8_t)v;}
void mission_st16(PcRuntime *m,uint32_t a,uint32_t v){uint8_t *p=mission_ptr(m,a,2);p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);}
void mission_st32(PcRuntime *m,uint32_t a,uint32_t v){uint8_t *p=mission_ptr(m,a,4);for(int i=0;i<4;i++)p[i]=(uint8_t)(v>>(i*8));}
uint32_t mission_alloc(PcRuntime *m,uint32_t size){(void)m;return (uint32_t)(uintptr_t)malloc(size);}
void mission_free(PcRuntime *m,uint32_t pointer){(void)m;free((void *)(uintptr_t)pointer);}
uint32_t mission_fault(PcRuntime *m,uint32_t where,const char *why){fprintf(stderr,"Native runtime error %08x: %s\n",where,why);m->failed=1;longjmp(m->exit_point,1);}
void native_trap(unsigned n){mission_fault(&platform,n,"invalid arithmetic");}
uint32_t platform_call(unsigned t,unsigned off,const uint32_t *args){uint32_t v=platform_invoke(&platform,t,off,args);if(platform.quit)longjmp(platform.exit_point,1);return v;}
