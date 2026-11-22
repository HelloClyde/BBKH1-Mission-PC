#ifndef MISSION_ANIMATION_PACK_H
#define MISSION_ANIMATION_PACK_H
#include <stdint.h>
struct SdlGameRuntime;
typedef struct AnimationPack AnimationPack;
/** Optional animation pack: missing files return NULL; malformed files fail explicitly. */
AnimationPack *animation_pack_open(struct SdlGameRuntime *runtime, const char *path,
    unsigned logical_width, unsigned logical_height, unsigned columns, unsigned rows);
/** Physical animation resolution can differ from the original keyframe texture. */
void animation_pack_dimensions(const AnimationPack *pack, unsigned *width, unsigned *height);
/** Resolve only a real observed source-to-destination pose transition. */
int animation_pack_frame(const AnimationPack *pack, unsigned before, unsigned after,
    unsigned fraction, unsigned *frame);
/** Decode one bounded sparse straight-ARGB frame without loading the whole atlas. */
int animation_pack_decode(const AnimationPack *pack, unsigned frame, uint32_t *pixels);
/** Release the small directory; files are opened only during frame reads. */
void animation_pack_close(AnimationPack *pack);
#endif
