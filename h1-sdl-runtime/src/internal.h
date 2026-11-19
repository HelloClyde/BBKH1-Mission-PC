#ifndef H1_PC_INTERNAL_H
#define H1_PC_INTERNAL_H

#include "h1_pc.h"
#include <SDL.h>

struct H1Pc {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_Texture *texture;
    SDL_Texture *rgb_texture;
    int rgb_width, rgb_height;
    SDL_AudioDeviceID audio;
    unsigned audio_channels;
    uint64_t start_ms;
    bool keys[H1_PC_KEY_COUNT];
    uint16_t pixels[H1_PC_HEIGHT * H1_PC_WIDTH];
};

#endif
