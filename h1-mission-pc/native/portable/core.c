#include "portable/core.h"
#include "portable/core_internal.h"
#include "portable/address.h"
#include <SDL.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/time.h>
#endif

#if !WASM_RT_USE_MMAP
#error "The native host retains data views across calls and requires nonmoving memory"
#endif

struct w2c_env { unsigned reserved; };
struct w2c_wasi__snapshot__preview1 { unsigned reserved; };
static struct w2c_env host_environment;
static struct w2c_wasi__snapshot__preview1 libc_environment;
static w2c_mission__core core;
static int core_live;
uint32_t portable_data_storage;

w2c_mission__core *portable_core_instance(void) { return &core; }

uint8_t *portable_core_pointer(uint32_t address, uint64_t bytes)
{
    if (!address) return NULL;
    uint64_t offset = mission_data_address(address, bytes);
    wasm_rt_memory_t *memory = w2c_mission__core_memory(&core);
    if (!core_live || offset > memory->size || bytes > memory->size - offset)
        runtime_fail(&g_sdl_runtime, address, "game-data address outside its backing memory");
    return memory->data + offset;
}

void portable_host_push_state(const MissionBridgeState *state)
{
    SdlGameRuntime *runtime = &g_sdl_runtime;
    runtime->rendered_map_view_percent = state->rendered_view;
    runtime->world_projection = state->world_projection;
    runtime->render_only = state->render_only;
    runtime->world_polling = state->world_polling;
    runtime->presenting_world = state->presenting_world;
    runtime->animation_time_ms = state->animation_time_ms;
}

void portable_host_pull_state(MissionBridgeState *state)
{
    SdlGameRuntime *runtime = &g_sdl_runtime;
    *state = (MissionBridgeState){
        .map_view_percent=runtime->display.map_view_percent, .render_fps=runtime->display.render_fps,
        .rendered_view=runtime->rendered_map_view_percent, .world_projection=runtime->world_projection,
        .render_only=runtime->render_only, .world_polling=runtime->world_polling,
        .presenting_world=runtime->presenting_world, .gpu_building=runtime->gpu_building,
        .timer_period_ms=runtime->timer_period_ms, .animation_time_ms=runtime->animation_time_ms};
}

int portable_core_initialize(void)
{
    if (core_live) return 1;
    wasm_rt_init();
    PortableCallGuard guard = portable_guard_save();
    wasm_rt_trap_t trap = wasm_rt_impl_try();
    if (trap) {
        portable_guard_restore(guard);
        fprintf(stderr, "Portable core initialization: %s\n", wasm_rt_strerror(trap));
        portable_core_shutdown();
        return 0;
    }
    core_live = 1;
    wasm2c_mission__core_instantiate(&core, &host_environment, &libc_environment);
    portable_data_storage = w2c_mission__core_mission_guest_storage_address(&core);
    if (!portable_data_storage || (uint64_t)portable_data_storage + 0xe0000 > core.w2c_memory.size)
        wasm_rt_trap(WASM_RT_TRAP_OOB);
    w2c_mission__core_0x5Finitialize(&core);
    w2c_mission__core_mission_guest_initialize(&core);
    uint32_t state_address = w2c_mission__core_mission_guest_state_address(&core);
    portable_host_pull_state((MissionBridgeState *)portable_core_pointer(state_address, sizeof(MissionBridgeState)));
    w2c_mission__core_mission_guest_apply_state(&core);
    portable_guard_restore(guard);
    return 1;
}

void portable_core_shutdown(void)
{
    if (core_live) wasm2c_mission__core_free(&core);
    memset(&core, 0, sizeof(core));
    core_live = 0;
    portable_data_storage = 0;
    g_wasm_rt_jmp_buf.initialized = false;
#if WASM_RT_STACK_DEPTH_COUNT
    wasm_rt_call_stack_depth = wasm_rt_saved_call_stack_depth = 0;
#endif
    wasm_rt_free();
}

uint32_t portable_core_allocate(uint32_t bytes)
{
    PORTABLE_CALL_GUARD();
    uint32_t result = w2c_mission__core_mission_guest_allocate(&core, bytes);
    PORTABLE_CALL_LEAVE();
    return result;
}

void portable_core_release(uint32_t address)
{
    if (!address) return;
    PORTABLE_CALL_GUARD();
    w2c_mission__core_mission_guest_release(&core, address);
    PORTABLE_CALL_LEAVE();
}

/** Execute the generated C entry as native code inside the application's cleanup boundary. */
uint32_t game_entry(void)
{
    PORTABLE_CALL_GUARD();
    uint32_t result = w2c_mission__core_game_entry(&core);
    PORTABLE_CALL_LEAVE();
    return result;
}

/** Adapt the sole service import after validating its complete fixed-width wire records. */
u64 w2c_env_mission_host_dispatch(struct w2c_env *environment, u32 operation, u32 arguments, u32 state)
{
    (void)environment;
    return portable_host_dispatch(operation,
        (const uint64_t *)portable_core_pointer(arguments, 16 * sizeof(uint64_t)),
        (MissionBridgeState *)portable_core_pointer(state, sizeof(MissionBridgeState)));
}

/** Supply libc clock queries without creating a second game clock or timer. */
u32 w2c_wasi__snapshot__preview1_clock_time_get(struct w2c_wasi__snapshot__preview1 *environment,
                                               u32 clock_id, u64 precision, u32 destination)
{
    (void)environment; (void)precision;
    uint64_t nanoseconds;
    if (clock_id == 0) {
#ifdef _WIN32
        FILETIME time;
        GetSystemTimeAsFileTime(&time);
        uint64_t ticks = (uint64_t)time.dwHighDateTime << 32 | time.dwLowDateTime;
        nanoseconds = (ticks - UINT64_C(116444736000000000)) * 100;
#else
        struct timeval time;
        if (gettimeofday(&time, NULL)) return 29;
        nanoseconds = (uint64_t)time.tv_sec * 1000000000u + (uint64_t)time.tv_usec * 1000;
#endif
    } else if (clock_id == 1) {
        uint64_t ticks = SDL_GetPerformanceCounter(), frequency = SDL_GetPerformanceFrequency();
        nanoseconds = ticks / frequency * 1000000000u + ticks % frequency * 1000000000u / frequency;
    } else return 28;
    memcpy(portable_core_pointer(destination, 8), &nanoseconds, 8);
    return 0;
}

/** The lowered libc owns only its virtual standard streams; game files use typed H1 services. */
u32 w2c_wasi__snapshot__preview1_fd_close(struct w2c_wasi__snapshot__preview1 *environment, u32 descriptor)
{
    (void)environment;
    return descriptor <= 2 ? 0 : 8;
}

/** Standard output and error are streams and cannot seek. */
u32 w2c_wasi__snapshot__preview1_fd_seek(struct w2c_wasi__snapshot__preview1 *environment,
                                       u32 descriptor, u64 offset, u32 origin, u32 result)
{
    (void)environment; (void)offset; (void)origin; (void)result;
    return descriptor <= 2 ? 70 : 8;
}

/** Route bounded libc diagnostics to the native process streams. */
u32 w2c_wasi__snapshot__preview1_fd_write(struct w2c_wasi__snapshot__preview1 *environment,
                                        u32 descriptor, u32 vectors, u32 count, u32 result)
{
    (void)environment;
    if (descriptor != 1 && descriptor != 2) return 8;
    if (count > 65536) return 28;
    const uint32_t *entries = (const uint32_t *)portable_core_pointer(vectors, (uint64_t)count * 8);
    uint64_t written = 0;
    for (uint32_t index = 0; index < count; ++index) {
        uint32_t address = entries[index * 2], length = entries[index * 2 + 1];
        if (written + length > UINT32_MAX) return 28;
        if (length && fwrite(portable_core_pointer(address, length), 1, length,
                              descriptor == 1 ? stdout : stderr) != length) return 29;
        written += length;
    }
    uint32_t bytes = (uint32_t)written;
    memcpy(portable_core_pointer(result, 4), &bytes, 4);
    return 0;
}
