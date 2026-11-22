#ifndef MISSION_FRAME_PROFILING_H
#define MISSION_FRAME_PROFILING_H
#include <stdint.h>
#include <stdio.h>

typedef enum ProfileSection {
    PROFILE_BITMAP, PROFILE_TEXTURE_READ, PROFILE_PRESENT, PROFILE_TERRAIN, PROFILE_SECTION_COUNT
} ProfileSection;

/** 可选帧耗时记录；不启用 H1_PROFILE_FRAMES 时不读取性能时钟。 */
typedef struct FrameProfile {
    FILE *output;
    uint64_t frequency, start, last_frame, frame_number;
    uint64_t last_present, present_number;
    uint64_t ticks[PROFILE_SECTION_COUNT], previous_ticks[PROFILE_SECTION_COUNT];
    uint64_t calls[PROFILE_SECTION_COUNT], previous_presents;
    uint64_t api_ticks[5][1024], api_calls[5][1024];
    uint64_t texture_hits, texture_misses, texture_evictions, texture_bytes;
} FrameProfile;

struct SdlGameRuntime;
void sdl_profile_init(struct SdlGameRuntime *runtime);
uint64_t sdl_profile_clock(struct SdlGameRuntime *runtime);
void sdl_profile_section(struct SdlGameRuntime *runtime, ProfileSection section, uint64_t start);
void sdl_profile_api(struct SdlGameRuntime *runtime, unsigned table, unsigned offset, uint64_t start);
void sdl_profile_frame(struct SdlGameRuntime *runtime);
void sdl_profile_display(struct SdlGameRuntime *runtime);
void sdl_profile_shutdown(struct SdlGameRuntime *runtime);
#endif
