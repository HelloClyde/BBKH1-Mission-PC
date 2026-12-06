#include <errno.h>
#include "platform/asset_file.h"
#include "platform/textures.h"
#include "platform/runtime.h"
#include "platform/ui_digits.h"
#include "platform/animation_pack.h"
#include "platform/actor_animation.h"
#include <stdlib.h>
#include <string.h>

#define RESOURCE_LIMIT 15000u
typedef struct TextureHeader {
    char magic[4];
    uint32_t version, logical_width, logical_height, width, height, columns, rows;
} TextureHeader;
_Static_assert(sizeof(TextureHeader) == 32, "H1TX header size");
typedef struct TextureResource {
    TextureHeader header;
    int checked, available;
    int animation_checked;
    AnimationPack *animation;
} TextureResource;
typedef struct ImageBinding {
    uint32_t address, resource_id;
    struct ImageBinding *next;
} ImageBinding;
typedef struct TextureState {
    uint32_t sources[RESOURCE_LIMIT + 1];
    TextureResource resources[RESOURCE_LIMIT + 1];
    ImageBinding *bindings;
    TextureTile *tiles;
    size_t cached_bytes, peak_cached_bytes, scratch_bytes;
    uint32_t *scratch;
    uint64_t gpu_prepare_ticks;
} TextureState;

/** 按需创建宿主专有的素材状态，原游戏记录不保存此指针。 */
static TextureState *texture_state(SdlGameRuntime *runtime)
{
    if (!runtime->textures)
        runtime->textures = calloc(1, sizeof(TextureState));
    if (!runtime->textures)
        runtime_fail(runtime, 0, "texture state allocation");
    return runtime->textures;
}

/** 注册资源的当前原地址，同时移除已被同一堆地址覆盖的旧来源。 */
void sdl_texture_source_register(uint32_t resource_id, uint32_t source_address)
{
    if (!resource_id || resource_id > RESOURCE_LIMIT)
        return;
    TextureState *state = texture_state(&g_sdl_runtime);
    if (!state->sources[resource_id] && g_sdl_runtime.trace_log)
        fprintf(g_sdl_runtime.trace_log, "IMAGE_RESOURCE %u\n", resource_id);
    for (unsigned id = 1; id <= RESOURCE_LIMIT; ++id)
        if (state->sources[id] == source_address)
            state->sources[id] = 0;
    state->sources[resource_id] = source_address;
}

/** 移除某个已释放或将被重新绑定的解码地址。 */
void sdl_texture_unbind_decoded(SdlGameRuntime *runtime, uint32_t decoded_address)
{
    if (!runtime->textures)
        return;
    for (ImageBinding **link = &runtime->textures->bindings; *link;) {
        if ((*link)->address == decoded_address) {
            ImageBinding *removed = *link;
            *link = removed->next;
            free(removed);
        } else
            link = &(*link)->next;
    }
}

/** 在原图复制完成后保留资源身份，原缓存随后可安全释放。 */
void sdl_texture_bind_decoded(SdlGameRuntime *runtime, uint32_t source_address,
                              uint32_t decoded_address)
{
    TextureState *state = texture_state(runtime);
    sdl_texture_unbind_decoded(runtime, decoded_address);
    for (unsigned id = 1; id <= RESOURCE_LIMIT; ++id) {
        if (state->sources[id] != source_address)
            continue;
        ImageBinding *binding = malloc(sizeof(*binding));
        if (!binding) {
            runtime_fail(runtime, 0, "image binding allocation");
            return;
        }
        *binding = (ImageBinding){decoded_address, id, state->bindings};
        state->bindings = binding;
        return;
    }
}

/** 按配置目录和稳定资源 ID 构造生成纹理路径。 */
static void texture_path(SdlGameRuntime *runtime, uint32_t resource_id, char path[320])
{
    /* PC-only UI art is independent of the selected game texture profile. */
    if (resource_id == 15000) {
        strcpy(path,"data/ui/map-view.h1tx");
        return;
    }
    const char *directory = runtime->display.texture_directory[0]
                                ? runtime->display.texture_directory
                                : "data/textures";
    snprintf(path, 320, "%s/%05u.h1tx", directory, resource_id);
}

/** 检查一次替换图集的头部和长度，不为每个素材长期占用文件句柄。 */
static TextureResource *texture_resource(SdlGameRuntime *runtime, uint32_t resource_id)
{
    TextureResource *resource = &texture_state(runtime)->resources[resource_id];
    if (resource->checked)
        return resource->available ? resource : NULL;
    resource->checked = 1;
    /* 数字始终由 C 矢量轮廓生成，优先于旧原图和已存在的 AI 替换纹理。 */
    if (resource_id == 17) {
        resource->header = (TextureHeader){"H1TX", 1, 8, 240,
            (8u * display_width(runtime) + 479) / 480,
            (240u * display_height(runtime) + 271) / 272, 1, 1};
        resource->available = 1;
        if (runtime->trace_log)
            fprintf(runtime->trace_log, "UI_DIGITS C-vector logical=8x240 physical=%ux%u\n",
                    resource->header.width, resource->header.height);
        return resource;
    }
    char path[320];
    texture_path(runtime, resource_id, path);
    AssetFile *file = asset_file_open(path, "rb");
    if (!file) {
        if (errno != ENOENT) runtime_fail(runtime, resource_id, "HD resource open");
        return NULL;
    }
    TextureHeader *header = &resource->header;
    int valid =
        asset_file_read(header, 1, sizeof(*header), file) == sizeof(*header) &&
        !memcmp(header->magic, "H1TX", 4) && header->version == 1 && header->logical_width &&
        header->logical_height && header->width && header->height && header->columns &&
        header->rows && header->columns <= 65535 && header->rows <= 65535 &&
        header->width <= 16384 && header->height <= 16384 &&
        (uint64_t)header->width * header->height * header->columns * header->rows <= 512000000u;
    uint64_t expected = sizeof(*header) + (uint64_t)header->width * header->height *
                                              header->columns * header->rows * 4;
    if (valid && !asset_file_seek(file, 0, SEEK_END))
        valid = (uint64_t)asset_file_tell(file) == expected;
    else
        valid = 0;
    asset_file_close(file);
    if (!valid) {
        runtime_fail(runtime, resource_id, "invalid or truncated HD texture");
        return NULL;
    }
    resource->available = 1;
    if (runtime->trace_log)
        fprintf(runtime->trace_log, "TEXTURE %u logical=%ux%u physical=%ux%u grid=%ux%u\n",
                resource_id, header->logical_width, header->logical_height, header->width,
                header->height, header->columns, header->rows);
    return resource;
}

/** Actor metadata reuses the validated HD grid, independent of animation pose count. */
unsigned sdl_texture_columns(SdlGameRuntime *runtime, unsigned resource_id)
{
    if (!resource_id || resource_id > RESOURCE_LIMIT) return 0;
    TextureResource *resource = texture_resource(runtime, resource_id);
    return resource ? resource->header.columns : 0;
}

/** Load only the optional animation directory; intermediate pixels share the existing LRU. */
static AnimationPack *texture_animation(SdlGameRuntime *runtime, unsigned id, TextureResource *resource)
{
    if (!resource->animation_checked) {
        resource->animation_checked = 1;
        char path[320];
        const char *directory = runtime->display.texture_directory[0] ? runtime->display.texture_directory : "data/textures";
        snprintf(path, sizeof(path), "%s/animations/%05u.h1an", directory, id);
        TextureHeader *header = &resource->header;
        resource->animation = animation_pack_open(runtime, path, header->logical_width, header->logical_height,
            header->columns, header->rows);
    }
    return resource->animation;
}

/** 丢弃最近最少使用的图格；缓存不保留整个高清动画图集。 */
static void texture_evict_last(SdlGameRuntime *runtime, TextureState *state)
{
    if (runtime->profile.output) runtime->profile.texture_evictions++;
    TextureTile **link = &state->tiles;
    while ((*link)->next)
        link = &(*link)->next;
    TextureTile *removed = *link;
    state->cached_bytes -= removed->cache_bytes;
    texture_spans_free(removed->spans);
    free(removed->alpha_rows);
    free(removed->pixels);
    free(removed);
    *link = NULL;
}

/** 根据解码地址查找资源身份，不依赖该资源是否有高清替换文件。 */
uint32_t sdl_texture_resource_id(SdlGameRuntime *runtime, uint32_t decoded_address)
{
    TextureState *state = runtime->textures;
    if (!state)
        return 0;
    for (ImageBinding *binding = state->bindings; binding; binding = binding->next)
        if (binding->address == decoded_address)
            return binding->resource_id;
    return 0;
}

/** 查询稳定帧身份和画布尺寸，GPU命中时无需读取/解码像素。 */
int sdl_texture_frame_info(SdlGameRuntime *runtime, uint32_t decoded_address,
    uint32_t tile_index, uint32_t logical_tile_width, uint32_t logical_tile_height,
    TextureFrameInfo *info)
{
    uint32_t resource_id = sdl_texture_resource_id(runtime,decoded_address);
    if (!resource_id) return 0;
    TextureResource *resource = texture_resource(runtime,resource_id);
    if (!resource) return 0;
    TextureHeader *header = &resource->header;
    if (header->logical_width != logical_tile_width || header->logical_height != logical_tile_height ||
        tile_index >= (uint64_t)header->columns * header->rows) {
        runtime_fail(runtime,resource_id,"HD texture logical grid mismatch"); return 0;
    }
    *info = (TextureFrameInfo){resource_id,tile_index,header->width,header->height};
    if (runtime->animation_resource == resource_id && tile_index == runtime->animation_after) {
        AnimationPack *pack = texture_animation(runtime,resource_id,resource);
        unsigned frame;
        if (animation_pack_frame(pack,runtime->animation_before,tile_index,runtime->animation_fraction,&frame)) {
            if (frame == UINT32_MAX) info->tile_index = runtime->animation_before;
            else {
                info->tile_index = 0x80000000u | frame;
                animation_pack_dimensions(pack,&info->width,&info->height);
            }
        }
    }
    return 1;
}

/** 取得原图格对应的高清图格，并按字节预算维护LRU。 */
static const TextureTile *texture_get(SdlGameRuntime *runtime, uint32_t decoded_address,
    uint32_t tile_index, uint32_t logical_tile_width, uint32_t logical_tile_height, int for_gpu)
{
    TextureFrameInfo info;
    if (!sdl_texture_frame_info(runtime,decoded_address,tile_index,logical_tile_width,logical_tile_height,&info)) return NULL;
    TextureState *state = runtime->textures;
    uint32_t resource_id = info.resource_id;
    TextureResource *resource = &state->resources[resource_id];
    TextureHeader *header = &resource->header;
    tile_index = info.tile_index;
    int animated = (tile_index & 0x80000000u) != 0;
    unsigned animation_frame = tile_index & 0x7fffffffu;
    for (TextureTile **link = &state->tiles; *link; link = &(*link)->next) {
        TextureTile *tile = *link;
        if (tile->resource_id == resource_id && tile->tile_index == tile_index && (for_gpu || !tile->spans)) {
            if (runtime->profile.output) runtime->profile.texture_hits++;
            *link = tile->next;
            tile->next = state->tiles;
            state->tiles = tile;
            return tile;
        }
    }
    unsigned physical_width = info.width, physical_height = info.height;
    size_t bytes = (size_t)physical_width * physical_height * 4;
    if (runtime->profile.output) runtime->profile.texture_misses++;
    size_t budget = runtime->display.texture_cache_bytes ? runtime->display.texture_cache_bytes
                                                         : 64u * 1024u * 1024u;
    if (bytes > budget) {
        runtime_fail(runtime, resource_id, "HD tile exceeds configured cache_mb");
        return NULL;
    }
    int compact = for_gpu && bytes <= 8u*1024u*1024u;
    size_t row_bytes = for_gpu ? 0 : (size_t)physical_height * sizeof(TextureAlphaRow);
    if (row_bytes > budget - bytes) row_bytes = 0;
    while (!compact && state->tiles && state->cached_bytes + bytes + row_bytes > budget)
        texture_evict_last(runtime, state);
    TextureTile *tile = calloc(1, sizeof(*tile));
    if (!tile) {
        runtime_fail(runtime, resource_id, "HD tile allocation");
        return NULL;
    }
    tile->pixels = malloc(bytes);
    if (!tile->pixels) {
        free(tile);
        runtime_fail(runtime, resource_id, "HD tile pixel allocation");
        return NULL;
    }
    uint64_t profile_start = sdl_profile_clock(runtime);
    int loaded;
    if (animated) {
        loaded = animation_pack_decode(resource->animation, animation_frame, tile->pixels);
    } else if (resource_id == 17) {
        ui_digits_render(tile->pixels, header->width, header->height);
        loaded = 1;
    } else {
        char path[320];
        texture_path(runtime, resource_id, path);
        AssetFile *file = asset_file_open(path, "rb");
        loaded = file &&
                 !asset_file_seek(file, (int64_t)(sizeof(*header) + (uint64_t)tile_index * bytes), SEEK_SET) &&
                 asset_file_read(tile->pixels, 1, bytes, file) == bytes;
        if (file)
            asset_file_close(file);
    }
    sdl_profile_section(runtime, PROFILE_TEXTURE_READ, profile_start);
    if (loaded && runtime->profile.output) runtime->profile.texture_bytes += bytes;
    if (!loaded) {
        free(tile->pixels);
        free(tile);
        runtime_fail(runtime, resource_id, "HD tile read");
        return NULL;
    }
    tile->resource_id = resource_id;
    tile->tile_index = tile_index;
    tile->width = physical_width;
    tile->height = physical_height;
    if (compact) tile->spans=texture_spans_pack(tile->pixels,physical_width,physical_height);
    if (tile->spans) { free(tile->pixels);tile->pixels=NULL; }
    /* 只缓存新图中实际 alpha 非零的行区间；不透明绘制仍读取整格 RGB。 */
    if (row_bytes) tile->alpha_rows = malloc(row_bytes);
    if (tile->alpha_rows) {
        for (unsigned y = 0; y < tile->height; ++y) {
            const uint32_t *row = tile->pixels + (size_t)y * tile->width;
            unsigned first = 0, past_last = tile->width;
            while (first < past_last && !(row[first] >> 24)) ++first;
            while (past_last > first && !(row[past_last - 1] >> 24)) --past_last;
            tile->alpha_rows[y] = (TextureAlphaRow){(uint16_t)first,(uint16_t)past_last};
        }
    } else row_bytes = 0;
    tile->cache_bytes = tile->spans ? tile->spans->bytes : bytes + row_bytes;
    while (state->tiles && state->cached_bytes + tile->cache_bytes > budget)
        texture_evict_last(runtime,state);
    tile->next = state->tiles;
    state->tiles = tile;
    state->cached_bytes += tile->cache_bytes;
    if (state->cached_bytes>state->peak_cached_bytes) state->peak_cached_bytes=state->cached_bytes;
    if (runtime->trace_log)
        fprintf(runtime->trace_log, "TEXTURE_TILE %u %u\n", resource_id, tile_index);
    return tile;
}

/** CPU调用者仍取得稳定完整像素，保留原图命中测试和软件绘制接口。 */
const TextureTile *sdl_texture_tile(SdlGameRuntime *runtime, uint32_t address,
    uint32_t frame, uint32_t width, uint32_t height)
{
    return texture_get(runtime,address,frame,width,height,0);
}

/** GPU上传立即消费视图；共享展开缓冲最多8MiB，不随帧数增长。 */
int sdl_texture_gpu_tile(SdlGameRuntime *runtime, uint32_t address,
    uint32_t frame, uint32_t width, uint32_t height, TextureTile *view)
{
    uint64_t start=sdl_profile_clock(runtime);
    const TextureTile *tile=texture_get(runtime,address,frame,width,height,1);
    if (!tile) return 0;
    *view=*tile;
    if (tile->spans) {
        TextureState *state=runtime->textures;
        size_t bytes=(size_t)tile->width*tile->height*4;
        if (state->scratch_bytes<bytes) {
            uint32_t *pixels=realloc(state->scratch,bytes);
            if (!pixels) { runtime_fail(runtime,tile->resource_id,"GPU upload scratch allocation");return 0; }
            state->scratch=pixels;state->scratch_bytes=bytes;
        }
        texture_spans_expand(tile->spans,state->scratch);
        view->pixels=state->scratch;view->spans=NULL;
    }
    if (start) ((TextureState *)runtime->textures)->gpu_prepare_ticks+=sdl_profile_clock(runtime)-start;
    view->next=NULL;
    return 1;
}

/** 集中释放素材文件、图格缓存和地址绑定。 */
void sdl_textures_shutdown(SdlGameRuntime *runtime)
{
    sdl_actor_animation_shutdown(runtime);
    TextureState *state = runtime->textures;
    if (!state)
        return;
    if (runtime->profile.frequency && runtime->trace_log) {
        fprintf(runtime->trace_log,"CPU_TILE_CACHE,%zu,%zu\n",state->peak_cached_bytes,state->scratch_bytes);
        fprintf(runtime->trace_log,"CPU_GPU_PREP_MS,%.6f\n",state->gpu_prepare_ticks*1000.0/runtime->profile.frequency);
    }
    while (state->tiles)
        texture_evict_last(runtime, state);
    while (state->bindings) {
        ImageBinding *binding = state->bindings;
        state->bindings = binding->next;
        free(binding);
    }
    for (unsigned id = 0; id <= RESOURCE_LIMIT; ++id)
        animation_pack_close(state->resources[id].animation);
    free(state->scratch);
    free(state);
    runtime->textures = NULL;
}
