/** 精确像素往返：包含透明隐藏RGB、空行、边界像素和不可压缩图。 */
#include "platform/texture_spans.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(v) do {if(!(v)){fprintf(stderr,"FAIL spans %d: %s\n",__LINE__,#v);return 1;}}while(0)

int main(void)
{
    uint32_t source[64*63],restored[64*63],random=2026;
    for (unsigned sample=0;sample<40;++sample) {
        memset(source,0,sizeof(source));
        for (unsigned i=0;i<90;++i) {
            random=random*1664525u+1013904223u;
            unsigned pos=random%(64*63);
            source[pos]=random; /* 不根据alpha跳过隐藏RGB。 */
        }
        source[0]=0x0000ff00;source[64*63-1]=0x00123456;
        TextureSpans *spans=texture_spans_pack(source,64,63);CHECK(spans && spans->bytes<sizeof(source));
        memset(restored,0xff,sizeof(restored));texture_spans_expand(spans,restored);
        CHECK(!memcmp(source,restored,sizeof(source)));texture_spans_free(spans);
    }
    memset(source,0,sizeof(source));
    TextureSpans *empty=texture_spans_pack(source,64,63);CHECK(empty);
    memset(restored,0xff,sizeof(restored));texture_spans_expand(empty,restored);
    CHECK(!memcmp(source,restored,sizeof(source)));texture_spans_free(empty);
    for(unsigned i=0;i<64*63;++i)source[i]=0x00123456;
    CHECK(!texture_spans_pack(source,64,63)); /* RGB非零的透明图不能被当空白丢掉。 */
    CHECK(!texture_spans_pack(source,0,1) && !texture_spans_pack(source,65536,1));
    puts("PASS 40 exact RGBA roundtrips,hidden RGB,empty rows/canvas,edge pixels and dense fallback");
    return 0;
}
