#include "internal.h"

/* UI thread sends state through SDL; only the game thread modifies H1Pc keys. */
static SDL_atomic_t active_window, active_event, consumed_mask;
static const H1PcKey touch_keys[]={H1_PC_KEY_UP,H1_PC_KEY_DOWN,H1_PC_KEY_LEFT,
    H1_PC_KEY_RIGHT,H1_PC_KEY_A,H1_PC_KEY_S,H1_PC_KEY_ENTER,H1_PC_KEY_ESCAPE,H1_PC_KEY_TAB};

/** Bind touch messages to this window so late events cannot control a closed window. */
int h1_touch_bind(H1Pc *pc)
{
    Uint32 type=SDL_RegisterEvents(1);
    if(type==(Uint32)-1)return SDL_SetError("Cannot register touch controls");
    pc->touch_event_type=type;
    SDL_AtomicSet(&consumed_mask,0);
    SDL_AtomicSet(&active_event,(int)type);
    SDL_AtomicSet(&active_window,(int)SDL_GetWindowID(pc->window));
    return 0;
}

/** Clear only the virtual source; physical keyboard and controller ownership is preserved. */
void h1_touch_clear(H1Pc *pc)
{
    pc->touch_mask=0;
    SDL_AtomicSet(&consumed_mask,0);
}

/** Stop UI messages before destroying SDL's window and event subsystem. */
void h1_touch_unbind(H1Pc *pc)
{
    if(pc->touch_event_type && pc->window &&
       SDL_AtomicCAS(&active_window,(int)SDL_GetWindowID(pc->window),0))
        SDL_AtomicSet(&consumed_mask,0);
}

/** Queue one complete multi-pointer state without allocations or cross-thread game access. */
int h1_pc_queue_touch(uint32_t mask)
{
    Uint32 window=(Uint32)SDL_AtomicGet(&active_window);
    if(!window)return 0;
    SDL_Event event;SDL_zero(event);event.type=(Uint32)SDL_AtomicGet(&active_event);
    event.user.windowID=window;event.user.code=(Sint32)(mask&H1_TOUCH_ALL);
    return SDL_PushEvent(&event)==1;
}

/** Expose the state actually consumed by the native loop, rather than the UI's requested state. */
uint32_t h1_pc_touch_mask(void)
{
    return (uint32_t)SDL_AtomicGet(&consumed_mask);
}

/** Focus loss ignores held touch messages until a fresh focused gesture arrives. */
void h1_touch_event(H1Pc *pc,const SDL_Event *event)
{
    if(event->type!=pc->touch_event_type || event->user.windowID!=SDL_GetWindowID(pc->window))return;
    pc->touch_mask=pc->input_focused?((uint32_t)event->user.code&H1_TOUCH_ALL):0;
    SDL_AtomicSet(&consumed_mask,(int)pc->touch_mask);
}

/** Merge virtual keys with the other sources before emitting normal H1 events. */
void h1_touch_merge(H1Pc *pc)
{
    for(unsigned bit=0;bit<sizeof(touch_keys)/sizeof(touch_keys[0]);++bit) {
        H1PcKey key = bit == 4 ? h1_action_key(pc, 0) :
                      bit == 5 ? h1_action_key(pc, 1) : touch_keys[bit];
        pc->keys[key]|=(pc->touch_mask&(1u<<bit))!=0;
    }
}

#ifdef __ANDROID__
#include <jni.h>
/** JNI entry points keep Android framework objects out of the portable runtime. */
JNIEXPORT jboolean JNICALL Java_org_bbkh1_mission_MissionActivity_nativeSetTouchKeys(
    JNIEnv *env,jclass activity,jint mask)
{
    (void)env;(void)activity;
    return h1_pc_queue_touch((uint32_t)mask)?JNI_TRUE:JNI_FALSE;
}
JNIEXPORT jint JNICALL Java_org_bbkh1_mission_MissionActivity_nativeGetTouchMask(
    JNIEnv *env,jclass activity)
{
    (void)env;(void)activity;return (jint)h1_pc_touch_mask();
}
#endif
