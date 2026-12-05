#ifndef MISSION_WEATHER_AMBIENT_H
#define MISSION_WEATHER_AMBIENT_H
#include <SDL.h>
#include <stdint.h>
struct SdlGameRuntime;
/** Frozen visual inputs shared by the hardware and software atmospheric layers. */
typedef struct WeatherFrame {
    unsigned map_id;
    int kind,width,height,camera_x,camera_y,view_left,view_top,view_width,view_height;
    double seconds;
    float strength;
} WeatherFrame;
/** Add mist, leaves, windblown sand or volcanic ash/embers to the world layer. */
void weather_ambient_gpu(struct SdlGameRuntime *runtime,SDL_Renderer *renderer,const WeatherFrame *frame);
/** Bounded CPU alternative used when hardware world composition is unavailable. */
void weather_ambient_cpu(struct SdlGameRuntime *runtime,uint32_t *pixels,const WeatherFrame *frame);
#endif
