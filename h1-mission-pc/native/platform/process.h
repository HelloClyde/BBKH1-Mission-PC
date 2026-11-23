#ifndef MISSION_PROCESS_H
#define MISSION_PROCESS_H
#include <stddef.h>

/** Install platform crash policy without changing the game's state. */
void platform_process_initialize(void);
/** Select the writable distribution root before opening config, assets or saves. */
int platform_process_data_root(const char *path);
/** Reserve the exact recovered data range; refuse an occupied address. */
void *platform_reserve_data(void *address, size_t size);
/** Release only the successfully reserved recovered data range. */
void platform_release_data(void *address, size_t size);
#endif
