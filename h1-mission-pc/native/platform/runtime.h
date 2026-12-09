#ifndef MISSION_SDL_RUNTIME_H
#define MISSION_SDL_RUNTIME_H
#include <stdint.h>
#include <stdio.h>
#include <setjmp.h>
#include "h1_pc.h"
#include "platform/display.h"
#include "platform/profiling.h"
#include "platform/game_file.h"

/** SDL 宿主拥有的资源；游戏逻辑通过命名接口访问，不保存模拟 CPU 状态。 */
typedef struct SdlGameRuntime {
    H1Pc *host;
    DisplaySettings display;
    FrameProfile profile;
    char display_config_path[512];
    char save_directory[512];
    int world_projection;
    int rendered_map_view_percent;
    struct TextureState *textures;
    struct FontState *fonts;
    struct TerrainState *terrain;
    struct MinimapState *minimap;
    struct GpuScene *gpu_scene;
    struct ActorAnimationState *actor_animations;
    struct WeatherState *weather;
    uint64_t animation_time_ms;
    unsigned animation_resource, animation_before, animation_after, animation_fraction;
    int gpu_building, gpu_overlay, render_only, world_polling, presenting_world;
    uint64_t next_render_counter;
    uint32_t *legacy_pixels;
    uint32_t legacy_game_pixels, skin_descriptor_address;
    GameFile *open_files[64];
    FILE *trace_log;
    uint32_t service_call_counts[5][1024];
    uint64_t execution_limit_ms;
    int quit_requested;
    int runtime_failed;
    uint32_t timer_period_ms, next_timer_ms;
    uint32_t *active_pixels;
    uint32_t *canvas_pixels[64];
    uint32_t canvas_foreground[64], canvas_background[64], canvas_fonts[64];
    uint32_t random_state;
    uint32_t foreground_color, background_color, font_height;
    uint32_t queued_events[64][3];
    uint32_t event_read, event_write;
    FILE *input_script;
    unsigned input_time_ms, input_pressed, input_scancode;
    uint32_t audio_device, volume_percent;
    int audio_initialized;
    struct AudioVoice *voices[8];
    uint64_t mixed_pcm_samples, nonzero_pcm_samples;
    const uint32_t *service_arguments;
    jmp_buf exit_point;
    unsigned input_script_paced, input_script_lag_ms;
    unsigned controls_loaded;
} SdlGameRuntime;
extern SdlGameRuntime g_sdl_runtime;

/** 接收命名 API 包装器的显式参数，分派到 SDL/文件服务。 */
uint32_t sdl_api_call(unsigned table, unsigned offset, const uint32_t *arguments);
uint32_t sdl_api_dispatch(SdlGameRuntime *runtime, unsigned table, unsigned offset,
                          const uint32_t *arguments);

/** 原游戏数据布局中的地址与小端字段访问。 */
uint8_t *native_pointer(SdlGameRuntime *runtime, uint32_t address, uint32_t byte_count);
uint8_t native_read_u8(SdlGameRuntime *runtime, uint32_t address);
uint16_t native_read_u16(SdlGameRuntime *runtime, uint32_t address);
uint32_t native_read_u32(SdlGameRuntime *runtime, uint32_t address);
void native_write_u8(SdlGameRuntime *runtime, uint32_t address, uint32_t value);
void native_write_u16(SdlGameRuntime *runtime, uint32_t address, uint32_t value);
void native_write_u32(SdlGameRuntime *runtime, uint32_t address, uint32_t value);
uint32_t native_allocate(SdlGameRuntime *runtime, uint32_t byte_count);
void native_release(SdlGameRuntime *runtime, uint32_t allocation);
uint32_t runtime_fail(SdlGameRuntime *runtime, uint32_t location, const char *reason);
/** Report an original arithmetic trap through the application's cleanup boundary. */
void native_trap(unsigned reason);
/** Record decoded save coordinates before map entry snaps the viewport to a tile. */
void sdl_trace_save_restore(SdlGameRuntime *runtime, unsigned x, unsigned y);

/** 事件输入、图形呈现、文字输入及音频设备生命周期。 */
void sdl_pump_events(SdlGameRuntime *runtime);
int sdl_graphics_dispatch(SdlGameRuntime *runtime, unsigned offset, uint32_t *result);
void sdl_present_frame(SdlGameRuntime *runtime);
/** Clear an actual-size host canvas without exposing its native pointer to game data. */
void sdl_canvas_clear(SdlGameRuntime *runtime, unsigned canvas);
uint32_t sdl_text_input_dialog(SdlGameRuntime *runtime, uint32_t title, uint32_t destination,
                               uint32_t capacity);
char *text_utf8_to_gbk(const char *input);
int sdl_audio_dispatch(SdlGameRuntime *runtime, unsigned offset, uint32_t *result);
void sdl_audio_shutdown(SdlGameRuntime *runtime);
#endif
