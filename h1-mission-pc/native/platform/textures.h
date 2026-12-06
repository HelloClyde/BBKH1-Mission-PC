#ifndef MISSION_TEXTURES_H
#define MISSION_TEXTURES_H
#include <stdint.h>
#include <stddef.h>
#include "platform/texture_spans.h"
struct SdlGameRuntime;
/** 查询解码对象对应的稳定资源 ID，供素材和绘图诊断复用。 */
uint32_t sdl_texture_resource_id(struct SdlGameRuntime *runtime, uint32_t decoded_address);
/** Query an accepted texture's logical column count without decoding its pixels. */
unsigned sdl_texture_columns(struct SdlGameRuntime *runtime, unsigned resource_id);
typedef struct TextureAlphaRow {
    uint16_t first, past_last;
} TextureAlphaRow;

typedef struct TextureFrameInfo {
    uint32_t resource_id, tile_index, width, height;
} TextureFrameInfo;

/** 只解析原帧/插帧身份和尺寸；没有替换素材时返回0，不解码像素。 */
int sdl_texture_frame_info(struct SdlGameRuntime *runtime, uint32_t decoded_address,
    uint32_t tile_index, uint32_t logical_tile_width, uint32_t logical_tile_height,
    TextureFrameInfo *info);

typedef struct TextureTile {
    uint32_t resource_id, tile_index;
    uint32_t width, height;
    uint32_t *pixels;
    struct TextureTile *next;
    TextureAlphaRow *alpha_rows;
    size_t cache_bytes;
    TextureSpans *spans;
} TextureTile;

/** 记录刚加载的资源 ID 与原数据地址；不改变原数据或资源编号。 */
void sdl_texture_source_register(uint32_t resource_id, uint32_t source_address);
/** 将复制后的解码图像地址关联到原资源 ID。 */
void sdl_texture_bind_decoded(struct SdlGameRuntime *runtime, uint32_t source_address,
                              uint32_t decoded_address);
/** 释放解码地址的绑定，避免堆地址复用时读到旧素材。 */
void sdl_texture_unbind_decoded(struct SdlGameRuntime *runtime, uint32_t decoded_address);
/** 加载对应图格的真实分辨率像素；没有替换素材时返回 NULL。 */
const TextureTile *sdl_texture_tile(struct SdlGameRuntime *runtime, uint32_t decoded_address,
                                    uint32_t tile_index, uint32_t logical_tile_width,
                                    uint32_t logical_tile_height);
/** GPU上传临时视图：像素仅有效至下一次GPU图格查询，上传前无损展开共享缓存。 */
int sdl_texture_gpu_tile(struct SdlGameRuntime *runtime, uint32_t decoded_address,
    uint32_t tile_index, uint32_t logical_width, uint32_t logical_height, TextureTile *view);
/** 关闭素材文件，释放有界的 LRU 图格缓存及地址映射。 */
void sdl_textures_shutdown(struct SdlGameRuntime *runtime);
#endif
