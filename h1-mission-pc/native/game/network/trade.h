#ifndef MISSION_NETWORK_TRADE_H
#define MISSION_NETWORK_TRADE_H
#include "compat/scalar_types.h"

/**
 * 分配交易记录并发起物品报价。
 */
uint32_t trade_begin_offer(int trade_record);

/**
 * 处理接收后的物品转移及容器更新。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t trade_complete_purchase(int actor_address, uint16_t item_id, int trade_flags);

#endif
