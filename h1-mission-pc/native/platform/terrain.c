#include "platform/asset_file.h"
#include "platform/terrain.h"
#include "platform/runtime.h"
#include "platform/terrain_world.h"
#include "platform/gpu_scene.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>

#define CHUNK_WIDTH 128
#define CHUNK_HEIGHT 64
#define CACHE_BYTES (64u * 1024u * 1024u)
#define COARSE_SCALE 2
#define COARSE_PAD 32
#define TERRAIN_BORDER 4
#define CW ((CHUNK_WIDTH + COARSE_PAD * 2) * COARSE_SCALE + 1)
#define CH ((CHUNK_HEIGHT + COARSE_PAD * 2) * COARSE_SCALE + 1)

typedef struct TerrainColor {
    float r, g, b;
} TerrainColor;
typedef struct TerrainChunk {
    int x, y;
    int world;
    uint32_t *pixels;
    struct TerrainChunk *next;
} TerrainChunk;
typedef struct TerrainState {
    int checked, available, atlas_only;
    unsigned atlas_resource_count, atlas_resources[256];
    int density;
    unsigned material_width, material_height, logical_width, logical_height;
    int16_t *detail;
    uint32_t resource_id, map_hash, rejected_resource_id;
    unsigned texture_width, texture_height, frame_columns, frame_rows;
    uint32_t *atlas;
    float *grass;
    unsigned columns, rows;
    const uint32_t *cells;
    uint32_t *owned_cells;
    struct TerrainAsync *async;
    TerrainWorld world;
    int last_camera_x, last_camera_y;
    TerrainChunk *chunks;
    size_t cache_bytes;
    TerrainColor *original, *corrected;
    double generated_ms;
    unsigned generated_chunks;
} TerrainState;
typedef struct TerrainBuildJob {
    TerrainState *source;
    int x, y;
    TerrainChunk *result;
    double milliseconds;
    SDL_atomic_t done;
} TerrainBuildJob;
typedef struct TerrainAsync {
    TerrainBuildJob jobs[4];
    SDL_Thread *threads[4];
} TerrainAsync;
static void terrain_collect(TerrainState *s, int wait);

/** 使用与像素采样一致的向下取整，处理负世界坐标。 */
static int terrain_floor(float value)
{
    int i = (int)value;
    return i - (value < i);
}
/** 将权重限定到有效区间。 */
static float terrain_clamp(float value)
{
    return value < 0 ? 0 : value > 1 ? 1 : value;
}
/** 在浮点 RGB 中插值，保留原 RGB 色调。 */
static TerrainColor terrain_mix(TerrainColor a, TerrainColor b, float weight)
{
    return (TerrainColor){a.r + (b.r - a.r) * weight, a.g + (b.g - a.g) * weight,
                          a.b + (b.b - a.b) * weight};
}
/** 将 BGRA 纹理转换为浮点 RGB。 */
static TerrainColor terrain_color(uint32_t p)
{
    return (TerrainColor){(float)(p >> 16 & 255), (float)(p >> 8 & 255), (float)(p & 255)};
}
/** 使用有色草地的色度估计细节权重，避免给水面和灰色石材铺草。 */
static float terrain_green(TerrainColor c)
{
    return terrain_clamp((c.g - c.b - 20) / 24) * terrain_clamp((c.g - c.r + 8) / 16);
}

/** 对草地颜色及其权重做固定半径的滑动盒滤波，边界邻块不会各自选择不同配色。 */
static void terrain_box(const float *source, float *destination, int vertical)
{
    const int radius = 12;
    int lines = vertical ? CW : CH, length = vertical ? CH : CW;
    for (int line = 0; line < lines; ++line) {
        float sums[4] = {0};
        for (int i = -radius; i <= radius; ++i) {
            int p = i < 0 ? 0 : i;
            int index = vertical ? p * CW + line : line * CW + p;
            for (int c = 0; c < 4; ++c)
                sums[c] += source[index * 4 + c];
        }
        for (int i = 0; i < length; ++i) {
            int index = vertical ? i * CW + line : line * CW + i;
            for (int c = 0; c < 4; ++c)
                destination[index * 4 + c] = sums[c] / (radius * 2 + 1);
            int remove = i - radius < 0 ? 0 : i - radius,
                add = i + radius + 1 >= length ? length - 1 : i + radius + 1;
            int a = vertical ? remove * CW + line : line * CW + remove,
                b = vertical ? add * CW + line : line * CW + add;
            for (int c = 0; c < 4; ++c)
                sums[c] += source[b * 4 + c] - source[a * 4 + c];
        }
    }
}

/** 清空旧地图分块，帧号或地图内容改变后不复用旧画面。 */
static void terrain_clear_chunks(TerrainState *s)
{
    terrain_collect(s, 1);
    while (s->chunks) {
        TerrainChunk *c = s->chunks;
        s->chunks = c->next;
        free(c->pixels);
        free(c);
    }
    s->cache_bytes = 0;
}

/** 读取固定格式的原生图集；不是 64×32 地表或超过内存界限时安全回退。 */
static int terrain_load_atlas(SdlGameRuntime *r, TerrainState *s, unsigned id)
{
    if (s->atlas_only) {
        unsigned index = 0;
        while (index < s->atlas_resource_count && s->atlas_resources[index] != id) ++index;
        if (index == s->atlas_resource_count) return 0;
    }
    if (s->resource_id == id && s->atlas)
        return 1;
    if (s->rejected_resource_id == id)
        return 0;
    char path[512];
    snprintf(path, sizeof(path), "%s/%05u.h1tx", r->display.texture_directory, id);
    AssetFile *f = asset_file_open(path, "rb");
    uint32_t h[8];
    if (!f)
        return 0;
    int valid = asset_file_read(h, 4, 8, f) == 8 && !memcmp(h, "H1TX", 4) && h[1] == 1 && h[2] == 64 &&
                h[3] == 32 && h[4] >= 64 && h[4] <= 1024 && h[5] >= 32 && h[5] <= 512 && h[6] > 0 &&
                h[7] > 0 && (uint64_t)h[6] * h[7] <= 32768;
    uint64_t count = valid ? (uint64_t)h[4] * h[5] * h[6] * h[7] : 0;
    if (!valid || count > 64u * 1024u * 1024u) {
        asset_file_close(f);
        return 0;
    }
    uint32_t *pixels = malloc((size_t)count * 4);
    if (!pixels || asset_file_read(pixels, 4, (size_t)count, f) != count || asset_file_getc(f) != EOF) {
        free(pixels);
        asset_file_close(f);
        return 0;
    }
    asset_file_close(f);
    float *grass = calloc((size_t)h[6] * h[7], sizeof(float));
    if (!grass) {
        free(pixels);
        return 0;
    }
    size_t area = (size_t)h[4] * h[5];
    for (unsigned frame = 0; frame < h[6] * h[7]; ++frame) {
        float sum = 0;
        unsigned n = 0, intersection = 0, overlap = 0, colored = 0;
        for (size_t i = 0; i < area; i += 7) {
            uint32_t p = pixels[frame * area + i];
            float x = ((float)(i % h[4]) + .5f) / h[4], y = ((float)(i / h[4]) + .5f) / h[5];
            float u = x + y - .5f, v = -x + y + .5f, guard = .5f / h[4] + .5f / h[5];
            int shape = u >= -guard && u <= 1 + guard && v >= -guard && v <= 1 + guard;
            int visible = (p >> 24) > 16;
            intersection += shape && visible;
            overlap += shape || visible;
            colored += visible && (p & 0xffffff) != 0;
            if ((p >> 24) > 200) {
                sum += terrain_green(terrain_color(p));
                ++n;
            }
        }
        /* 非菱形或局部透明的其他玩法图集保持原样，不能用地表规则裁掉其内容。 */
        /* Explicit accepted atlas sets include real alpha cutouts in transition tiles. */
        if (!s->atlas_only && colored && overlap && (float)intersection / overlap < .90f) {
            if (r->trace_log)
                fprintf(r->trace_log, "TERRAIN_FALLBACK resource=%u frame=%u reason=non-diamond\n",
                        id, frame);
            s->rejected_resource_id = id;
            free(pixels);
            free(grass);
            return 0;
        }
        grass[frame] = n ? terrain_clamp((sum / n - .10f) / .30f) : 0;
    }
    terrain_clear_chunks(s);
    free(s->atlas);
    free(s->grass);
    s->atlas = pixels;
    s->grass = grass;
    s->resource_id = id;
    s->texture_width = h[4];
    s->texture_height = h[5];
    s->frame_columns = h[6];
    s->frame_rows = h[7];
    if (s->atlas_only && r->trace_log)
        fprintf(r->trace_log,"TERRAIN_ATLAS_TEXTURE resource=%u logical=64x32 physical=%ux%u grid=%ux%u\n",id,h[4],h[5],h[6],h[7]);
    return 1;
}

/** 从原地图所属菱形中取样，碰撞标志和剧情数据均不改变。 */
static TerrainColor terrain_sample(TerrainState *s, float wx, float wy, float *grass, int *visible)
{
    float u = wx / 64 + wy / 32 - .5f, v = -wx / 64 + wy / 32 + .5f;
    int a = terrain_floor(u), b = terrain_floor(v), column = a - b, row = 2 * (a + b);
    if (grass)
        *grass = 0;
    if (visible)
        *visible = 0;
    if (column < 0 || row < 0 || column >= (int)s->columns || row >= (int)s->rows)
        return (TerrainColor){0, 0, 0};
    unsigned frame = s->cells[row * s->columns + column] & 0x7fff;
    if (frame >= s->frame_columns * s->frame_rows)
        return (TerrainColor){0, 0, 0};
    float x = (u - a - (v - b) + 1) * .5f * s->texture_width,
          y = (u - a + v - b) * .5f * s->texture_height;
    unsigned ix = (unsigned)fmaxf(0, fminf(s->texture_width - 1, x));
    unsigned iy = (unsigned)fmaxf(0, fminf(s->texture_height - 1, y));
    uint32_t p = s->atlas[((size_t)frame * s->texture_height + iy) * s->texture_width + ix];
    /* A continuous owner diamond can round to the transparent texel immediately outside
     * its raster edge. Extend RGB from that same tile only; interior cutouts stay empty. */
    if (!(p >> 24) && s->atlas_only) {
        float edge = fminf(fminf(u-a, 1-(u-a)), fminf(v-b, 1-(v-b)));
        if (edge <= 3.0f / s->texture_width + 3.0f / s->texture_height) {
            int best = 19;
            for (int dy=-3; dy<=3; ++dy) for (int dx=-3; dx<=3; ++dx) {
                int tx=(int)ix+dx, ty=(int)iy+dy, distance=dx*dx+dy*dy;
                if (tx<0 || ty<0 || tx>=(int)s->texture_width || ty>=(int)s->texture_height || distance>=best) continue;
                uint32_t candidate=s->atlas[((size_t)frame*s->texture_height+ty)*s->texture_width+tx];
                if ((candidate>>24)>=128) { p=candidate; best=distance; }
            }
        }
    }
    if (!(p >> 24))
        return (TerrainColor){0, 0, 0};
    if (grass)
        *grass = s->grass[frame];
    if (visible)
        *visible = 1;
    return terrain_color(p);
}

/** 对固定世界网格的粗颜色场做双线性采样，分块边界共享同一个采样相位。 */
static TerrainColor terrain_field(const TerrainColor *field, float x, float y)
{
    x = fmaxf(0, fminf(CW - 1.001f, x));
    y = fmaxf(0, fminf(CH - 1.001f, y));
    int ix = (int)x, iy = (int)y;
    float fx = x - ix, fy = y - iy;
    return terrain_mix(terrain_mix(field[iy * CW + ix], field[iy * CW + ix + 1], fx),
                       terrain_mix(field[(iy + 1) * CW + ix], field[(iy + 1) * CW + ix + 1], fx),
                       fy);
}

/** 在真实相邻地块间插值粗颜色；只在边界附近生效，石路使用窄带。 */
static TerrainColor terrain_filter(TerrainState *s, float wx, float wy, float origin_x,
                                   float origin_y, float band, float *grass)
{
    float u = wx / 64 + wy / 32 - .5f, v = -wx / 64 + wy / 32 + .5f;
    float ru = (float)terrain_floor(u + .5f), rv = (float)terrain_floor(v + .5f);
    float u0 = u, u1 = u, v0 = v, v1 = v, fu = 0, fv = 0;
    if (fabsf(u - ru) < band) {
        u0 = ru - band;
        u1 = ru + band;
        fu = (u - u0) / (2 * band);
    }
    if (fabsf(v - rv) < band) {
        v0 = rv - band;
        v1 = rv + band;
        fv = (v - v0) / (2 * band);
    }
    TerrainColor c[4];
    float us[4] = {u0, u1, u0, u1}, vs[4] = {v0, v0, v1, v1};
    if (grass)
        *grass = 1;
    for (int i = 0; i < 4; ++i) {
        float ax = 32 * (us[i] - vs[i] + 1), ay = 16 * (us[i] + vs[i]);
        c[i] = terrain_field(s->original, (ax - origin_x) * COARSE_SCALE,
                             (ay - origin_y) * COARSE_SCALE);
        if (grass) {
            float value;
            terrain_sample(s, ax, ay, &value, NULL);
            *grass = fminf(*grass, value);
        }
    }
    return terrain_mix(terrain_mix(c[0], c[1], fu), terrain_mix(c[2], c[3], fu), fv);
}

/** 镜像重复模型细节，不在周期边界引入亮度跳变。 */
static unsigned terrain_mirror(int index, unsigned size)
{
    int n = index % (int)(size * 2);
    if (n < 0)
        n += size * 2;
    return n < (int)size ? (unsigned)n : size * 2 - 1 - n;
}
/** 按世界坐标采样 SeedVR 高频亮度，移动镜头不会重新随机生成草纹。 */
static float terrain_detail(TerrainState *s, float wx, float wy)
{
    float x = wx * s->material_width / s->logical_width - .5f,
          y = wy * s->material_height / s->logical_height - .5f;
    int ix = terrain_floor(x), iy = terrain_floor(y);
    float fx = x - ix, fy = y - iy;
    unsigned a = terrain_mirror(ix, s->material_width),
             b = terrain_mirror(ix + 1, s->material_width);
    unsigned c = terrain_mirror(iy, s->material_height),
             d = terrain_mirror(iy + 1, s->material_height);
    return ((s->detail[c * s->material_width + a] * (1 - fx) +
             s->detail[c * s->material_width + b] * fx) *
                (1 - fy) +
            (s->detail[d * s->material_width + a] * (1 - fx) +
             s->detail[d * s->material_width + b] * fx) *
                fy) /
           256;
}

/** 从不可变原图集重建一块连续地表，绝不反复处理上一次已经滤过的缓存。 */
static TerrainChunk *terrain_build_chunk(TerrainState *s, int cx, int cy)
{
    int pw = CHUNK_WIDTH * s->density + TERRAIN_BORDER * 2;
    int ph = CHUNK_HEIGHT * s->density + TERRAIN_BORDER * 2;
    uint64_t start = SDL_GetPerformanceCounter();
    TerrainChunk *chunk = calloc(1, sizeof(*chunk));
    if (!chunk)
        return NULL;
    if (s->atlas_only) {
        chunk->pixels = malloc((size_t)pw * ph * 4);
        if (!chunk->pixels) { free(chunk); return NULL; }
        for (int y=0; y<ph; ++y) for (int x=0; x<pw; ++x) {
            float wx=cx*CHUNK_WIDTH+(x-TERRAIN_BORDER+.5f)/s->density;
            float wy=cy*CHUNK_HEIGHT+(y-TERRAIN_BORDER+.5f)/s->density;
            int visible;
            TerrainColor color=terrain_sample(s,wx,wy,NULL,&visible);
            chunk->pixels[y*pw+x]=visible ? (unsigned)color.r<<16 | (unsigned)color.g<<8 | (unsigned)color.b : 0;
        }
        goto completed_chunk;
    }
    int world_complete = 0;
    uint32_t *world = terrain_world_chunk(&s->world, cx, cy, s->density, TERRAIN_BORDER, &world_complete);
    if (world && world_complete) {
        chunk->world = 1;
        chunk->pixels = world;
        for (int i = 0; i < pw*ph; ++i) chunk->pixels[i] &= 0xffffff;
        goto completed_chunk;
    }
    chunk->pixels = malloc(pw * ph * 4);
    if (!chunk->pixels) {
        free(world);
        free(chunk);
        return NULL;
    }
    float *mix_a = calloc(CW * CH * 4, sizeof(float)), *mix_b = malloc(CW * CH * 4 * sizeof(float));
    TerrainColor *preblend = malloc(CW * CH * sizeof(TerrainColor));
    if (!mix_a || !mix_b || !preblend) {
        free(world);
        free(mix_a);
        free(mix_b);
        free(preblend);
        free(chunk->pixels);
        free(chunk);
        return NULL;
    }
    float ox = (float)(cx * CHUNK_WIDTH - COARSE_PAD), oy = (float)(cy * CHUNK_HEIGHT - COARSE_PAD);
    for (int y = 0; y < CH; ++y)
        for (int x = 0; x < CW; ++x) {
            TerrainColor c = {0, 0, 0};
            float wx = ox + (float)x / COARSE_SCALE, wy = oy + (float)y / COARSE_SCALE, weight = 0;
            for (int j = 0; j < 2; ++j)
                for (int i = 0; i < 2; ++i) {
                    float material;
                    TerrainColor p = terrain_sample(s, wx + (i ? .15f : -.15f),
                                                    wy + (j ? .15f : -.15f), &material, NULL);
                    c.r += p.r * .25f;
                    c.g += p.g * .25f;
                    c.b += p.b * .25f;
                    weight += material * .25f;
                }
            s->original[y * CW + x] = c;
            int index = (y * CW + x) * 4;
            mix_a[index] = c.r * weight;
            mix_a[index + 1] = c.g * weight;
            mix_a[index + 2] = c.b * weight;
            mix_a[index + 3] = weight;
        }
    for (int pass = 0; pass < 3; ++pass) {
        terrain_box(mix_a, mix_b, 0);
        terrain_box(mix_b, mix_a, 1);
    }
    for (int i = 0; i < CW * CH; ++i) {
        TerrainColor own = s->original[i];
        float weight = mix_a[i * 4 + 3];
        TerrainColor smooth = weight > .001f
                                  ? (TerrainColor){mix_a[i * 4] / weight, mix_a[i * 4 + 1] / weight,
                                                   mix_a[i * 4 + 2] / weight}
                                  : own;
        float amount = terrain_clamp(terrain_green(own) * 2) * terrain_clamp(weight * 4);
        preblend[i] = terrain_mix(own, smooth, amount);
    }
    TerrainColor *original = s->original;
    s->original = preblend;
    for (int y = 0; y < CH; ++y)
        for (int x = 0; x < CW; ++x) {
            float wx = ox + (float)x / COARSE_SCALE, wy = oy + (float)y / COARSE_SCALE;
            s->corrected[y * CW + x] = terrain_filter(s, wx, wy, ox, oy, .05f, NULL);
        }
    s->original = original;
    free(mix_a);
    free(mix_b);
    free(preblend);
    for (int y = 0; y < ph; ++y)
        for (int x = 0; x < pw; ++x) {
            if (world && (world[y*pw+x] >> 24) == 255) {
                chunk->world = 1;
                chunk->pixels[y*pw+x] = world[y*pw+x] & 0xffffff;
                continue;
            }
            float wx = cx * CHUNK_WIDTH + (x - TERRAIN_BORDER + .5f) / s->density;
            float wy = cy * CHUNK_HEIGHT + (y - TERRAIN_BORDER + .5f) / s->density;
            int visible;
            TerrainColor raw = terrain_sample(s, wx, wy, NULL, &visible);
            if (!visible) {
                chunk->pixels[y * pw + x] = 0;
                continue;
            }
            float gx = (wx - ox) * COARSE_SCALE, gy = (wy - oy) * COARSE_SCALE;
            TerrainColor old = terrain_field(s->original, gx, gy),
                         low = terrain_field(s->corrected, gx, gy);
            float grass = terrain_clamp(terrain_green(low) * 3);
            float u = wx / 64 + wy / 32 - .5f, v = -wx / 64 + wy / 32 + .5f;
            float distance =
                fminf(fabsf(u - roundf(u)), fabsf(v - roundf(v))) * 64 * s->density / sqrtf(5);
            float high = terrain_clamp(distance / 6) * (1 - grass);
            float detail = terrain_detail(s, wx, wy) * grass * .65f;
            unsigned r = (unsigned)fmaxf(0, fminf(255, low.r + (raw.r - old.r) * high + detail));
            unsigned g = (unsigned)fmaxf(0, fminf(255, low.g + (raw.g - old.g) * high + detail));
            unsigned b = (unsigned)fmaxf(0, fminf(255, low.b + (raw.b - old.b) * high + detail));
            chunk->pixels[y * pw + x] = r << 16 | g << 8 | b;
        }
    free(world);
completed_chunk:
    chunk->x = cx;
    chunk->y = cy;
    s->generated_chunks++;
    s->generated_ms +=
        (double)(SDL_GetPerformanceCounter() - start) * 1000 / SDL_GetPerformanceFrequency();
    return chunk;
}

/** 构建任务只读当前地图；每个工作线程拥有独立的颜色缓冲，不修改共享缓存。 */
static int terrain_build_worker(void *argument)
{
    TerrainBuildJob *job = argument;
    const TerrainState *source = job->source;
    /* 只复制冻结的输入；不读取主线程正在更新的 LRU、计数器或后台任务状态。 */
    TerrainState local = {0};
    local.atlas_only = source->atlas_only;
    local.density = source->density;
    local.material_width = source->material_width;
    local.material_height = source->material_height;
    local.logical_width = source->logical_width;
    local.logical_height = source->logical_height;
    local.detail = source->detail;
    local.world = source->world;
    local.texture_width = source->texture_width;
    local.texture_height = source->texture_height;
    local.frame_columns = source->frame_columns;
    local.frame_rows = source->frame_rows;
    local.atlas = source->atlas;
    local.grass = source->grass;
    local.columns = source->columns;
    local.rows = source->rows;
    local.cells = source->cells;
    local.original = source->atlas_only ? NULL : malloc(CW * CH * sizeof(TerrainColor));
    local.corrected = source->atlas_only ? NULL : malloc(CW * CH * sizeof(TerrainColor));
    local.generated_chunks = 0;
    local.generated_ms = 0;
    if (local.atlas_only || (local.original && local.corrected))
        job->result = terrain_build_chunk(&local, job->x, job->y);
    job->milliseconds = local.generated_ms;
    free(local.original);
    free(local.corrected);
    SDL_AtomicSet(&job->done, 1);
    return 0;
}

/** 只有主线程发布完成的分块并回收 LRU，工作线程结束之前不推进游戏逻辑。 */
static void terrain_insert(TerrainState *s, TerrainChunk *chunk)
{
    int pw = CHUNK_WIDTH * s->density + TERRAIN_BORDER * 2;
    int ph = CHUNK_HEIGHT * s->density + TERRAIN_BORDER * 2;
    while (s->chunks && s->cache_bytes + pw * ph * 4 > CACHE_BYTES) {
        TerrainChunk **last = &s->chunks;
        while ((*last)->next)
            last = &(*last)->next;
        free((*last)->pixels);
        free(*last);
        *last = NULL;
        s->cache_bytes -= pw * ph * 4;
    }
    chunk->next = s->chunks;
    s->chunks = chunk;
    s->cache_bytes += pw * ph * 4;
}

/** 回收已完成的后台预取；地图切换和退出时等待，防止读取已释放的源数据。 */
static void terrain_collect(TerrainState *s, int wait)
{
    if (!s->async)
        return;
    for (unsigned i = 0; i < 4; ++i) {
        TerrainBuildJob *job = &s->async->jobs[i];
        SDL_Thread *thread = s->async->threads[i];
        if (thread && (wait || SDL_AtomicGet(&job->done))) {
            SDL_WaitThread(thread, NULL);
            s->async->threads[i] = NULL;
            if (job->result) {
                terrain_insert(s, job->result);
                s->generated_chunks++;
                s->generated_ms += job->milliseconds;
                job->result = NULL;
            }
        }
    }
}

/** 提前生成视口外一圈分块。工作线程仅使用自有地图快照，移动时无需等到新区域才计算。 */
static void terrain_prefetch_margin(TerrainState *s, int x0, int y0, int x1, int y1, int dx, int dy)
{
    if (!s->async)
        s->async = calloc(1, sizeof(TerrainAsync));
    if (!s->async)
        return;
    for (unsigned slot = 0; slot < 4; ++slot) {
        if (s->async->threads[slot])
            continue;
        int best_x = 0, best_y = 0, best_score = 0x7fffffff, found = 0;
        for (int y = y0 - 1; y <= y1 + 1; ++y)
            for (int x = x0 - 1; x <= x1 + 1; ++x) {
                if (x >= x0 && x <= x1 && y >= y0 && y <= y1)
                    continue;
                TerrainChunk *c = s->chunks;
                while (c && (c->x != x || c->y != y))
                    c = c->next;
                if (c)
                    continue;
                int busy = 0;
                for (unsigned i = 0; i < 4; ++i)
                    if (s->async->threads[i] && s->async->jobs[i].x == x &&
                        s->async->jobs[i].y == y)
                        busy = 1;
                if (busy)
                    continue;
                int score = abs(x * 2 - x0 - x1) + abs(y * 2 - y0 - y1);
                if (dx > 0 && x > x1)
                    score -= 20;
                if (dx < 0 && x < x0)
                    score -= 20;
                if (dy > 0 && y > y1)
                    score -= 20;
                if (dy < 0 && y < y0)
                    score -= 20;
                if (!found || score < best_score) {
                    found = 1;
                    best_x = x;
                    best_y = y;
                    best_score = score;
                }
            }
        if (!found)
            break;
        TerrainBuildJob *job = &s->async->jobs[slot];
        *job = (TerrainBuildJob){s, best_x, best_y, NULL, 0, {0}};
        s->async->threads[slot] = SDL_CreateThread(terrain_build_worker, "terrain-prefetch", job);
    }
}

/** 将本次可见的缺失分块分四路建立；未更改的缓存命中不会重复计算。 */
static void terrain_prepare_visible(TerrainState *s, int x0, int y0, int x1, int y1)
{
    TerrainBuildJob jobs[64];
    unsigned count = 0;
    for (int y = y0; y <= y1; ++y)
        for (int x = x0; x <= x1; ++x) {
            TerrainChunk *found = s->chunks;
            while (found && (found->x != x || found->y != y))
                found = found->next;
            /* 已经预取的可见块只等待原任务，不能重复发布同一坐标的缓存。 */
            if (!found && s->async) {
                for (unsigned i = 0; i < 4; ++i) {
                    TerrainBuildJob *job = &s->async->jobs[i];
                    if (s->async->threads[i] && job->x == x && job->y == y) {
                        SDL_WaitThread(s->async->threads[i], NULL);
                        s->async->threads[i] = NULL;
                        if (job->result) {
                            terrain_insert(s, job->result);
                            s->generated_chunks++;
                            s->generated_ms += job->milliseconds;
                            found = job->result;
                            job->result = NULL;
                        }
                        break;
                    }
                }
            }
            if (!found && count < 64)
                jobs[count++] = (TerrainBuildJob){s, x, y, NULL, 0, {0}};
        }
    for (unsigned first = 0; first < count; first += 4) {
        SDL_Thread *threads[4] = {0};
        unsigned n = count - first < 4 ? count - first : 4;
        for (unsigned i = 0; i < n; ++i) {
            threads[i] = SDL_CreateThread(terrain_build_worker, "terrain-build", &jobs[first + i]);
            if (!threads[i])
                terrain_build_worker(&jobs[first + i]);
        }
        for (unsigned i = 0; i < n; ++i) {
            if (threads[i])
                SDL_WaitThread(threads[i], NULL);
            TerrainBuildJob *job = &jobs[first + i];
            if (job->result) {
                terrain_insert(s, job->result);
                s->generated_chunks++;
                s->generated_ms += job->milliseconds;
            }
        }
    }
}

/** 获取有界 LRU 分块，缓存之外的世界区域不占内存。 */
static TerrainChunk *terrain_chunk(TerrainState *s, int x, int y)
{
    for (TerrainChunk **link = &s->chunks; *link; link = &(*link)->next) {
        TerrainChunk *c = *link;
        if (c->x == x && c->y == y) {
            *link = c->next;
            c->next = s->chunks;
            s->chunks = c;
            return c;
        }
    }
    TerrainChunk *c = terrain_build_chunk(s, x, y);
    if (!c)
        return NULL;
    terrain_insert(s, c);
    return c;
}

/** 首次使用时只加载随包安装的真实模型细节；旧包缺文件时保持原绘制。 */
static TerrainState *terrain_state(SdlGameRuntime *r)
{
    if (!r->terrain)
        r->terrain = calloc(1, sizeof(TerrainState));
    TerrainState *s = r->terrain;
    if (!s || s->checked)
        return s;
    s->checked = 1;
    char path[512];
    snprintf(path, sizeof(path), "%s/../terrain/atlas-ground.h1at", r->display.texture_directory);
    AssetFile *selection = asset_file_open(path, "rb");
    if (selection) {
        uint32_t header[3];
        int valid = asset_file_read(header,4,3,selection)==3 && !memcmp(header,"H1AT",4) && header[1]==1 && header[2]>0 && header[2]<=256;
        if (valid) {
            s->atlas_resource_count=header[2];
            valid=asset_file_read(s->atlas_resources,4,header[2],selection)==header[2] && asset_file_getc(selection)==EOF;
            for (unsigned i=0; valid && i<header[2]; ++i)
                valid=s->atlas_resources[i]>0 && s->atlas_resources[i]<=65535;
        }
        asset_file_close(selection);
        if (valid) {
            s->atlas_only=s->available=1;
            if (r->trace_log) fprintf(r->trace_log,"TERRAIN_ATLAS ready resources=%u cache=%u\n",s->atlas_resource_count,CACHE_BYTES);
            return s;
        }
    }
    snprintf(path, sizeof(path), "%s/../terrain/grass-detail.h1td", r->display.texture_directory);
    AssetFile *f = asset_file_open(path, "rb");
    uint32_t h[7];
    if (!f)
        return s;
    int valid = asset_file_read(h, 4, 7, f) == 7 && !memcmp(h, "H1TD", 4) && h[1] == 1 && h[2] > 0 &&
                h[2] <= 4096 && h[3] > 0 && h[3] <= 4096 && h[4] > 0 && h[5] > 0 && h[6] == 256 &&
                (uint64_t)h[2] * h[3] <= 8388608;
    size_t count = valid ? (size_t)h[2] * h[3] : 0;
    if (valid)
        s->detail = malloc(count * 2);
    if (!s->detail || asset_file_read(s->detail, 2, count, f) != count || asset_file_getc(f) != EOF) {
        free(s->detail);
        s->detail = NULL;
        asset_file_close(f);
        return s;
    }
    asset_file_close(f);
    s->material_width = h[2];
    s->material_height = h[3];
    s->logical_width = h[4];
    s->logical_height = h[5];
    s->original = malloc(CW * CH * sizeof(TerrainColor));
    s->corrected = malloc(CW * CH * sizeof(TerrainColor));
    s->available = s->original && s->corrected;
    if (r->trace_log)
        fprintf(r->trace_log, "TERRAIN_DETAIL %s %ux%u cache=%u\n",
                s->available ? "ready" : "fallback", h[2], h[3], CACHE_BYTES);
    return s;
}

/** 合成当前地图的世界坐标地表，地图格变化自动使缓存失效。 */
int sdl_terrain_draw(SdlGameRuntime *r, uint32_t resource_id, int camera_x, int camera_y,
                     unsigned columns, unsigned rows, const uint32_t *cells, unsigned canvas)
{
    int w = display_width(r), h = display_height(r);
    if (w < 480 || h < 272 || w > 16384 || h > 16384)
        return 0;
    TerrainState *s = terrain_state(r);
    if (!s || !s->available || !cells || !columns || !rows || (uint64_t)columns * rows > 1048576 ||
        canvas >= 64 || !r->canvas_pixels[canvas] || !terrain_load_atlas(r, s, resource_id))
        return 0;
    int view_width = display_logical_width(r), view_height = display_logical_height(r);
    int view_left = display_left(r), view_top = display_top(r);
    int density = (6 * 480 + view_width - 1) / view_width;
    if (s->density != density) {
        terrain_clear_chunks(s); /* Wait for old-density workers before changing their inputs. */
        s->density = density;
    }
    int pw = CHUNK_WIDTH * s->density + TERRAIN_BORDER * 2;
    int ph = CHUNK_HEIGHT * s->density + TERRAIN_BORDER * 2;
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < (size_t)columns * rows; ++i)
        hash = (hash ^ (cells[i] & 0x7fff)) * 16777619u;
    if (s->map_hash != hash || s->columns != columns || s->rows != rows) {
        terrain_clear_chunks(s);
        uint32_t *copy = realloc(s->owned_cells, (size_t)columns * rows * 4);
        if (!copy)
            return 0;
        s->owned_cells = copy;
        memcpy(copy, cells, (size_t)columns * rows * 4);
        s->map_hash = hash;
        s->columns = columns;
        s->rows = rows;
        s->cells = s->owned_cells;
    }
    if (!s->atlas_only)
        terrain_world_select(&s->world, r->display.texture_directory, resource_id, hash, columns, rows, r->trace_log);
    terrain_collect(s, 0);
    uint32_t *dest = r->canvas_pixels[canvas];
    unsigned before = s->generated_chunks;
    unsigned world_visible = 0;
    double ms = s->generated_ms;
    uint64_t wall_start = SDL_GetPerformanceCounter();
    int first_x = terrain_floor((float)(camera_x + view_left) / CHUNK_WIDTH),
        last_x = terrain_floor((float)(camera_x + view_left + view_width) / CHUNK_WIDTH);
    int first_y = terrain_floor((float)(camera_y + view_top) / CHUNK_HEIGHT),
        last_y = terrain_floor((float)(camera_y + view_top + view_height) / CHUNK_HEIGHT);
    if (!s->chunks)
        terrain_prepare_visible(s, first_x - 1, first_y - 1, last_x + 1, last_y + 1);
    else
        terrain_prepare_visible(s, first_x, first_y, last_x, last_y);
    unsigned short sample_x[16384];
    for (int cy = first_y; cy <= last_y; ++cy)
        for (int cx = first_x; cx <= last_x; ++cx) {
            TerrainChunk *chunk = terrain_chunk(s, cx, cy);
            if (!chunk)
                return 0;
            world_visible += chunk->world != 0;
            int left = display_x(r, cx * CHUNK_WIDTH - camera_x),
                right = display_x(r, (cx + 1) * CHUNK_WIDTH - camera_x);
            int top = display_y(r, cy * CHUNK_HEIGHT - camera_y),
                bottom = display_y(r, (cy + 1) * CHUNK_HEIGHT - camera_y);
            if (left < 0)
                left = 0;
            if (top < 0)
                top = 0;
            if (right > w)
                right = w;
            if (bottom > h)
                bottom = h;
            if (r->gpu_building) {
                int source_left = (int)((camera_x + view_left + (float)left * view_width / w - cx * CHUNK_WIDTH) * s->density + TERRAIN_BORDER);
                int source_top = (int)((camera_y + view_top + (float)top * view_height / h - cy * CHUNK_HEIGHT) * s->density + TERRAIN_BORDER);
                int source_right = (int)((camera_x + view_left + (float)right * view_width / w - cx * CHUNK_WIDTH) * s->density + TERRAIN_BORDER);
                int source_bottom = (int)((camera_y + view_top + (float)bottom * view_height / h - cy * CHUNK_HEIGHT) * s->density + TERRAIN_BORDER);
                SDL_Rect source = {source_left, source_top, source_right - source_left, source_bottom - source_top};
                SDL_FRect destination = {(float)left, (float)top, (float)(right - left), (float)(bottom - top)};
                uint32_t frame = (uint16_t)cx | ((uint32_t)(uint16_t)cy << 16);
                sdl_gpu_scene_image(r, 1, resource_id, frame, s->map_hash ^ (s->density << 24),
                    chunk->pixels, pw, ph, 0, &source, &destination, 0, 100);
                continue;
            }
            float step_x = (float)view_width * s->density / w,
                  origin_x = (camera_x + view_left - cx * CHUNK_WIDTH) * s->density + TERRAIN_BORDER - .5f;
            for (int x = left; x < right; ++x) {
                float sx = origin_x + (x + .5f) * step_x;
                if (sx < 0)
                    sx = 0;
                if (sx > pw - 1.001f)
                    sx = pw - 1.001f;
                sample_x[x] = (unsigned short)(sx + .5f);
            }
            for (int y = top; y < bottom; ++y) {
                float sy = (camera_y + view_top + (y + .5f) * view_height / h - cy * CHUNK_HEIGHT) * s->density +
                           TERRAIN_BORDER - .5f;
                sy = fmaxf(0, fminf(ph - 1.001f, sy));
                int iy = (int)(sy + .5f);
                for (int x = left; x < right; ++x) {
                    dest[y * w + x] = chunk->pixels[iy * pw + sample_x[x]];
                }
            }
        }
    terrain_prefetch_margin(s, first_x, first_y, last_x, last_y, camera_x - s->last_camera_x,
                            camera_y - s->last_camera_y);
    s->last_camera_x = camera_x;
    s->last_camera_y = camera_y;
    sdl_profile_section(r, PROFILE_TERRAIN, r->profile.output ? wall_start : 0);
    if (r->trace_log)
        fprintf(
            r->trace_log,
            "TERRAIN_BUILD resource=%u chunks=%u sum_ms=%.2f wall_ms=%.2f bytes=%u camera=%d,%d world=%u\n",
            resource_id, s->generated_chunks - before, s->generated_ms - ms,
            (double)(SDL_GetPerformanceCounter() - wall_start) * 1000 /
                SDL_GetPerformanceFrequency(),
            (unsigned)s->cache_bytes, camera_x, camera_y, world_visible);
    return 1;
}

/** Environmental emitters sample the accepted ground, including its real alpha cutouts. */
int sdl_terrain_color_at(SdlGameRuntime *runtime,float world_x,float world_y,uint32_t *rgb)
{
    TerrainState *state=runtime->terrain;
    if(!state || !state->atlas || !state->cells || !rgb || !isfinite(world_x) || !isfinite(world_y))return 0;
    if(world_x<0 || world_y<0 || world_x>state->columns*32.0f+32 || world_y>state->rows*8.0f+32)return 0;
    int visible=0;TerrainColor color=terrain_sample(state,world_x,world_y,NULL,&visible);
    if(!visible)return 0;
    *rgb=(unsigned)color.r<<16 | (unsigned)color.g<<8 | (unsigned)color.b;return 1;
}

/** 与窗口生命周期一致地释放有界缓存及源数据。 */
void sdl_terrain_shutdown(SdlGameRuntime *r)
{
    TerrainState *s = r->terrain;
    if (!s)
        return;
    terrain_clear_chunks(s);
    free(s->atlas);
    free(s->grass);
    free(s->detail);
    free(s->original);
    free(s->corrected);
    free(s->owned_cells);
    free(s->async);
    free(s);
    r->terrain = NULL;
}
