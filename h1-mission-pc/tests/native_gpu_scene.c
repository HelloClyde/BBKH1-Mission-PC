/** 硬件合成与原 CPU 混合对照，覆盖透明边、颜色键、界面及截图/菜单回读。 */
#include "platform/runtime.h"
#include "platform/gpu_scene.h"
#include "platform/bitmap.h"
#include "platform/textures.h"
#include <SDL.h>
#include <stdlib.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;
#define CHECK(condition) do { if (!(condition)) { fprintf(stderr,"FAIL GPU %d: %s (%s)\n",__LINE__,#condition,SDL_GetError()); return 1; } } while (0)

/** 构造明确 alpha 的原图输入，绘制和读取均使用实际位图接口。 */
static uint8_t *source_image(unsigned resource, const uint32_t *colors, unsigned width)
{
    uint8_t *image = calloc(1, 12 + width * 4);
    if (!image) return NULL;
    *(uint16_t *)image = width; *(uint16_t *)(image + 2) = 1; image[4] = 32;
    memcpy(image + 12, colors, width * 4);
    sdl_texture_source_register(resource, (uint32_t)(uintptr_t)image);
    sdl_texture_bind_decoded(&g_sdl_runtime, (uint32_t)(uintptr_t)image, (uint32_t)(uintptr_t)image);
    return image;
}

/** 允许不同 GPU 的整数舍入误差两个色阶，不容忍布局、透明度或颜色改变。 */
static int color_close(uint32_t first, uint32_t second)
{
    for (unsigned shift = 0; shift < 24; shift += 8)
        if (abs((int)((first >> shift) & 255) - (int)((second >> shift) & 255)) > 2) return 0;
    return 1;
}

/** 使用真实硬件 renderer；没有硬件能力的环境明确标记跳过。 */
int main(void)
{
    SdlGameRuntime *runtime = &g_sdl_runtime;
    runtime->host = h1_pc_open("GPU composition verification", 1); CHECK(runtime->host);
    runtime->display.render_fps = 60;
    runtime->trace_log = tmpfile(); CHECK(runtime->trace_log);
    for (unsigned canvas = 0; canvas < 3; ++canvas) {
        runtime->canvas_pixels[canvas] = calloc(480 * 272, 4); CHECK(runtime->canvas_pixels[canvas]);
    }
    uint32_t *reference = malloc(480 * 272 * 4); CHECK(reference);
    for (unsigned index = 0; index < 480 * 272; ++index) reference[index] = 0x204060;
    const uint32_t colors[] = {0x80ff0000, 0, 0xffff00ff, 0xff00ff00};
    const uint32_t ui_colors[] = {0x800000ff, 0xffd0c040};
    uint8_t *world = source_image(888, colors, 4), *ui = source_image(887, ui_colors, 2); CHECK(world && ui);
    runtime->active_pixels = reference;
    sdl_draw_bitmap(runtime, 10, 10, 4, 1, 0, 0, (uint32_t)(uintptr_t)world, 1, 100);
    sdl_draw_bitmap(runtime, 10, 10, 2, 1, 0, 0, (uint32_t)(uintptr_t)ui, 1, 100);
    if (!sdl_gpu_scene_begin(runtime, 1, 2)) {
        puts("SKIP no accelerated target-texture renderer");
        sdl_gpu_scene_shutdown(runtime); h1_pc_close(runtime->host);
        return 77;
    }
    const uint32_t background[] = {0xff204060};
    SDL_FRect full = {0, 0, 480, 272};
    CHECK(sdl_gpu_scene_image(runtime, 7, 1, 0, 0, background, 1, 1, 0, NULL, &full, 0, 100));
    runtime->active_pixels = runtime->canvas_pixels[1]; runtime->world_projection = 1;
    sdl_draw_bitmap(runtime, 10, 10, 4, 1, 0, 0, (uint32_t)(uintptr_t)world, 1, 100);
    runtime->world_projection = 0;
    sdl_draw_bitmap(runtime, 10, 10, 2, 1, 0, 0, (uint32_t)(uintptr_t)ui, 1, 100);
    CHECK(sdl_gpu_scene_copy(runtime, 1, 2)); CHECK(sdl_gpu_scene_copy(runtime, 0, 1));
    CHECK(!sdl_gpu_scene_copy(runtime, 2, 1));
    sdl_gpu_scene_finish(runtime, 1); CHECK(sdl_gpu_scene_present(runtime));
    sdl_gpu_scene_materialize(runtime);
    for (unsigned index = 0; index < 480 * 272; ++index) CHECK(color_close(reference[index],runtime->canvas_pixels[0][index]));
    /* 不透明复制保留洋红 RGB；全局 50% 透明度忽略源 alpha，与原接口相同。 */
    for (unsigned index = 0; index < 480 * 272; ++index) reference[index] = 0x204060;
    runtime->active_pixels = reference;
    sdl_draw_bitmap(runtime, 10, 10, 4, 1, 0, 0, (uint32_t)(uintptr_t)world, 0, 100);
    sdl_draw_bitmap(runtime, 10, 11, 4, 1, 0, 0, (uint32_t)(uintptr_t)world, 0, 50);
    CHECK(sdl_gpu_scene_begin(runtime, 1, 2));
    CHECK(sdl_gpu_scene_image(runtime, 7, 1, 0, 0, background, 1, 1, 0, NULL, &full, 0, 100));
    runtime->world_projection = 1;
    sdl_draw_bitmap(runtime, 10, 10, 4, 1, 0, 0, (uint32_t)(uintptr_t)world, 0, 100);
    sdl_draw_bitmap(runtime, 10, 11, 4, 1, 0, 0, (uint32_t)(uintptr_t)world, 0, 50);
    runtime->world_projection = 0;
    sdl_gpu_scene_finish(runtime, 1); sdl_gpu_scene_materialize(runtime);
    for (unsigned index = 0; index < 480 * 272; ++index) CHECK(color_close(reference[index],runtime->canvas_pixels[0][index]));
    CHECK(sdl_gpu_scene_begin(runtime, 1, 2));
    CHECK(sdl_gpu_scene_image(runtime, 7, 1, 0, 0, background, 1, 1, 0, NULL, &full, 0, 100));
    sdl_gpu_scene_finish(runtime, 1); sdl_gpu_scene_materialize(runtime);
    CHECK(runtime->canvas_pixels[0][10 * 480 + 10] == 0x204060);
    puts("PASS real GPU/CPU alpha and RGB,original magenta key,CPU UI premultiplied alpha,canvas routing,complete readback and clean next frame");
    sdl_gpu_scene_shutdown(runtime); sdl_textures_shutdown(runtime);
    h1_pc_close(runtime->host);
    for (unsigned canvas = 0; canvas < 3; ++canvas) free(runtime->canvas_pixels[canvas]);
    free(world); free(ui); free(reference); fclose(runtime->trace_log);
    return 0;
}
