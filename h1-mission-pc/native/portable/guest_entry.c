#include "platform/runtime.h"
#include "compat/data_layout.h"
#include <stdlib.h>
#include <string.h>

_Static_assert(sizeof(void *) == 4, "The build-time lowering stage retains the recovered data ABI");
_Alignas(16) uint8_t mission_data_backing[0xe0000];
SdlGameRuntime g_sdl_runtime;
MissionBridgeState mission_bridge_state;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;

__attribute__((import_module("env"), import_name("mission_host_dispatch")))
extern uint64_t mission_host_dispatch(unsigned operation, const uint64_t *arguments,
                                      MissionBridgeState *state);

/** Apply only the SDL host's value fields; no native pointer crosses the data boundary. */
void mission_guest_apply_state(void)
{
    MissionBridgeState *state = &mission_bridge_state;
    g_sdl_runtime.display.map_view_percent = state->map_view_percent;
    g_sdl_runtime.display.render_fps = state->render_fps;
    g_sdl_runtime.rendered_map_view_percent = state->rendered_view;
    g_sdl_runtime.world_projection = state->world_projection;
    g_sdl_runtime.render_only = state->render_only;
    g_sdl_runtime.world_polling = state->world_polling;
    g_sdl_runtime.presenting_world = state->presenting_world;
    g_sdl_runtime.gpu_building = state->gpu_building;
    g_sdl_runtime.timer_period_ms = state->timer_period_ms;
    g_sdl_runtime.animation_time_ms = state->animation_time_ms;
}

uint64_t mission_bridge_call(unsigned operation, const uint64_t arguments[16])
{
    /* These fields belong to the game's render phase. SDL-owned values are only pulled. */
    mission_bridge_state.rendered_view = g_sdl_runtime.rendered_map_view_percent;
    mission_bridge_state.world_projection = g_sdl_runtime.world_projection;
    mission_bridge_state.render_only = g_sdl_runtime.render_only;
    mission_bridge_state.world_polling = g_sdl_runtime.world_polling;
    mission_bridge_state.presenting_world = g_sdl_runtime.presenting_world;
    mission_bridge_state.animation_time_ms = g_sdl_runtime.animation_time_ms;
    uint64_t result = mission_host_dispatch(operation, arguments, &mission_bridge_state);
    mission_guest_apply_state();
    return result;
}

/** Keep recovered addresses as linear offsets; no fixed host-address mapping is needed. */
void mission_guest_initialize(void)
{
    memset(mission_game_data, 0, 0xe0000);
    uint8_t *initial = mission_game_data + 0x6a2d0;
    memcpy(initial, game_initial_data, game_initial_data_size);
    loader_gui_api = &native_gui;
    loader_file_api = &native_files;
    loader_system_api = &native_sys;
    loader_resource_api = &native_resources;
}

/** Export offsets so the native host can keep all guest addresses bounded and relocatable. */
uint32_t mission_guest_data_address(void) { return (uint32_t)(uintptr_t)mission_game_data; }
uint32_t mission_guest_storage_address(void) { return (uint32_t)(uintptr_t)mission_data_backing; }
uint32_t mission_guest_state_address(void) { return (uint32_t)(uintptr_t)&mission_bridge_state; }
uint32_t mission_guest_allocate(uint32_t bytes) { return (uint32_t)(uintptr_t)malloc(bytes); }
void mission_guest_release(uint32_t address) { free((void *)(uintptr_t)address); }
