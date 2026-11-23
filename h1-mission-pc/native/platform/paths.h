#ifndef MISSION_PATHS_H
#define MISSION_PATHS_H
#include <stddef.h>
struct SdlGameRuntime;
/** Resolve packaged assets and writable user settings before opening any game files. */
int paths_initialize(struct SdlGameRuntime *runtime, const char *data_root,
                      const char *config_path, int explicit_config);
/** Keep saves and the original settings file in the user directory when assets are read-only. */
int paths_game_file(const struct SdlGameRuntime *runtime, const char *basename,
                    char *destination, size_t capacity);
#endif
