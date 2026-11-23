#ifndef MISSION_BRIDGE_STATE_H
#define MISSION_BRIDGE_STATE_H
#include <stdint.h>

/** Pointer-free state shared across the 32-bit data ABI and a native 64-bit SDL host. */
typedef struct MissionBridgeState {
    int32_t map_view_percent, render_fps, rendered_view, world_projection;
    int32_t render_only, world_polling, presenting_world, gpu_building;
    uint32_t timer_period_ms, reserved;
    uint64_t animation_time_ms;
} MissionBridgeState;
_Static_assert(sizeof(MissionBridgeState) == 48, "Portable host-state wire ABI");
#endif
