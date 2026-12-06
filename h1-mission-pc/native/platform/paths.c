#include "platform/paths.h"
#include "platform/runtime.h"
#include "platform/process.h"
#include "platform/display.h"
#include <SDL.h>
#include <ctype.h>
#include <errno.h>
#include <string.h>
#ifdef __APPLE__
#include <sys/stat.h>
#include <unistd.h>
#endif

#ifdef __APPLE__
/** Copy bytes without changing the source; failed partial copies are removed. */
static int copy_file(const char *source, const char *destination)
{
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

/** Publish a default only when the user has no existing config or save settings. */
static int copy_default(const char *source, const char *destination)
{
    FILE *existing = fopen(destination, "rb");
    if (existing) { fclose(existing); return 1; }
    return copy_file(source, destination);
}

/** Parse a key in a private line copy, leaving unrelated user text unchanged. */
static char *config_key_trim(char *text)
{
    while (isspace((unsigned char)*text)) ++text;
    size_t length = strlen(text);
    while (length && isspace((unsigned char)text[length - 1])) text[--length] = 0;
    return text;
}

/** Upgrade only old factory drawing/cache values; retain saves and custom settings. */
static int upgrade_hd_defaults(const char *user_config)
{
    FILE *marker = fopen("original-defaults.ini", "rb");
    if (!marker) return 1; /* Only the HD app ships the previous factory marker. */
    fclose(marker);
    DisplaySettings actual, original, hd;
    if (!display_settings_load(&actual, user_config, 1) ||
        !display_settings_load(&original, "original-defaults.ini", 1) ||
        !display_settings_load(&hd, "mission-pc.ini", 1)) return 0;
    unsigned changes = 0, written = 0;
    if (actual.render_width == original.render_width && actual.render_height == original.render_height &&
        (actual.render_width != hd.render_width || actual.render_height != hd.render_height)) changes |= 7;
    if (actual.texture_cache_bytes == original.texture_cache_bytes &&
        actual.texture_cache_bytes != hd.texture_cache_bytes) changes |= 8;
    if (!changes) return 1;
    char backup[sizeof(((SdlGameRuntime *)0)->display_config_path) + 32];
    char temporary[sizeof(backup)];
    if (snprintf(backup, sizeof(backup), "%s.before-hd", user_config) >= (int)sizeof(backup) ||
        snprintf(temporary, sizeof(temporary), "%s.hd-upgrade.tmp", user_config) >= (int)sizeof(temporary) ||
        !copy_default(user_config, backup)) return 0;
    FILE *input = fopen(user_config, "rb");
    if (!input) return 0;
    FILE *output = fopen(temporary, "wb");
    if (!output) { fclose(input); return 0; }
    char line[512], parsed[512], section[32] = "";
    while (fgets(line, sizeof(line), input)) {
        strcpy(parsed, line);
        char *key = config_key_trim(parsed);
        if (!strncmp(key, "\xef\xbb\xbf", 3)) key += 3;
        if (*key == '[') sscanf(key, "[%31[^]]]", section);
        char *equals = strchr(key, '=');
        unsigned bit = 0;
        if (equals) {
            *equals = 0; key = config_key_trim(key);
            if (!strcmp(section, "display")) {
                if (!strcmp(key, "render_width")) bit = 1;
                else if (!strcmp(key, "render_height")) bit = 2;
                else if (!strcmp(key, "filter")) bit = 4;
            } else if (!strcmp(section, "assets") && !strcmp(key, "cache_mb")) bit = 8;
        }
        if (changes & bit) {
            if (bit == 4) fprintf(output, "filter=%s\n", hd.linear_filter ? "linear" : "nearest");
            else fprintf(output, "%s=%d\n", key, bit == 1 ? hd.render_width : bit == 2 ? hd.render_height :
                (int)(hd.texture_cache_bytes / (1024u * 1024u)));
            written |= bit;
        } else fputs(line, output);
    }
    unsigned missing = changes & ~written;
    if (missing & 7) {
        fputs("\n[display]\n", output);
        if (missing & 1) fprintf(output, "render_width=%d\n", hd.render_width);
        if (missing & 2) fprintf(output, "render_height=%d\n", hd.render_height);
        if (missing & 4) fprintf(output, "filter=%s\n", hd.linear_filter ? "linear" : "nearest");
    }
    if (missing & 8) fprintf(output, "\n[assets]\ncache_mb=%d\n", (int)(hd.texture_cache_bytes / (1024u * 1024u)));
    int okay = !ferror(input) && !ferror(output);
    fclose(input);
    if (fclose(output)) okay = 0;
    if (okay && rename(temporary, user_config)) okay = 0;
    if (!okay) remove(temporary);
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
            if (okay) okay = upgrade_hd_defaults(user_config);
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
