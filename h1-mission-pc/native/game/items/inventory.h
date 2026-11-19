#ifndef MISSION_ITEMS_INVENTORY_H
#define MISSION_ITEMS_INVENTORY_H
#include "compat/scalar_types.h"

/**
 * 选择容器后按类别、子类和等级查找物品槽。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t inventory_find_matching_item(uint32_t actor_address, uint8_t container_kind,
                                      uint8_t category, uint8_t subtype, uint8_t grade);

/**
 * 在物品记录数组中按定义字段筛选匹配槽位。
 */
uint32_t inventory_find_matching_record(int item_records, uint32_t capacity, char category,
                                        char subtype, char grade);

/**
 * 把物品加入指定记录数组，检查可叠加数量和空槽。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_add_item_to_records(int item_records, uint16_t capacity, uint32_t item_id);

/**
 * 按物品编号查找并扣除指定数量。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_remove_item_by_id(int actor_address, short item_id, uint32_t quantity,
                                     uint16_t container_kind);

/**
 * 从指定容器槽扣除数量，清空时压缩记录。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_remove_item_at(int actor_address, uint16_t slot_index, uint16_t item_id,
                                  uint32_t container_kind, uint16_t quantity);

/**
 * 扣除指定记录中的物品数量，清空时压缩记录并回收物品资源。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_remove_record_quantity(int item_records, uint32_t capacity, uint32_t slot_index,
                                          uint16_t item_id, uint16_t quantity);

/**
 * 在原接口约定的容器中查找物品。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_find_item(uint32_t actor_address, uint16_t item_id, uint8_t container_kind);

/**
 * 在固定容量记录数组中查找物品编号。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_find_item_in_records(int item_records, uint32_t capacity, short item_id);

/**
 * 在物品记录数组中查找第一个空槽。
 */
uint32_t inventory_find_empty_record(int item_records, uint32_t capacity);

/**
 * 校验商店槽位、库存和金钱，把商品加入背包并扣款。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t shop_buy_item(int actor_address, short item_id, uint32_t shop_slot, uint32_t shop_index);

/**
 * 移除物品记录并回收其资源。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_release_item(int actor_address, short item_id, uint32_t container_kind);

/**
 * 按容器类型返回角色或公共物品数组。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint16_t *inventory_container_records(int actor_address, uint8_t container_kind);

/**
 * 返回指定容器的最大记录数。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t inventory_container_capacity(uint32_t reserved, uint32_t container_kind);

#endif
