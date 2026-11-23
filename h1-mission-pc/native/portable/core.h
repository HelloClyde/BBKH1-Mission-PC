#ifndef MISSION_PORTABLE_CORE_H
#define MISSION_PORTABLE_CORE_H
#include <stdint.h>
#include "portable/bridge_state.h"

/** Instantiate the compiled native core and its bounded, stable data-address space. */
int portable_core_initialize(void);
/** Release the core only after host audio, textures and canvases have stopped using it. */
void portable_core_shutdown(void);
/** Translate a game-data offset to a host view after checking its entire byte range. */
uint8_t *portable_core_pointer(uint32_t address, uint64_t bytes);
/** Allocate a buffer in the game's four-byte address space. */
uint32_t portable_core_allocate(uint32_t bytes);
/** Free an allocated game buffer by offset, never by a truncated native pointer. */
void portable_core_release(uint32_t address);
/** Synchronize the render phase owned by the game before a typed host call. */
void portable_host_push_state(const MissionBridgeState *state);
/** Return the host's current display settings and timer values to the game. */
void portable_host_pull_state(MissionBridgeState *state);
/** Dispatch the explicitly enumerated SDL services generated from host_calls.json. */
uint64_t portable_host_dispatch(uint32_t operation, const uint64_t arguments[16], MissionBridgeState *state);
#endif
