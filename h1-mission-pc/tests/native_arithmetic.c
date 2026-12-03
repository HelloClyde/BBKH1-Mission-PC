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

/** Exercise conversions through the same optimized game core used by movement.
 * A zero double used to enter an infinite significand-normalization loop. */
static unsigned check_conversions(void) {
    const uint64_t doubles[] = {0, UINT64_C(0x8000000000000000),
        UINT64_C(0x3ff0000000000000), UINT64_C(0xc004000000000000),
        1, UINT64_C(0x000fffffffffffff), UINT64_C(0x0010000000000000),
        UINT64_C(0x36a0000000000000), UINT64_C(0x380fffffe0000000),
        UINT64_C(0x47efffffe0000000), UINT64_C(0x7fefffffffffffff),
        UINT64_C(0x7ff0000000000000), UINT64_C(0xfff0000000000000),
        UINT64_C(0x7ff8000000000000), UINT64_C(0xfff8000000000001)};
    const uint singles[] = {0, 0x80000000u, 1, 0x007fffffu, 0x00800000u,
        0x3f800000u, 0xc0200000u, 0x7f7fffffu, 0x7f800000u, 0xff800000u, 0x7fc00000u};
    const int integers[] = {0, 1, -1, 16777217, -16777217, INT32_MAX, INT32_MIN};
    unsigned checks = 0;
    for (unsigned i=0; i<sizeof(doubles)/sizeof(doubles[0]); ++i) {
        volatile double value; memcpy((void *)&value, &doubles[i], 8);
        float converted=(float)value; uint expected; memcpy(&expected, &converted, 4);
        uint got=soft_f64_to_f32((uint)doubles[i], (uint)(doubles[i]>>32));
        int nan=(doubles[i]&UINT64_C(0x7ff0000000000000))==UINT64_C(0x7ff0000000000000) &&
                (doubles[i]&UINT64_C(0xfffffffffffff));
        if (nan ? ((got&0x7f800000u)!=0x7f800000u || !(got&0x7fffffu)) : got!=expected) {
            fprintf(stderr,"f64_to_f32 input=%016llx got=%08x expected=%08x\n",
                    (unsigned long long)doubles[i],got,expected); exit(1);
        }
        ++checks;
    }
    for (unsigned i=0; i<sizeof(singles)/sizeof(singles[0]); ++i) {
        volatile float value; memcpy((void *)&value, &singles[i], 4);
        double converted=(double)value; uint64_t expected; memcpy(&expected, &converted, 8);
        uint64_t got=soft_f32_to_f64(singles[i]);
        int nan=(singles[i]&0x7f800000u)==0x7f800000u && (singles[i]&0x7fffffu);
        if (nan ? ((got&UINT64_C(0x7ff0000000000000))!=UINT64_C(0x7ff0000000000000) ||
                   !(got&UINT64_C(0xfffffffffffff))) : got!=expected) {
            fprintf(stderr,"f32_to_f64 input=%08x got=%016llx expected=%016llx\n",
                    singles[i],(unsigned long long)got,(unsigned long long)expected); exit(1);
        }
        ++checks;
    }
    for (unsigned i=0; i<sizeof(integers)/sizeof(integers[0]); ++i) {
        volatile int value=integers[i]; float single=(float)value; double wide=(double)value;
        uint expected; uint64_t expected64; memcpy(&expected,&single,4); memcpy(&expected64,&wide,8);
        if (soft_i32_to_f32((uint)value)!=expected || soft_i32_to_f64((uint)value)!=expected64) {
            fprintf(stderr,"integer conversion input=%d\n",value); exit(1);
        }
        checks+=2;
    }
    return checks;
}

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
    unsigned conversions=check_conversions();
    printf("PASS %u native arithmetic and %u conversion cases, including signed zero and subnormals\n",checks,conversions);
#ifdef H1_PORTABLE_NATIVE
    portable_core_shutdown();
#else
    VirtualFree(data,0,MEM_RELEASE);
#endif
    return 0;
}
