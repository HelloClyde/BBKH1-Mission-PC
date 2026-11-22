#ifndef MISSION_ACTOR_ANIMATION_H
#define MISSION_ACTOR_ANIMATION_H
#include <stdint.h>
struct SdlGameRuntime;
/** Reset display-only pose history when changing maps or returning from a menu. */
void sdl_actor_animation_reset(struct SdlGameRuntime *runtime);
/** Observe actual logic pose changes; duration follows the source animation, not rendering FPS. */
void sdl_actor_animation_observe(struct SdlGameRuntime *runtime, uint32_t key,
    unsigned resource, unsigned frame, unsigned group, uint64_t time_ms);
/** Select a displayed transition without changing any original actor or combat field. */
void sdl_actor_animation_begin(struct SdlGameRuntime *runtime, uint32_t key,
    unsigned resource, unsigned frame);
/** Scope a texture override to one actor draw or visible-silhouette hit test. */
void sdl_actor_animation_end(struct SdlGameRuntime *runtime);
/** Release display-only clock storage. */
void sdl_actor_animation_shutdown(struct SdlGameRuntime *runtime);
#endif
