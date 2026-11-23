#include "platform/paths.h"
#include "platform/runtime.h"
#include "platform/process.h"
#include <SDL.h>
#include <errno.h>
#include <string.h>
#ifdef __APPLE__
#include <sys/stat.h>
#include <unistd.h>
#endif

#ifdef __APPLE__
/** Publish a default only when the user has no existing config or save settings. */
static int copy_default(const char *source, const char *destination)
{
    FILE *existing = fopen(destination, "rb");
    if (existing) { fclose(existing); return 1; }
    FILE *input = fopen(source, "rb");
    if (!input) return 0;
    FILE *output = fopen(destination, "wb");
    if (!output) { fclose(input); return 0; }
    unsigned char buffer[16384];
    size_t bytes;
    int okay = 1;
    while ((bytes = fread(buffer, 1, sizeof(buffer), input)))
        if (fwrite(buffer, 1, bytes, output) != bytes) { okay = 0; break; }
    okay &= !ferror(input);
    fclose(input);
    if (fclose(output)) okay = 0;
    if (!okay) remove(destination);
    return okay;
}
#endif

int paths_initialize(SdlGameRuntime *runtime, const char *data_root,
                      const char *config_path, int explicit_config)
{
    if (strlen(config_path) >= sizeof(runtime->display_config_path)) return 0;
    strcpy(runtime->display_config_path, config_path);
    if (data_root) return platform_process_data_root(data_root);
#ifdef __APPLE__
    char *base = SDL_GetBasePath();
    /* Terminal developer builds keep their working directory; Finder apps use Resources. */
    if (base && strstr(base, "/Contents/Resources/")) {
        if (explicit_config && config_path[0] != '/') {
            char current[sizeof(runtime->display_config_path)];
            if (!getcwd(current, sizeof(current)) ||
                snprintf(runtime->display_config_path, sizeof(runtime->display_config_path),
                         "%s/%s", current, config_path) >= (int)sizeof(runtime->display_config_path)) {
                SDL_free(base); return 0;
            }
        }
        if (!platform_process_data_root(base)) { SDL_free(base); return 0; }
        char *preferences = SDL_GetPrefPath("BBKH1", "Mission");
        if (!preferences) { SDL_free(base); return 0; }
        int length = snprintf(runtime->save_directory, sizeof(runtime->save_directory), "%sdata", preferences);
        if (length < 0 || length >= (int)sizeof(runtime->save_directory) ||
            (mkdir(runtime->save_directory, 0700) && errno != EEXIST)) {
            SDL_free(preferences); SDL_free(base); return 0;
        }
        char user_config[sizeof(runtime->display_config_path)], original_settings[sizeof(runtime->save_directory) + 32];
        if (snprintf(user_config, sizeof(user_config), "%smission-pc.ini", preferences) >= (int)sizeof(user_config) ||
            snprintf(original_settings, sizeof(original_settings), "%s/LyxzConfigInf.txt", runtime->save_directory) >= (int)sizeof(original_settings)) {
            SDL_free(preferences); SDL_free(base); return 0;
        }
        int okay = copy_default("data/LyxzConfigInf.txt", original_settings);
        if (!explicit_config) {
            okay &= copy_default("mission-pc.ini", user_config);
            strcpy(runtime->display_config_path, user_config);
        }
        SDL_free(preferences); SDL_free(base);
        return okay;
    }
    SDL_free(base);
#else
    (void)explicit_config;
#endif
    return 1;
}

int paths_game_file(const SdlGameRuntime *runtime, const char *basename,
                    char *destination, size_t capacity)
{
    size_t length = strlen(basename);
    int user_file = !SDL_strcasecmp(basename, "LyxzConfigInf.txt") ||
        (length >= 6 && !SDL_strcasecmp(basename + length - 6, ".lysav"));
    const char *directory = user_file && runtime->save_directory[0] ? runtime->save_directory : "data";
    int written = snprintf(destination, capacity, "%s/%s", directory, basename);
    return written >= 0 && (size_t)written < capacity;
}
