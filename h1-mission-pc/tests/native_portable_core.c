#undef NDEBUG
#include "portable/core.h"
#include "portable/address.h"
#include "platform/runtime.h"
#include <assert.h>
#include <string.h>

SdlGameRuntime g_sdl_runtime;

/** Validate relocated data, stable heap views and an actual rejected out-of-window span. */
int main(void)
{
    _Static_assert(sizeof(void *) == 8, "This probe checks a native 64-bit host");
    assert(portable_core_initialize());
    uint32_t slot = 0x83cdfb00u;
    uint32_t original = native_read_u32(&g_sdl_runtime, slot);
    native_write_u32(&g_sdl_runtime, slot, 0x12345678);
    uint8_t *canonical = native_pointer(&g_sdl_runtime, slot, 4);
    uint8_t *backing = native_pointer(&g_sdl_runtime, portable_data_storage + slot - 0x83c00000u, 4);
    assert(canonical == backing && canonical[0] == 0x78 && canonical[3] == 0x12);
    native_write_u32(&g_sdl_runtime, slot, original);
    uint32_t allocation = native_allocate(&g_sdl_runtime, 64);
    assert(allocation);
    uint8_t *before_growth = native_pointer(&g_sdl_runtime, allocation, 64);
    assert((uintptr_t)before_growth != allocation);
    memset(before_growth, 0x5a, 64);
    uint32_t large = native_allocate(&g_sdl_runtime, 40 * 1024 * 1024);
    assert(large);
    uint8_t *end = native_pointer(&g_sdl_runtime, large + 40 * 1024 * 1024 - 1, 1);
    *end = 0x6b;
    assert(before_growth == native_pointer(&g_sdl_runtime, allocation, 64));
    for (unsigned index = 0; index < 64; ++index) assert(before_growth[index] == 0x5a);
    native_release(&g_sdl_runtime, large);
    native_release(&g_sdl_runtime, allocation);
    if (!setjmp(g_sdl_runtime.exit_point)) {
        native_pointer(&g_sdl_runtime, 0x83cdffffu, 2);
        assert(!"Out-of-window canonical data span was accepted");
    }
    assert(g_sdl_runtime.runtime_failed);
    portable_core_shutdown();
    puts("PASS native 64-bit data window, stable allocation growth and bounds rejection");
    return 0;
}
