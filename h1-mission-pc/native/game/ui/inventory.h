#ifndef MISSION_UI_INVENTORY_H
#define MISSION_UI_INVENTORY_H
#include "compat/scalar_types.h"

/**
 * 处理背包、装备槽、物品选择、使用和拖动。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t inventory_dialog_run(int actor_address);

/**
 * 处理背包与公共容器之间的物品移动。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t storage_dialog_run(int actor_address);

/**
 * 处理商店商品列表、价格和买卖操作。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t shop_dialog_run(int actor_address, uint32_t shop_index);

/**
 * 绘制物品图标、名称、数量和选中状态。
 * @param item_id 原物品或动态物品编号。
 * @param canvas 目标画布编号。
 */
uint32_t inventory_draw_item_entry(short x, short y, short width, short height, short item_id,
                                   uint32_t canvas, uint8_t detail_mode, uint8_t page,
                                   uint32_t quantity, char show_quantity);

/**
 * 从物品定义读取界面图标资源编号。
 * @param item_id 原物品或动态物品编号。
 */
uint16_t item_icon_resource(short item_id);

/**
 * 显示物品选择列表并返回选中的物品。
 */
uint32_t item_selection_dialog_run(void);

/**
 * 分行绘制品质、属性、要求与附加效果说明。
 * @param item_id 原物品或动态物品编号。
 * @param canvas 目标画布编号。
 */
uint32_t item_details_draw(char draw_enabled, uint16_t item_id, uint32_t canvas, short left,
                           short top, short right, short bottom, uint8_t detail_mode, char page,
                           uint8_t line_offset);

/**
 * 绘制物品悬浮提示的背景、名称和图标。
 */
uint32_t item_draw_tooltip(void);

#endif
