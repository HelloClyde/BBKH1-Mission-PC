#include "runtime/float32.h"
#include "runtime/float64.h"
#include "compat/scalar_types.h"
#ifdef H1_PORTABLE_NATIVE
#include "portable/core.h"
#include "platform/runtime.h"
SdlGameRuntime g_sdl_runtime;
#else
#include <windows.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;
#ifndef H1_PORTABLE_NATIVE
void native_trap(unsigned reason) { fprintf(stderr,"Arithmetic trap %u\n",reason); exit(1); }
#endif

int main(void) {
#ifdef H1_PORTABLE_NATIVE
    if (!portable_core_initialize()) return 1;
#else
    void *data=VirtualAlloc((void *)0x83c00000u,0xe0000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
    if(data!=(void *)0x83c00000u)return 1;
    memcpy((void *)0x83c6a2d0u,game_initial_data,game_initial_data_size);
#endif
    const double inputs[]={0.0,-0.0,1.0,-2.0,0.25,3.5,1024.0,1e-20,1e20};
    uint (*f32[4])(uint,uint)={soft_f32_add,soft_f32_subtract,soft_f32_multiply,soft_f32_divide};
    ulonglong (*f64[4])(uint,uint,uint,uint)={soft_f64_add,soft_f64_subtract,soft_f64_multiply,soft_f64_divide};
    unsigned checks=0;
    for(unsigned op=0;op<4;op++)for(unsigned i=0;i<9;i++)for(unsigned j=0;j<9;j++) {
        if(op==3 && inputs[j]==0)continue;
        volatile float a=(float)inputs[i],b=(float)inputs[j];
        float expected=op==0?a+b:op==1?a-b:op==2?a*b:a/b;
        uint x,y,want;memcpy(&x,(const void *)&a,4);memcpy(&y,(const void *)&b,4);memcpy(&want,&expected,4);
        uint got=f32[op](x,y);
        if(got!=want){fprintf(stderr,"f32 op=%u inputs=%u,%u got=%08x expected=%08x\n",op,i,j,got,want);return 1;}
        volatile double c=inputs[i],d=inputs[j];
        double expected64=op==0?c+d:op==1?c-d:op==2?c*d:c/d;
        uint64_t u,v,want64;memcpy(&u,(const void *)&c,8);memcpy(&v,(const void *)&d,8);memcpy(&want64,&expected64,8);
        uint64_t got64=f64[op]((uint)u,(uint)(u>>32),(uint)v,(uint)(v>>32));
        if(got64!=want64){fprintf(stderr,"f64 op=%u inputs=%u,%u got=%016llx expected=%016llx\n",op,i,j,(unsigned long long)got64,(unsigned long long)want64);return 1;}
        checks+=2;
    }
    printf("PASS %u native float/double arithmetic cases, including both return words\n",checks);
#ifdef H1_PORTABLE_NATIVE
    portable_core_shutdown();
#else
    VirtualFree(data,0,MEM_RELEASE);
#endif
    return 0;
}
