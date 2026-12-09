#include "internal.h"
#include <stdio.h>
#define CHECK(x) do{if(!(x)){fprintf(stderr,"FAIL touch line %d: %s (%s)\n",__LINE__,#x,SDL_GetError());return 1;}}while(0)
/* SDL's poll sentinel can end a cycle before newly pushed events; pump subsequent cycles. */
static void drain(H1Pc *pc)
{
    for(int cycle=0;cycle<5;++cycle) {
        H1PcEvent event;while(h1_pc_poll_event(pc,&event)){} SDL_Delay(1);
    }
}
static int keyboard(H1Pc *pc,SDL_Scancode key,int down)
{
    SDL_Event event;SDL_zero(event);event.type=down?SDL_KEYDOWN:SDL_KEYUP;
    event.key.windowID=h1_pc_window_id(pc);event.key.keysym.scancode=key;
    return SDL_PushEvent(&event)==1;
}
static void focus(H1Pc *pc,int active)
{
    SDL_Event event;SDL_zero(event);event.type=SDL_WINDOWEVENT;event.window.windowID=h1_pc_window_id(pc);
    event.window.event=active?SDL_WINDOWEVENT_FOCUS_GAINED:SDL_WINDOWEVENT_FOCUS_LOST;SDL_PushEvent(&event);
}
int main(void)
{
    /* Keep this keyboard/touch probe independent of a user's live physical pad. */
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT,"0xffff/0xffff");
    CHECK(!h1_pc_queue_touch(H1_TOUCH_UP));
    H1Pc *pc=h1_pc_open("touch input",1);CHECK(pc);drain(pc);
    CHECK(h1_pc_queue_touch(H1_TOUCH_UP|H1_TOUCH_RIGHT|H1_TOUCH_ATTACK));drain(pc);
    CHECK(h1_pc_key_down(pc,H1_PC_KEY_UP) && h1_pc_key_down(pc,H1_PC_KEY_RIGHT));
    CHECK(h1_pc_key_down(pc,H1_PC_KEY_A) && h1_pc_native_key_down(pc,30));
    CHECK(h1_pc_touch_mask()==(H1_TOUCH_UP|H1_TOUCH_RIGHT|H1_TOUCH_ATTACK));
    CHECK(keyboard(pc,SDL_SCANCODE_A,1));drain(pc);
    CHECK(h1_pc_queue_touch(H1_TOUCH_SKILL|H1_TOUCH_CONFIRM|H1_TOUCH_BACK|H1_TOUCH_MAP));drain(pc);
    if(h1_pc_key_down(pc,H1_PC_KEY_UP) || !h1_pc_key_down(pc,H1_PC_KEY_A))
        fprintf(stderr,"touch mask=%u focus=%d keyboard A=%d merged A=%d up=%d\n",
            pc->touch_mask,pc->input_focused,pc->keyboard_keys[H1_PC_KEY_A],
            pc->keys[H1_PC_KEY_A],pc->keys[H1_PC_KEY_UP]);
    CHECK(!h1_pc_key_down(pc,H1_PC_KEY_UP) && h1_pc_key_down(pc,H1_PC_KEY_A));
    CHECK(h1_pc_key_down(pc,H1_PC_KEY_S) && h1_pc_key_down(pc,H1_PC_KEY_ENTER));
    CHECK(h1_pc_key_down(pc,H1_PC_KEY_ESCAPE) && h1_pc_native_key_down(pc,240));
    CHECK(h1_pc_queue_touch(0));drain(pc);CHECK(h1_pc_key_down(pc,H1_PC_KEY_A));
    CHECK(keyboard(pc,SDL_SCANCODE_A,0));drain(pc);CHECK(!h1_pc_key_down(pc,H1_PC_KEY_A));
    CHECK(h1_pc_queue_touch(H1_TOUCH_LEFT|H1_TOUCH_DOWN));drain(pc);focus(pc,0);drain(pc);
    CHECK(!h1_pc_key_down(pc,H1_PC_KEY_LEFT) && !h1_pc_touch_mask());
    CHECK(h1_pc_queue_touch(H1_TOUCH_ATTACK));drain(pc);CHECK(!h1_pc_key_down(pc,H1_PC_KEY_A));
    focus(pc,1);drain(pc);CHECK(!h1_pc_key_down(pc,H1_PC_KEY_A));
    CHECK(h1_pc_queue_touch(0x80000000u));drain(pc);CHECK(!h1_pc_touch_mask());
    SDL_Event stale={0};stale.type=pc->touch_event_type;stale.user.windowID=h1_pc_window_id(pc)+1;stale.user.code=H1_TOUCH_UP;
    SDL_PushEvent(&stale);drain(pc);CHECK(!h1_pc_key_down(pc,H1_PC_KEY_UP));
    const unsigned modern[]={36,37,16,18}, custom[]={34,35,46,47};
    h1_pc_set_action_keys(pc,modern);
    CHECK(h1_pc_queue_touch(H1_TOUCH_ATTACK|H1_TOUCH_SKILL));drain(pc);
    CHECK(h1_pc_key_down(pc,H1_PC_KEY_J) && h1_pc_key_down(pc,H1_PC_KEY_K));
    CHECK(!h1_pc_key_down(pc,H1_PC_KEY_A) && !h1_pc_key_down(pc,H1_PC_KEY_S));
    h1_pc_set_action_keys(pc,custom);drain(pc);
    CHECK(h1_pc_key_down(pc,H1_PC_KEY_G) && h1_pc_key_down(pc,H1_PC_KEY_H));
    CHECK(!h1_pc_key_down(pc,H1_PC_KEY_J) && !h1_pc_key_down(pc,H1_PC_KEY_K));
    CHECK(h1_pc_queue_touch(0));drain(pc);
    CHECK(!h1_pc_key_down(pc,H1_PC_KEY_G) && !h1_pc_key_down(pc,H1_PC_KEY_H));
    h1_pc_close(pc);CHECK(!h1_pc_queue_touch(H1_TOUCH_ATTACK) && !h1_pc_touch_mask());
    pc=h1_pc_open("touch reopen",1);CHECK(pc);drain(pc);CHECK(!h1_pc_touch_mask());h1_pc_close(pc);
    puts("PASS queued multi-key touch, key mapping, keyboard ownership, focus, invalid bits and reopen");return 0;
}
