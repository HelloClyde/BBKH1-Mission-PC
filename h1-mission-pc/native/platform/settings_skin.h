#ifndef MISSION_SETTINGS_SKIN_H
#define MISSION_SETTINGS_SKIN_H
struct SdlGameRuntime;
/** Record the upper boundary before the original settings image supplies its replacement strip. */
void sdl_settings_margin_sample(struct SdlGameRuntime *runtime, unsigned canvas, int channels[3]);
/** Match the replacement strip to the recorded edge while preserving its two-dimensional grain. */
void sdl_settings_margin_blend(struct SdlGameRuntime *runtime, unsigned canvas, const int channels[3]);
#endif
