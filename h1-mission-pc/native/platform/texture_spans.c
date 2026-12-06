#include "platform/texture_spans.h"
#include <stdlib.h>
#include <string.h>

TextureSpans *texture_spans_pack(const uint32_t *pixels, unsigned width, unsigned height)
{
    if (!pixels || !width || !height || width>UINT16_MAX || height>UINT16_MAX ||
        (size_t)height>SIZE_MAX/(width*sizeof(*pixels))) return NULL;
    size_t raw=(size_t)width*height*sizeof(*pixels),count=0;
    TextureSpans *spans=calloc(1,sizeof(*spans));
    if (!spans) return NULL;
    spans->rows=malloc((size_t)height*sizeof(*spans->rows));
    if (!spans->rows) { free(spans); return NULL; }
    for (unsigned y=0;y<height;++y) {
        const uint32_t *row=pixels+(size_t)y*width;
        unsigned first=0,last=width;
        while (first<last && !row[first]) first++;
        while (last>first && !row[last-1]) last--;
        spans->rows[y]=(TexturePixelRow){(uint32_t)count,(uint16_t)first,(uint16_t)last};
        count+=last-first;
    }
    spans->bytes=sizeof(*spans)+(size_t)height*sizeof(*spans->rows)+count*sizeof(*pixels);
    if (spans->bytes>=raw) { texture_spans_free(spans); return NULL; }
    spans->pixels=malloc(count ? count*sizeof(*pixels) : sizeof(*pixels));
    if (!spans->pixels) { texture_spans_free(spans); return NULL; }
    for (unsigned y=0;y<height;++y) {
        TexturePixelRow row=spans->rows[y];
        memcpy(spans->pixels+row.offset,pixels+(size_t)y*width+row.first,
            (size_t)(row.past_last-row.first)*sizeof(*pixels));
    }
    spans->width=width;spans->height=height;
    return spans;
}

void texture_spans_expand(const TextureSpans *spans, uint32_t *pixels)
{
    memset(pixels,0,(size_t)spans->width*spans->height*sizeof(*pixels));
    for (unsigned y=0;y<spans->height;++y) {
        TexturePixelRow row=spans->rows[y];
        memcpy(pixels+(size_t)y*spans->width+row.first,spans->pixels+row.offset,
            (size_t)(row.past_last-row.first)*sizeof(*pixels));
    }
}

void texture_spans_free(TextureSpans *spans)
{
    if (spans) { free(spans->rows);free(spans->pixels);free(spans); }
}
