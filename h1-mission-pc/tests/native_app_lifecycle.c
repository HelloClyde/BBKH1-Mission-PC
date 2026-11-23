#undef NDEBUG
#include "platform/runtime.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

extern int mission_test_run(int argc, char **argv);

/** Exercise two SDLActivity-style runs in one process, with real scripted keyboard input. */
int main(int argc, char **argv)
{
    if (argc != 3) return 77;
    char path[1024];
    snprintf(path, sizeof(path), "%s/data/DataLib.dat", argv[1]);
    FILE *data = fopen(path, "rb");
    if (!data) { puts("SKIP: lifecycle probe needs prepared private game data"); return 77; }
    fclose(data);
    for (unsigned run = 0; run < 2; ++run) {
        char *capture = run ? "warm-second.bmp" : "warm-first.bmp";
        char *arguments[] = {"h1_mission", "1000", capture, argv[2], "--data-root", argv[1], NULL};
        assert(mission_test_run(6, arguments) == 0);
        assert(g_sdl_runtime.nonzero_pcm_samples > 0);
    }
    FILE *first = fopen("warm-first.bmp", "rb"), *second = fopen("warm-second.bmp", "rb");
    assert(first && second);
    unsigned nonzero = 0;
    int left, right;
    size_t position = 0;
    while ((left = fgetc(first)) != EOF) {
        right = fgetc(second);
        assert(left == right);
        if (position++ > 54 && left) ++nonzero;
    }
    assert(fgetc(second) == EOF && nonzero > 10000);
    fclose(first); fclose(second);
    puts("PASS two complete native app runs, real key events and identical character screens");
    return 0;
}
