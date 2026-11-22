#include "platform/actor_animation.h"
#include "platform/runtime.h"
#include <stdlib.h>
#include <string.h>

typedef struct ActorPoseClock {
    uint32_t key, resource, before, current, group;
    uint64_t changed_ms, observed_ms, transition_ms;
    unsigned duration_ms;
    int valid, blending;
} ActorPoseClock;
typedef struct ActorAnimationState { ActorPoseClock clocks[128]; } ActorAnimationState;

/** The fixed bound covers all five heroes, fifty enemies and twenty NPCs. */
static ActorPoseClock *pose_clock(SdlGameRuntime *runtime, uint32_t key, int create)
{
    if (!key) return NULL;
    if (!runtime->actor_animations && create)
        runtime->actor_animations = calloc(1, sizeof(ActorAnimationState));
    ActorAnimationState *state = runtime->actor_animations;
    if (!state) return NULL;
    ActorPoseClock *oldest = &state->clocks[0];
    for (unsigned index = 0; index < 128; ++index) {
        ActorPoseClock *clock = &state->clocks[index];
        if (clock->key == key) return clock;
        if (!clock->valid || clock->observed_ms < oldest->observed_ms) oldest = clock;
    }
    if (!create) return NULL;
    memset(oldest, 0, sizeof(*oldest)); oldest->key = key;
    return oldest;
}

/** Source action changes, direction changes, pauses and replaced resources snap immediately. */
void sdl_actor_animation_observe(SdlGameRuntime *runtime, uint32_t key,
    unsigned resource, unsigned frame, unsigned group, uint64_t time_ms)
{
    ActorPoseClock *clock = pose_clock(runtime, key, 1);
    if (!clock) return;
    unsigned period = runtime->timer_period_ms ? runtime->timer_period_ms : 30;
    if (!clock->valid || clock->resource != resource || clock->group != group ||
        time_ms < clock->observed_ms || time_ms - clock->observed_ms > 120) {
        *clock = (ActorPoseClock){.key=key, .resource=resource, .before=frame, .current=frame,
            .group=group, .changed_ms=time_ms, .observed_ms=time_ms, .duration_ms=period, .valid=1};
    } else if (clock->current != frame) {
        uint64_t duration = time_ms - clock->changed_ms;
        clock->duration_ms = duration < period ? period : duration > 1000 ? 1000 : (unsigned)duration;
        clock->before = clock->current; clock->current = frame;
        clock->transition_ms = clock->changed_ms = time_ms; clock->blending = 1;
    }
    clock->observed_ms = time_ms;
}

/** The renderer traverses the last actual pose interval; it never predicts the next attack. */
void sdl_actor_animation_begin(SdlGameRuntime *runtime, uint32_t key,
    unsigned resource, unsigned frame)
{
    sdl_actor_animation_end(runtime);
    ActorPoseClock *clock = pose_clock(runtime, key, 0);
    if (!clock || !clock->blending || clock->resource != resource || clock->current != frame ||
        runtime->animation_time_ms < clock->transition_ms) return;
    uint64_t elapsed = runtime->animation_time_ms - clock->transition_ms;
    if (elapsed >= clock->duration_ms) return;
    runtime->animation_resource = resource;
    runtime->animation_before = clock->before; runtime->animation_after = frame;
    runtime->animation_fraction = elapsed * 65536 / clock->duration_ms;
}

/** A scoped override cannot leak into shadows, HUD icons or another entity. */
void sdl_actor_animation_end(SdlGameRuntime *runtime)
{
    runtime->animation_resource = 0;
}

/** Dropping history does not touch the original animation bytes or gameplay timers. */
void sdl_actor_animation_reset(SdlGameRuntime *runtime)
{
    if (runtime->actor_animations) memset(runtime->actor_animations, 0, sizeof(ActorAnimationState));
    sdl_actor_animation_end(runtime);
}

void sdl_actor_animation_shutdown(SdlGameRuntime *runtime)
{
    free(runtime->actor_animations); runtime->actor_animations = NULL;
    sdl_actor_animation_end(runtime);
}
