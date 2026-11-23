#ifndef MISSION_PORTABLE_CORE_INTERNAL_H
#define MISSION_PORTABLE_CORE_INTERNAL_H
#include "mission_core.h"
#include "wasm-rt-exceptions.h"
#include "wasm-rt-impl.h"
#include "platform/runtime.h"

typedef struct PortableCallGuard {
    wasm_rt_jmp_buf previous_target;
#if WASM_RT_STACK_DEPTH_COUNT
    uint32_t depth, previous_saved_depth;
#endif
} PortableCallGuard;

/** Preserve an outer native call guard when a host callback re-enters the data allocator. */
static inline PortableCallGuard portable_guard_save(void)
{
    PortableCallGuard guard = {.previous_target = g_wasm_rt_jmp_buf};
#if WASM_RT_STACK_DEPTH_COUNT
    guard.depth = wasm_rt_call_stack_depth;
    guard.previous_saved_depth = wasm_rt_saved_call_stack_depth;
#endif
    return guard;
}

/** Restore the still-live outer guard after a normal return or a caught bounds failure. */
static inline void portable_guard_restore(PortableCallGuard guard)
{
    g_wasm_rt_jmp_buf = guard.previous_target;
#if WASM_RT_STACK_DEPTH_COUNT
    wasm_rt_call_stack_depth = guard.depth;
    wasm_rt_saved_call_stack_depth = guard.previous_saved_depth;
#endif
}

#define PORTABLE_CALL_GUARD() \
    PortableCallGuard portable_guard = portable_guard_save(); \
    wasm_rt_trap_t portable_trap = wasm_rt_impl_try(); \
    if (portable_trap) { \
        portable_guard_restore(portable_guard); \
        runtime_fail(&g_sdl_runtime, portable_trap, wasm_rt_strerror(portable_trap)); \
    }
#define PORTABLE_CALL_LEAVE() portable_guard_restore(portable_guard)

/** Internal instance access is confined to generated scalar arithmetic adapters. */
w2c_mission__core *portable_core_instance(void);
#endif
