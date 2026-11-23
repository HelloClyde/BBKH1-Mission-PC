#include "platform/settings_skin.h"
#include "platform/runtime.h"
#include "game/ui/settings_layout.h"

/** Keep native pixel pointers on the SDL side of the game-data boundary. */
static uint32_t *settings_pixels(SdlGameRuntime *runtime, unsigned canvas)
{
    if (canvas >= 64 || !runtime->canvas_pixels[canvas])
        runtime_fail(runtime, 0, "invalid settings canvas");
    return runtime->canvas_pixels[canvas];
}

void sdl_settings_margin_sample(SdlGameRuntime *runtime, unsigned canvas, int channels[3])
{
    int width = display_width(runtime), height = display_height(runtime);
    int left = 117 * width / 480, right = 447 * width / 480;
    int top = (207 - DISPLAY_SETTINGS_RISE) * height / 272;
    uint32_t *pixels = settings_pixels(runtime, canvas);
    for (int channel = 0; channel < 3; ++channel) channels[channel] = 0;
    for (int column = left; column < right; ++column)
        for (int channel = 0; channel < 3; ++channel)
            channels[channel] += (pixels[(top - 1) * width + column] >> (channel * 8)) & 255;
}

void sdl_settings_margin_blend(SdlGameRuntime *runtime, unsigned canvas, const int channels[3])
{
    int width = display_width(runtime), height = display_height(runtime);
    int left = 117 * width / 480, right = 447 * width / 480;
    int top = (207 - DISPLAY_SETTINGS_RISE) * height / 272, bottom = 207 * height / 272;
    uint32_t *pixels = settings_pixels(runtime, canvas);
    int delta[3] = {channels[0], channels[1], channels[2]};
    for (int column = left; column < right; ++column)
        for (int channel = 0; channel < 3; ++channel)
            delta[channel] -= (pixels[top * width + column] >> (channel * 8)) & 255;
    for (int row = top; row < bottom; ++row)
        for (int column = left; column < right; ++column) {
            uint32_t colour = pixels[row * width + column], corrected = 0;
            for (int channel = 0; channel < 3; ++channel) {
                int value = ((colour >> (channel * 8)) & 255) +
                    (int)((int64_t)delta[channel] * (bottom - row) / ((right - left) * (bottom - top)));
                if (value < 0) value = 0;
                if (value > 255) value = 255;
                corrected |= (uint32_t)value << (channel * 8);
            }
            pixels[row * width + column] = corrected;
        }
}
