#ifndef MISSION_GPU_SCENE_H
#define MISSION_GPU_SCENE_H
#include <SDL.h>
#include <stdint.h>
struct SdlGameRuntime;
/** 打开当前场景的 GPU 绘制；缺少硬件/目标纹理能力时保留软件路径。 */
int sdl_gpu_scene_begin(struct SdlGameRuntime *runtime, unsigned map_canvas, unsigned scene_canvas);
/** 按稳定素材身份缓存图格；pixels=NULL仅查询已有纹理，未命中返回0。 */
int sdl_gpu_scene_image(struct SdlGameRuntime *runtime, unsigned kind, uint32_t resource,
                        uint32_t frame, uint32_t revision, const uint32_t *pixels,
                        int width, int height, int color_key, const SDL_Rect *source,
                        const SDL_FRect *destination, int transparent, unsigned opacity);
/** GPU 世界画面之后合成 CPU 预乘 alpha 界面，保留完整场景供截图及弹窗读取。 */
void sdl_gpu_scene_finish(struct SdlGameRuntime *runtime, unsigned map_canvas);
/** 已有 GPU 场景直接呈现；没有场景返回零，调用方继续软件呈现。 */
int sdl_gpu_scene_present(struct SdlGameRuntime *runtime);
/** 进入原菜单或截图时才回读完整场景，避免逐帧 GPU/CPU 同步。 */
void sdl_gpu_scene_materialize(struct SdlGameRuntime *runtime);
/** 世界背景拷贝和最终主画布拷贝由同一 GPU 场景取代。 */
int sdl_gpu_scene_copy(struct SdlGameRuntime *runtime, unsigned destination, unsigned source);
/** 释放主线程持有的目标纹理和有界素材缓存。 */
void sdl_gpu_scene_shutdown(struct SdlGameRuntime *runtime);
#endif
