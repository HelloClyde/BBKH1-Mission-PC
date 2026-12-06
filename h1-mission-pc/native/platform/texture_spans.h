#ifndef MISSION_TEXTURE_SPANS_H
#define MISSION_TEXTURE_SPANS_H
#include <stddef.h>
#include <stdint.h>

typedef struct TexturePixelRow {
    uint32_t offset;
    uint16_t first, past_last;
} TexturePixelRow;
typedef struct TextureSpans {
    unsigned width, height;
    size_t bytes;
    TexturePixelRow *rows;
    uint32_t *pixels;
} TextureSpans;

/** 仅省略RGBA四字节全零的外围行片段；不丢弃alpha为零但RGB非零的像素。 */
TextureSpans *texture_spans_pack(const uint32_t *pixels, unsigned width, unsigned height);
/** 无损还原完整画布，源/目标坐标及所有隐藏RGB保持原样。 */
void texture_spans_expand(const TextureSpans *spans, uint32_t *pixels);
void texture_spans_free(TextureSpans *spans);
#endif
