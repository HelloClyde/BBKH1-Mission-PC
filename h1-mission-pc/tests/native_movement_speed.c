/** Measure real player movement and waypoint completion against an independent ground-distance metric. */
#include "platform/runtime.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "game/core/control_bindings.h"
#include "game/world/movement.h"
#include "game/world/rendering.h"
#include "game/world/render_order.h"
#include "game/world/pathfinding.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#define SDL_MAIN_HANDLED
#include <SDL.h>

SdlGameRuntime g_sdl_runtime;
extern const uint8_t game_initial_data[];
extern const uint32_t game_initial_data_size;
enum { COLUMNS = 256, ROWS = 512, TICKS = 120 };
static uint32_t cells[COLUMNS * ROWS];
static uint8_t descriptor[24];
#define CHECK(v) do { if (!(v)) { fprintf(stderr, "FAIL movement %d: %s\n", __LINE__, #v); return 1; } } while (0)

/** Create legal open-map and render records; all positions subsequently come from production movement. */
static int reset_player(unsigned rate)
{
    render_order_shutdown();
    memset(&g_actors_id, 0, 5 * 0x7d8);
    for (unsigned i = 0; i < COLUMNS * ROWS; ++i) cells[i] = 1;
    FIELD2(g_map_dimensions_word, 2) = COLUMNS;
    g_map_rows = ROWS; g_map_tiles = (int)(uintptr_t)cells; g_map_resource_id = 742;
    g_actors_id = 1; g_actors_world_x = 4096; g_actors_world_y = 2048;
    g_actors_movement_rate = rate; g_actors_sprite_id = 3000;
    g_actors_record_field_aa = 2; g_actors_record_field_89 = 3;
    g_active_actor_slot = 0;
    g_world_map_loading_state_previous = 1;
    g_world_map_loading_state_3 = 3000;
    g_world_map_loading_state_2 = (uint32_t)(uintptr_t)descriptor;
    CHECK(render_order_initialize(8, 32));
    uint16_t column, row;
    map_world_to_tile(g_actors_world_x, g_actors_world_y, &column, &row);
    *(int16_t *)&g_actors_record_field_ac = render_order_add_object(2, column, row,
        (uint32_t)(uintptr_t)descriptor, (uint32_t)(uintptr_t)&g_actors_animation_frame);
    world_mark_entity_tile(column, row);
    return 0;
}

/** Equal tick budgets must cover equal ground distance, including original agility delays. */
static int check_speed(int measure_only)
{
    static const unsigned rates[] = {140, 100, 60};
    for (unsigned r = 0; r < (measure_only ? 1 : 3); ++r) {
        double cardinal_distance = 0;
        for (unsigned direction = 0; direction < 8; ++direction) {
            CHECK(!reset_player(rates[r]));
            int x = g_actors_world_x, y = g_actors_world_y;
            for (unsigned tick = 0; tick < TICKS; ++tick) player_move_step(0, direction);
            int dx = (int16_t)g_actors_world_x - x, dy = (int16_t)g_actors_world_y - y;
            double distance = sqrt((double)dx * dx + 4.0 * dy * dy);
            if (!direction) cardinal_distance = distance;
            printf("rate=%u direction=%u delta=%d,%d ground_distance=%.3f ratio=%.5f\n",
                rates[r], direction, dx, dy, distance, distance / cardinal_distance);
            if (!measure_only) CHECK(fabs(distance - cardinal_distance) <= 2.0);
        }
    }
    return 0;
}

/** Small positive/negative remainders must reach an exact waypoint without early advancement or oscillation. */
static int check_waypoints(void)
{
    static const int targets[][2] = {{96, 48}, {-96, -48}, {-7, -3}, {7, 3}, {-1, 0}, {0, -1}, {80, -7}};
    for (unsigned i = 0; i < sizeof(targets) / sizeof(targets[0]); ++i) {
        CHECK(!reset_player(140));
        int x = g_actors_world_x + targets[i][0], y = g_actors_world_y + targets[i][1];
        g_actors_record_field_7ab = 1; g_actors_record_field_7ad = 1;
        *(uint16_t *)&g_actors_record_field_7b0 = g_actors_world_x;
        *(uint16_t *)&g_actors_record_field_7b2 = g_actors_world_y;
        g_actors_record_field_7b4 = x; *(uint16_t *)&g_actors_record_field_7b6 = y;
        unsigned ticks = 0;
        while (!g_actors_record_field_7ac && ticks++ < 100) {
            player_move_step(0, 7);
            if (g_actors_record_field_7ac) CHECK(g_actors_world_x == x && g_actors_world_y == y);
        }
        CHECK(ticks < 100 && g_actors_record_field_7ac == 1);
        CHECK(g_actors_world_x == x && g_actors_world_y == y);
        player_move_step(0, 7);
        CHECK(!g_actors_record_field_7ab);
        CHECK(g_actors_world_x == x && g_actors_world_y == y);
    }
    return 0;
}

/** Turns must remain symmetric, and a route must advance through every corner at its actual endpoint. */
static int check_turns_and_route(void)
{
    for (unsigned direction = 0; direction < 4; ++direction) {
        CHECK(!reset_player(140));
        unsigned x = g_actors_world_x, y = g_actors_world_y;
        for (unsigned tick = 0; tick < TICKS; ++tick) player_move_step(0, direction);
        for (unsigned tick = 0; tick < TICKS; ++tick) player_move_step(0, direction + 4);
        CHECK(g_actors_world_x == x && g_actors_world_y == y);
    }
    CHECK(!reset_player(140));
    static const int offsets[4][2] = {{-7, -3}, {64, 32}, {96, -16}, {0, 0}};
    int x = g_actors_world_x, y = g_actors_world_y;
    uint16_t *route = (uint16_t *)&g_actors_record_field_7b0;
    route[0] = x; route[1] = y;
    for (unsigned i = 0; i < 4; ++i) { route[(i + 1) * 2] = x + offsets[i][0]; route[(i + 1) * 2 + 1] = y + offsets[i][1]; }
    g_actors_record_field_7ab = 1; g_actors_record_field_7ad = 4;
    unsigned ticks = 0;
    while (g_actors_record_field_7ac < 4 && ticks++ < 400) {
        unsigned before = g_actors_record_field_7ac;
        player_move_step(0, 7);
        if (g_actors_record_field_7ac != before) {
            CHECK(g_actors_record_field_7ac == before + 1);
            CHECK(g_actors_world_x == x + offsets[before][0] && g_actors_world_y == y + offsets[before][1]);
        }
    }
    CHECK(ticks < 400 && g_actors_world_x == x && g_actors_world_y == y);
    return 0;
}

/** Real collision probes must keep each heading inside a sealed starting tile. */
static int check_blocked(void)
{
    for (unsigned direction = 0; direction < 8; ++direction) {
        CHECK(!reset_player(140));
        uint16_t column, row;
        map_world_to_tile(g_actors_world_x, g_actors_world_y, &column, &row);
        for (unsigned i = 0; i < COLUMNS * ROWS; ++i) cells[i] = 0x80000001u;
        cells[row * COLUMNS + column] = 1;
        for (unsigned tick = 0; tick < 100; ++tick) {
            player_move_step(0, direction);
            uint16_t next_column, next_row;
            map_world_to_tile(g_actors_world_x, g_actors_world_y, &next_column, &next_row);
            CHECK(next_column == column && next_row == row);
        }
    }
    return 0;
}

/** Follow the actual city-gate pathfinder output with real normalized movement in both directions. */
static int check_city_gate(const char *map_path)
{
    CHECK(!reset_player(140));
    FILE *file = fopen(map_path, "rb"); CHECK(file);
    uint8_t header[36]; CHECK(fread(header, 1, sizeof(header), file) == sizeof(header));
    uint16_t columns, rows;
    memcpy(&columns, header + 6, 2); memcpy(&rows, header + 8, 2);
    CHECK(columns <= COLUMNS && rows <= ROWS);
    CHECK(fread(cells, 4, (size_t)columns * rows, file) == (size_t)columns * rows); fclose(file);
    FIELD2(g_map_dimensions_word, 2) = columns; g_map_rows = rows;
    g_actors_world_x = 1912; g_actors_world_y = 1344;
    uint16_t source_column, source_row;
    map_world_to_tile(g_actors_world_x, g_actors_world_y, &source_column, &source_row);
    world_mark_entity_tile(source_column, source_row);
    for (unsigned reverse = 0; reverse < 2; ++reverse) {
        uint16_t target_column, target_row;
        map_world_to_tile(reverse ? 1912 : 1964, reverse ? 1344 : 1512, &target_column, &target_row);
        unsigned chunks = 0;
        while (source_column != target_column || source_row != target_row) {
            CHECK(chunks++ < 64);
            uint16_t route[20]; uint8_t count = 0;
            CHECK(path_find(source_column, source_row, target_column, target_row,
                (uint32_t)(uintptr_t)route, (uint32_t)(uintptr_t)&count, 10));
            CHECK(count > 0 && count < 10);
            memcpy(&g_actors_record_field_7b0, route, (count + 1) * 4);
            g_actors_record_field_7ab = 1; g_actors_record_field_7ad = count; g_actors_record_field_7ac = 0;
            unsigned ticks = 0;
            while (g_actors_record_field_7ab && g_actors_record_field_7ac < count && ticks++ < 1000) {
                player_move_step(0, 7);
                map_world_to_tile(g_actors_world_x, g_actors_world_y, &source_column, &source_row);
                CHECK(source_column < columns && source_row < rows);
                CHECK(!(cells[source_row * columns + source_column] & 0x80008000u));
            }
            if (g_actors_record_field_7ac != count) fprintf(stderr, "gate incomplete at=%u,%u waypoint=%u/%u active=%u ticks=%u\n",g_actors_world_x,g_actors_world_y,g_actors_record_field_7ac,count,g_actors_record_field_7ab,ticks);
            CHECK(ticks < 1000 && g_actors_record_field_7ac == count);
        }
    }
    return 0;
}

/** Consume real SDL keyboard events before querying production held-key movement. */
static void pump_keyboard(void)
{
    H1PcEvent event;
    for(unsigned cycle=0;cycle<4;++cycle)
        while(h1_pc_poll_event(g_sdl_runtime.host,&event)) {}
}

/** Exercise level-one WASD/arrows, diagonal motion, opposites and custom-binding safety. */
static int check_keyboard_movement(void)
{
    SDL_setenv("SDL_VIDEODRIVER","dummy",1);SDL_setenv("SDL_AUDIODRIVER","dummy",1);
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT,"0xffff/0xffff");
    g_sdl_runtime.host=h1_pc_open("WASD movement",1);CHECK(g_sdl_runtime.host);pump_keyboard();
    uint16_t *bindings=(uint16_t *)&g_core_session_state_saved;
    const uint16_t legacy[]={21,23,25,30,31,35,36,32,33,44,45,16,17,18,19,20,46};
    memcpy(bindings,legacy,sizeof(legacy));CHECK(controls_upgrade_defaults(bindings));
    const struct {SDL_Scancode first,second;int x,y;} cases[]={
        {SDL_SCANCODE_W,0,0,-1},{SDL_SCANCODE_A,0,-1,0},
        {SDL_SCANCODE_S,0,0,1},{SDL_SCANCODE_D,0,1,0},
        {SDL_SCANCODE_UP,0,0,-1},{SDL_SCANCODE_LEFT,0,-1,0},
        {SDL_SCANCODE_DOWN,0,0,1},{SDL_SCANCODE_RIGHT,0,1,0},
        {SDL_SCANCODE_W,SDL_SCANCODE_D,1,-1},
        {SDL_SCANCODE_W,SDL_SCANCODE_UP,0,-1},
        {SDL_SCANCODE_W,SDL_SCANCODE_S,0,0},
        {SDL_SCANCODE_A,SDL_SCANCODE_D,0,0}
    };
    for(unsigned i=0;i<sizeof(cases)/sizeof(cases[0]);++i) {
        CHECK(!reset_player(100));g_actors_level=1;
        SDL_Event focus;SDL_zero(focus);focus.type=SDL_WINDOWEVENT;focus.window.windowID=h1_pc_window_id(g_sdl_runtime.host);
        focus.window.event=SDL_WINDOWEVENT_FOCUS_GAINED;CHECK(SDL_PushEvent(&focus)==1);
        for(unsigned down=1;;--down) {
            for(unsigned key=0;key<2;++key) {
                SDL_Scancode code=key?cases[i].second:cases[i].first;if(!code)continue;
                SDL_Event event;SDL_zero(event);event.type=down?SDL_KEYDOWN:SDL_KEYUP;
                event.key.windowID=h1_pc_window_id(g_sdl_runtime.host);event.key.keysym.scancode=code;
                CHECK(SDL_PushEvent(&event)==1);
            }
            pump_keyboard();
            if(!down)break;
            for(unsigned tick=0;tick<TICKS;++tick)player_update_movement();
        }
        int dx=(int16_t)g_actors_world_x-4096,dy=(int16_t)g_actors_world_y-2048;
        CHECK((dx>0)-(dx<0)==cases[i].x && (dy>0)-(dy<0)==cases[i].y);
        CHECK(g_actors_level==1 && !g_actors_record_field_82 && !g_actors_selected_skill);
    }
    /* A customized legacy layout must not also move when an action key is held. */
    memcpy(bindings,legacy,sizeof(legacy));bindings[0]=50;CHECK(!controls_upgrade_defaults(bindings));
    CHECK(!reset_player(100));SDL_Event event;SDL_zero(event);event.type=SDL_KEYDOWN;
    event.key.windowID=h1_pc_window_id(g_sdl_runtime.host);event.key.keysym.scancode=SDL_SCANCODE_D;
    CHECK(SDL_PushEvent(&event)==1);pump_keyboard();
    for(unsigned tick=0;tick<TICKS;++tick)player_update_movement();
    CHECK(g_actors_world_x==4096 && g_actors_world_y==2048);
    event.type=SDL_KEYUP;CHECK(SDL_PushEvent(&event)==1);pump_keyboard();
    h1_pc_close(g_sdl_runtime.host);g_sdl_runtime.host=NULL;
    puts("PASS actual level-one WASD/arrows, diagonals, shared direction, opposite cancellation, custom shortcut safety");
    return 0;
}

/** Map the same data ABI as the Windows game and call its linked movement implementation. */
int main(int argc, char **argv)
{
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    void *region = VirtualAlloc((void *)0x83c00000u, 0xe0000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    CHECK(region == (void *)0x83c00000u);
    memcpy((void *)0x83c6a2d0u, game_initial_data, game_initial_data_size);
    h1_gui = &native_gui; descriptor[17] = 1;
    int measure_only = argc == 2 && !strcmp(argv[1], "--measure");
    CHECK(!check_speed(measure_only));
    if (!measure_only) { CHECK(!check_waypoints()); CHECK(!check_turns_and_route()); CHECK(!check_blocked()); }
    if (!measure_only && argc == 2) CHECK(!check_city_gate(argv[1]));
    if (!measure_only) CHECK(!check_keyboard_movement());
    render_order_shutdown(); VirtualFree(region, 0, MEM_RELEASE);
    puts(measure_only ? "Baseline movement measured" : "PASS movement: 8 headings, 3 agility rates, exact/reverse waypoints, turns, multi-corner route, sealed walls, actual city-gate round trip");
    return 0;
}
