/** @file archive.c
 * resources/archive：按职责组织的原生 C 实现。
 */
#include "game/resources/archive.h"
#include "compat/data_layout.h"
#include "runtime/strings.h"
#include "platform/textures.h"

/**
 * 打开资源索引文件，缺失时显示原游戏的提示信息。
 * 修改状态：g_script_error, g_archive_index_file。
 */
uint32_t resource_index_open(uint32_t index_path)
{
    bool file_missing;

    g_archive_index_file = (*h1_gui->file_open)(index_path, 0x83c6a8f8);
    file_missing = g_archive_index_file == 0;
    if (file_missing) {
        g_script_error = 1;
        (*h1_gui->message_box)(0x83c6a8fc, 0x83c6a92c, 0);
    }
    return (uint32_t)!file_missing;
}

/**
 * 关闭资源索引文件。
 * 修改状态：g_archive_index_file。
 */
uint32_t resource_index_close(void)
{
    if (g_archive_index_file != 0) {
        (*h1_gui->file_close)(g_archive_index_file);
    }
    g_archive_index_file = 0;
    return 1;
}

/**
 * 打开资源数据文件，缺失时显示原游戏的提示信息。
 * 修改状态：g_script_error, g_archive_data_file。
 */
uint32_t resource_data_open(uint32_t data_path)
{
    bool file_missing;

    g_archive_data_file = (*h1_gui->file_open)(data_path, 0x83c6a8f8);
    file_missing = g_archive_data_file == 0;
    if (file_missing) {
        g_script_error = 1;
        (*h1_gui->message_box)(0x83c6a8fc, 0x83c6a92c, 0);
    }
    return (uint32_t)!file_missing;
}

/**
 * 关闭资源数据文件。
 * 修改状态：g_archive_data_file。
 */
uint32_t resource_data_close(void)
{
    if (g_archive_data_file != 0) {
        (*h1_gui->file_close)(g_archive_data_file);
    }
    g_archive_data_file = 0;
    return 1;
}

/**
 * 读取资源描述并返回缓存中的资源数据。
 * @param resource_id 资源索引中的编号。
 */
uint32_t resource_data_get(uint32_t resource_id)
{
    uint32_t resource_buffer;
    uint32_t normalized_id;

    normalized_id = resource_id & 0xffff;
    if (14999 < normalized_id - 1) {
        return 0;
    }
    if ((&g_resource_buffers)[normalized_id] == 0) {
        (*h1_gui->file_seek)(g_archive_index_file, normalized_id * 0xc - 0xc, 0);
        (*h1_gui->file_read)(0x83cc1070, 0xc, 1, g_archive_index_file);
        if (g_resource_byte_count == 0) {
            return 0;
        }
        resource_buffer = resource_cache_allocate(g_resource_byte_count + 1);
        (&g_resource_buffers)[normalized_id] = resource_buffer;
        if (resource_buffer == 0) {
            return 0;
        }
        resource_archive_read(normalized_id, g_resource_file_offset, g_resource_byte_count);
    }
    return (&g_resource_buffers)[normalized_id];
}

/**
 * 分配并清零资源数据缓冲区。
 */
uint32_t resource_cache_allocate(uint32_t byte_count)
{
    uint8_t *allocation = (uint8_t *)h1_gui->heap_allocate(byte_count);
    if (allocation)
        bytes_fill(allocation, 0, byte_count);
    return (uint32_t)(uintptr_t)allocation;
}

/**
 * 在缓存中定位资源，必要时分配并从数据文件读取。
 * @param resource_id 资源索引中的编号。
 */
uint32_t resource_load(uint32_t resource_id, int *byte_count_out)
{
    uint32_t normalized_id = resource_id & 0xffff;
    if (normalized_id - 1 > 14999)
        return 0;

    uint32_t index_offset = (normalized_id - 1) * 12;
    h1_gui->file_seek(g_archive_index_file, index_offset, 0);
    h1_gui->file_read(0x83cc1070, 12, 1, g_archive_index_file);
    if ((&g_resource_buffers)[normalized_id] == 0) {
        if (g_resource_byte_count == 0)
            return 0;
        uint32_t resource_buffer = resource_cache_allocate(g_resource_byte_count + 1);
        (&g_resource_buffers)[normalized_id] = resource_buffer;
        if (resource_buffer == 0)
            return 0;
        resource_archive_read(normalized_id, g_resource_file_offset, g_resource_byte_count);
    }
    *byte_count_out = g_resource_byte_count;
    return (&g_resource_buffers)[normalized_id];
}

/**
 * 以 4096 字节分块把资源主体读入已分配的缓存。
 * @param resource_id 资源索引中的编号。
 */
uint32_t resource_archive_read(uint32_t resource_id, uint32_t file_offset, uint32_t byte_count)
{
    uint32_t block_index;
    uint32_t full_block_count;

    full_block_count = byte_count >> 0xc & 0xffff;
    block_index = 0;
    (*h1_gui->file_seek)(g_archive_data_file, file_offset, 0);
    if (full_block_count != 0) {
        do {
            (*h1_gui->file_read)((&g_resource_buffers)[resource_id & 0xffff] + block_index * 0x1000,
                                 0x1000, 1, g_archive_data_file);
            block_index = block_index + 1 & 0xffff;
        } while (block_index < full_block_count);
    }
    (*h1_gui->file_read)((&g_resource_buffers)[resource_id & 0xffff] + full_block_count * 0x1000,
                         byte_count + full_block_count * -0x1000 & 0xffff, 1, g_archive_data_file);
    sdl_texture_source_register(resource_id & 0xffff, (&g_resource_buffers)[resource_id & 0xffff]);
    return 1;
}

/**
 * 释放指定资源的数据缓冲区。
 * @param resource_id 资源索引中的编号。
 */
uint32_t resource_release(uint32_t resource_id)
{
    uint32_t resource_buffer;

    if (((resource_id & 0xffff) != 0) &&
        (resource_buffer = (&g_resource_buffers)[resource_id & 0xffff], resource_buffer != 0)) {
        (*h1_gui->heap_release)(resource_buffer);
        (&g_resource_buffers)[resource_id & 0xffff] = 0;
    }
    return 1;
}

/**
 * 遍历资源编号表并释放全部缓存。
 */
uint32_t resource_release_all(void)
{
    int buffer_table_offset;
    uint32_t resource_buffer;
    uint32_t resource_index;

    resource_index = 0;
    buffer_table_offset = 0;
    do {
        resource_buffer = *(uint32_t *)((int)&g_resource_buffers + buffer_table_offset);
        if (resource_buffer != 0) {
            (*h1_gui->heap_release)(resource_buffer);
            *(uint32_t *)((int)&g_resource_buffers + buffer_table_offset) = 0;
        }
        resource_index = resource_index + 1 & 0xffff;
        buffer_table_offset = resource_index << 2;
    } while (resource_index < 15000);
    return 1;
}
