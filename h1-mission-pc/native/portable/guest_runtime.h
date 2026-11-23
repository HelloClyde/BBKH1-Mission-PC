#ifndef MISSION_GUEST_RUNTIME_H
#define MISSION_GUEST_RUNTIME_H
#include <stdint.h>
#include <stdio.h>
#include "h1_pc.h"
#include "platform/display.h"
#include "portable/bridge_state.h"

/** Only value fields are mirrored; native FILE, canvas and SDL pointers stay in the host. */
typedef struct SdlGameRuntime {
    H1Pc *host;
    DisplaySettings display;
    struct { FILE *output; } profile;
    FILE *trace_log;
    int world_projection, rendered_map_view_percent, gpu_building, render_only;
    int world_polling, presenting_world;
    uint64_t animation_time_ms;
    uint32_t timer_period_ms;
} SdlGameRuntime;
extern SdlGameRuntime g_sdl_runtime;
extern MissionBridgeState mission_bridge_state;
/* These are offsets inside the compiler's linear data ABI, not host addresses. */
#define mission_game_data ((uint8_t *)(uintptr_t)0x83c00000u)

/** Explicit host calls exchange fixed-width values and bounded linear-memory offsets. */
uint64_t mission_bridge_call(unsigned operation, const uint64_t arguments[16]);
uint32_t sdl_api_call(unsigned table, unsigned offset, const uint32_t *arguments);
void sdl_present_frame(SdlGameRuntime *runtime);
void sdl_canvas_clear(SdlGameRuntime *runtime, unsigned canvas);
void native_trap(unsigned reason);
void sdl_trace_save_restore(SdlGameRuntime *runtime, unsigned x, unsigned y);
#endif
