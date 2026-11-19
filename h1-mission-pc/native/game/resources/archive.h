#ifndef MISSION_RESOURCES_ARCHIVE_H
#define MISSION_RESOURCES_ARCHIVE_H
#include "compat/scalar_types.h"

/**
 * 打开资源索引文件，缺失时显示原游戏的提示信息。
 */
uint32_t resource_index_open(uint32_t index_path);

/**
 * 关闭资源索引文件。
 */
uint32_t resource_index_close(void);

/**
 * 打开资源数据文件，缺失时显示原游戏的提示信息。
 */
uint32_t resource_data_open(uint32_t data_path);

/**
 * 关闭资源数据文件。
 */
uint32_t resource_data_close(void);

/**
 * 读取资源描述并返回缓存中的资源数据。
 * @param resource_id 资源索引中的编号。
 */
uint32_t resource_data_get(uint32_t resource_id);

/**
 * 为资源创建缓存节点和数据缓冲区。
 */
uint32_t resource_cache_allocate(uint32_t byte_count);

/**
 * 在缓存中定位资源，必要时分配并从数据文件读取。
 * @param resource_id 资源索引中的编号。
 */
uint32_t resource_load(uint32_t resource_id, int *byte_count_out);

/**
 * 从数据文件读取资源头和主体。
 * @param resource_id 资源索引中的编号。
 */
uint32_t resource_archive_read(uint32_t resource_id, uint32_t file_offset, uint32_t byte_count);

/**
 * 释放指定资源的缓存节点。
 * @param resource_id 资源索引中的编号。
 */
uint32_t resource_release(uint32_t resource_id);

/**
 * 释放当前资源链表中的全部缓存。
 */
uint32_t resource_release_all(void);

#endif
