#ifndef MISSION_WEATHER_H
#define MISSION_WEATHER_H
#include <stdint.h>
struct SdlGameRuntime;
struct SDL_Renderer;
struct SDL_Texture;
enum WeatherKind { WEATHER_AUTO=-1, WEATHER_CLEAR=0, WEATHER_RAIN=1, WEATHER_SNOW=2, WEATHER_HEAT=3,
    WEATHER_VOLCANIC=4, WEATHER_SAND=5, WEATHER_LEAVES=6, WEATHER_MIST=7 };
/** Map climates are explicit; unclassified/indoor maps remain clear. */
int weather_map_kind(unsigned map_id);
/** Update the visual scene only; no game RNG, physics, timers or save fields change. */
void weather_set_scene(struct SdlGameRuntime *runtime, unsigned map_id, int camera_x, int camera_y, unsigned canvas);
/** Apply weather before the HUD. Heat may exchange ownership of two target textures. */
struct SDL_Texture *weather_draw_gpu(struct SdlGameRuntime *runtime, struct SDL_Renderer *renderer,
    struct SDL_Texture *world, int width, int height, uint64_t now_ms);
/** Release the bounded graphics/row buffers before destroying the renderer. */
void weather_shutdown(struct SdlGameRuntime *runtime);
#endif
