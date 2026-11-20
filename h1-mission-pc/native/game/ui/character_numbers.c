#include "game/ui/character_numbers.h"
#include "game/ui/hud.h"
#include "game/character/actor_record.h"
#include "compat/data_layout.h"

/** 保留完整的 16 位横坐标，避免把 256 截断成 0 后让等级数字覆盖左侧标题。 */
void character_draw_level_number(uint32_t actor_address, uint16_t digit_resource, uint32_t canvas)
{
    uint32_t packed_position = k_ui_character_level_position;
    int16_t relative_x = (int16_t)packed_position;
    int16_t relative_y = (int16_t)(packed_position >> 16);
    hud_draw_number(k_ui_character_data_30 + relative_x, k_ui_character_data_31 + relative_y,
                    actor_record(actor_address)->level, digit_resource, k_ui_inventory_data_6,
                    (uint32_t)k_ui_inventory_data_7, 7, 1, 0, canvas);
}
