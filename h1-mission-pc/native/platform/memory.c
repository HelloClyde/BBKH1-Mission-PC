#include "platform/runtime.h"
#include <stdlib.h>
#ifdef H1_PORTABLE_NATIVE
#include "portable/core.h"
#endif

/** 将原数据格式中的 32 位地址转换为本进程指针；不执行地址指向的数据。 */
uint8_t *native_pointer(SdlGameRuntime *runtime, uint32_t address, uint32_t byte_count)
{
    (void)runtime;
#ifdef H1_PORTABLE_NATIVE
    return portable_core_pointer(address, byte_count);
#else
    (void)byte_count;
    return (uint8_t *)(uintptr_t)address;
#endif
}

/** 读取原数据格式中的一个字节。 */
uint8_t native_read_u8(SdlGameRuntime *runtime, uint32_t address)
{
    return *native_pointer(runtime, address, 1);
}

/** 按小端顺序读取未对齐的 16 位字段。 */
uint16_t native_read_u16(SdlGameRuntime *runtime, uint32_t address)
{
    const uint8_t *bytes = native_pointer(runtime, address, 2);
    return bytes[0] | bytes[1] << 8;
}

/** 按小端顺序读取未对齐的 32 位字段。 */
uint32_t native_read_u32(SdlGameRuntime *runtime, uint32_t address)
{
    const uint8_t *bytes = native_pointer(runtime, address, 4);
    return bytes[0] | bytes[1] << 8 | (uint32_t)bytes[2] << 16 | (uint32_t)bytes[3] << 24;
}

/** 向原数据字段写入一个字节。 */
void native_write_u8(SdlGameRuntime *runtime, uint32_t address, uint32_t value)
{
    *native_pointer(runtime, address, 1) = (uint8_t)value;
}

/** 按小端顺序写入 16 位字段。 */
void native_write_u16(SdlGameRuntime *runtime, uint32_t address, uint32_t value)
{
    uint8_t *bytes = native_pointer(runtime, address, 2);
    bytes[0] = (uint8_t)value;
    bytes[1] = (uint8_t)(value >> 8);
}

/** 按小端顺序写入 32 位字段。 */
void native_write_u32(SdlGameRuntime *runtime, uint32_t address, uint32_t value)
{
    uint8_t *bytes = native_pointer(runtime, address, 4);
    for (unsigned byte_index = 0; byte_index < 4; ++byte_index)
        bytes[byte_index] = (uint8_t)(value >> (byte_index * 8));
}

/** 分配原生堆内存，返回原 32 位数据布局可保存的地址。 */
uint32_t native_allocate(SdlGameRuntime *runtime, uint32_t byte_count)
{
    (void)runtime;
#ifdef H1_PORTABLE_NATIVE
    return portable_core_allocate(byte_count);
#else
    return (uint32_t)(uintptr_t)malloc(byte_count);
#endif
}

/** 释放原生堆内存；空地址遵循 free 的约定。 */
void native_release(SdlGameRuntime *runtime, uint32_t allocation)
{
    (void)runtime;
#ifdef H1_PORTABLE_NATIVE
    portable_core_release(allocation);
#else
    free((void *)(uintptr_t)allocation);
#endif
}

/** 记录不可继续的宿主接口错误并返回应用清理入口。 */
uint32_t runtime_fail(SdlGameRuntime *runtime, uint32_t location, const char *reason)
{
    fprintf(stderr, "Native runtime error %08x: %s\n", location, reason);
    runtime->runtime_failed = 1;
    longjmp(runtime->exit_point, 1);
}

/** 保留原运算陷阱的失败行为，避免继续使用无效算术结果。 */
void native_trap(unsigned reason)
{
    runtime_fail(&g_sdl_runtime, reason, "invalid arithmetic");
}

/** 调用命名的宿主服务；退出请求在调用边界返回应用清理入口。 */
uint32_t sdl_api_call(unsigned api_namespace, unsigned service_id, const uint32_t *arguments)
{
    uint64_t profile_start = sdl_profile_clock(&g_sdl_runtime);
    uint32_t result = sdl_api_dispatch(&g_sdl_runtime, api_namespace, service_id, arguments);
    sdl_profile_api(&g_sdl_runtime, api_namespace, service_id, profile_start);
    if (g_sdl_runtime.quit_requested)
        longjmp(g_sdl_runtime.exit_point, 1);
    return result;
}
