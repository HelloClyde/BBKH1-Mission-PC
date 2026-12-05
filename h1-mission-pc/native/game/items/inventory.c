/** @file inventory.c
 * items/inventory：按职责组织的原生 C 实现。
 */
#include "game/items/inventory.h"
#include "compat/data_layout.h"
#include "game/items/generation.h"
#include "game/resources/records.h"
#include "runtime/strings.h"
#include "game/ui/dialogs.h"

static uint32_t inventory_find_item_in_container(int actor_address, uint16_t item_id,
                                                 uint32_t container_kind);
static uint32_t actor_has_item(short item_id);

/**
 * 选择容器后按类别、子类和等级查找物品槽。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint32_t inventory_find_matching_item(uint32_t actor_address, uint8_t container_kind,
                                      uint8_t category, uint8_t subtype, uint8_t grade)
{
    uint16_t *item_records;
    uint32_t capacity;

    item_records = inventory_container_records(actor_address, container_kind);
    capacity = inventory_container_capacity(actor_address, (uint32_t)container_kind);
    capacity =
        inventory_find_matching_record((int)item_records, capacity, category, subtype, grade);
    return capacity;
}

/**
 * 在物品记录数组中按定义字段筛选匹配槽位。
 */
uint32_t inventory_find_matching_record(int item_records, uint32_t capacity, char category,
                                        char subtype, char grade)
{
    int shifted_value;
    char *inventory_term;
    uint32_t inventory_index;
    uint32_t item_id;

    if (((category != '\0') || (subtype != '\0')) || (inventory_index = 0, grade != '\0')) {
        inventory_index = 0;
        if ((capacity & 0xffff) != 0) {
            shifted_value = 0;
            do {
                item_id = (uint32_t)*(uint16_t *)(shifted_value + item_records + 2);
                if (((item_id != 0) && (inventory_term = (char *)item_definition_get(item_id),
                                        inventory_term != (char *)0x0)) &&
                    (category != '\0')) {
                    if (((subtype == '\0') && (grade == '\0')) && (*inventory_term == category)) {
                        return inventory_index;
                    }
                    if (category != '\0') {
                        if ((((subtype != '\0') && (grade == '\0')) &&
                             (*inventory_term == category)) &&
                            (inventory_term[1] == subtype)) {
                            return inventory_index;
                        }
                        if (((category != '\0') && (subtype != '\0')) &&
                            (((grade != '\0' &&
                               ((*inventory_term == category && (inventory_term[1] == subtype)))) &&
                              (inventory_term[2] == grade)))) {
                            return inventory_index;
                        }
                    }
                }
                inventory_index = inventory_index + 1 & 0xffff;
                shifted_value = inventory_index << 2;
            } while (inventory_index < (capacity & 0xffff));
        }
        inventory_index = 0xffff;
    }
    return inventory_index;
}

/**
 * 把物品加入指定记录数组，检查可叠加数量和空槽。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_add_item_to_records(int item_records, uint16_t capacity, uint32_t item_id)
{
    uint16_t inventory_term;
    uint32_t masked_value;
    uint16_t *inventory_term_next;
    uint16_t *inventory_term_previous;

    masked_value = item_definition_get(item_id & 0xffff);
    if (masked_value == 0) {
        return 0;
    }
    if ((*(char *)(masked_value + 0x11) == '\x01') && ((item_id & 0xffff) >> 0xe != 3)) {
        return 0;
    }
    masked_value = inventory_find_item_in_records(item_records, (uint32_t)capacity, (short)item_id);
    if (masked_value == 0xffff) {
    continue_inventory:
        dialog_notice_show(0x83c6c51c, 100, 0);
        masked_value = 0;
    } else {
        if (masked_value == 0xfffe) {
            masked_value = inventory_find_empty_record(item_records, (uint32_t)capacity);
            if (masked_value == 0xffff)
                goto continue_inventory;
            inventory_term_next = (uint16_t *)(masked_value * 4 + item_records);
            *inventory_term_next = 1;
            inventory_term_next[1] = (short)item_id;
        } else {
            inventory_term_previous = (uint16_t *)(masked_value * 4 + item_records);
            inventory_term = *inventory_term_previous;
            if (0x31 < inventory_term)
                goto continue_inventory;
            *inventory_term_previous = inventory_term + 1;
        }
        masked_value = 1;
    }
    return masked_value;
}

/**
 * 按物品编号查找并扣除指定数量。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_remove_item_by_id(int actor_address, short item_id, uint32_t container_kind,
                                     uint16_t quantity)
{
    uint32_t capacity;
    uint32_t slot_index;
    uint16_t *item_records;
    uint32_t container_kind_next;

    container_kind_next = container_kind & 0xff;
    capacity = 1;
    if (item_id != 0) {
        capacity = 0x20;
        if (container_kind_next != 2) {
            if (container_kind_next < 3) {
                capacity = 0x33;
                if (container_kind_next != 1) {
                    capacity = 0;
                }
            } else {
                capacity = 0x1e;
                if (4 < container_kind_next - 0xb) {
                    capacity = 0;
                }
            }
        }
        switch (container_kind_next) {
        default:
            item_records = (uint16_t *)0x0;
            break;
        case 1:
            item_records = (uint16_t *)(actor_address + 0xb8);
            break;
        case 2:
            item_records = (uint16_t *)(actor_address + 0x184);
            break;
        case 0xb:
            item_records = &g_shared_item_containers;
            break;
        case 0xc:
            item_records = (uint16_t *)&g_items_inventory_state;
            break;
        case 0xd:
            item_records = (uint16_t *)&g_items_inventory_state_next;
            break;
        case 0xe:
            item_records = (uint16_t *)&g_items_inventory_state_previous;
            break;
        case 0xf:
            item_records = (uint16_t *)&g_items_inventory_state_candidate;
        }
        if (!item_records || !capacity) {
            return 0;
        }
        slot_index = inventory_find_item_in_records((int)item_records, capacity, item_id);
        /* 未找到返回 0xfffe/0xffff，不能将其当作物品槽继续访问。 */
        if (slot_index >= capacity) {
            return 0;
        }
        capacity = inventory_remove_item_at(actor_address, (uint16_t)slot_index, item_id,
                                            container_kind_next, quantity);
        capacity = (uint32_t)(capacity != 0);
    }
    return capacity;
}

/**
 * 从指定容器槽扣除数量，清空时压缩记录。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_remove_item_at(int actor_address, uint16_t slot_index, uint16_t item_id,
                                  uint32_t container_kind, uint16_t quantity)
{
    uint16_t *item_records;
    uint32_t capacity;
    uint32_t masked_value;

    masked_value = container_kind & 0xff;
    switch (masked_value) {
    default:
        item_records = (uint16_t *)0x0;
        break;
    case 1:
        item_records = (uint16_t *)(actor_address + 0xb8);
        break;
    case 2:
        item_records = (uint16_t *)(actor_address + 0x184);
        break;
    case 0xb:
        item_records = &g_shared_item_containers;
        break;
    case 0xc:
        item_records = (uint16_t *)&g_items_inventory_state;
        break;
    case 0xd:
        item_records = (uint16_t *)&g_items_inventory_state_next;
        break;
    case 0xe:
        item_records = (uint16_t *)&g_items_inventory_state_previous;
        break;
    case 0xf:
        item_records = (uint16_t *)&g_items_inventory_state_candidate;
    }
    capacity = 0x20;
    if (masked_value != 2) {
        if (masked_value < 3) {
            capacity = 0x33;
            if (masked_value != 1) {
                capacity = 0;
            }
        } else {
            capacity = 0x1e;
            if (4 < masked_value - 0xb) {
                capacity = 0;
            }
        }
    }
    if (!item_records || !capacity || slot_index >= capacity || !item_id || !quantity) {
        return 0;
    }
    masked_value = inventory_remove_record_quantity((int)item_records, capacity,
                                                    (uint32_t)slot_index, item_id, quantity);
    return masked_value;
}

/**
 * 扣除指定记录中的物品数量，清空时压缩记录并回收物品资源。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_remove_record_quantity(int item_records, uint32_t capacity, uint32_t slot_index,
                                          uint16_t item_id, uint16_t quantity)
{
    uint32_t item_id_next;
    uint16_t inventory_term;
    uint32_t inventory_result;
    int masked_value;
    uint16_t *inventory_term_next;
    uint16_t *last_record;
    uint32_t capacity_next;
    uint32_t last_slot;

    capacity_next = capacity & 0xffff;
    /* 必须在第一次解引用之前验证；直接调用底层接口也不能越界。 */
    if (!item_records || !capacity_next || slot_index >= capacity_next || !item_id || !quantity) {
        return 0;
    }
    masked_value = slot_index * 4;
    item_id_next = (uint32_t)item_id;
    if (*(uint16_t *)(masked_value + item_records + 2) != item_id_next) {
        inventory_result = inventory_find_item_in_records(item_records, capacity_next, item_id);
        if (inventory_result >= capacity_next) {
            return 0;
        }
        masked_value = inventory_result << 2;
    }
    inventory_term_next = (uint16_t *)(masked_value + item_records);
    inventory_result = 0;
    if (quantity <= *inventory_term_next) {
        inventory_term = *inventory_term_next - quantity;
        *inventory_term_next = inventory_term;
        if (inventory_term == 0) {
            /* 找最后一个有效栈；空容器或记录空洞不能形成 records[-1]。 */
            last_slot = capacity_next;
            do {
                --last_slot;
                last_record = (uint16_t *)(item_records + last_slot * 4);
                if (last_record[0] && last_record[1]) {
                    break;
                }
            } while (last_slot);
            if (last_record > inventory_term_next && last_record[0] && last_record[1]) {
                *(uint32_t *)inventory_term_next = *(uint32_t *)last_record;
                bytes_fill((uint8_t *)last_record, '\0', 4);
            } else {
                bytes_fill((uint8_t *)inventory_term_next, '\0', 4);
            }
            if ((item_id & 0xc000) == 0) {
                capacity_next = item_definition_get(item_id_next);
                if ((capacity_next != 0) &&
                    ((&g_image_is_decoded)[*(uint16_t *)(capacity_next + 0x12)] != '\0')) {
                    (*h1_gui->image_release)(
                        (uint32_t)(&g_decoded_images +
                                   (uint32_t)*(uint16_t *)(capacity_next + 0x12) * 0xc));
                    (&g_image_is_decoded)[*(uint16_t *)(capacity_next + 0x12)] = 0;
                }
                item_record_list_release(item_id_next);
                inventory_result = 1;
            } else {
                capacity_next = actor_has_item(item_id);
                inventory_result = 1;
                if (capacity_next == 0) {
                    capacity_next = item_definition_get(item_id_next);
                    if ((capacity_next != 0) &&
                        ((&g_image_is_decoded)[*(uint16_t *)(capacity_next + 0x12)] != '\0')) {
                        (*h1_gui->image_release)(
                            (uint32_t)(&g_decoded_images +
                                       (uint32_t)*(uint16_t *)(capacity_next + 0x12) * 0xc));
                        (&g_image_is_decoded)[*(uint16_t *)(capacity_next + 0x12)] = 0;
                    }
                    item_record_chain_release(item_id_next);
                    item_id_release(-0x7c33f040, item_id_next & 0xff);
                    inventory_result = 1;
                }
            }
        } else {
            inventory_result = 1;
        }
    }
    return inventory_result;
}

/**
 * 在原接口约定的容器中查找物品。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_find_item(uint32_t actor_address, uint16_t item_id, uint8_t container_kind)
{
    uint32_t inventory_result;

    inventory_result =
        inventory_find_item_in_container(actor_address, item_id, (uint32_t)container_kind);
    return inventory_result;
}

/**
 * 选择容器及容量后搜索物品编号。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t inventory_find_item_in_container(int actor_address, uint16_t item_id,
                                                 uint32_t container_kind)
{
    uint16_t *item_records;
    uint32_t capacity;
    uint32_t masked_value;

    masked_value = container_kind & 0xff;
    switch (masked_value) {
    default:
        item_records = (uint16_t *)0x0;
        break;
    case 1:
        item_records = (uint16_t *)(actor_address + 0xb8);
        break;
    case 2:
        item_records = (uint16_t *)(actor_address + 0x184);
        break;
    case 0xb:
        item_records = &g_shared_item_containers;
        break;
    case 0xc:
        item_records = (uint16_t *)&g_items_inventory_state;
        break;
    case 0xd:
        item_records = (uint16_t *)&g_items_inventory_state_next;
        break;
    case 0xe:
        item_records = (uint16_t *)&g_items_inventory_state_previous;
        break;
    case 0xf:
        item_records = (uint16_t *)&g_items_inventory_state_candidate;
    }
    capacity = 0x20;
    if (masked_value != 2) {
        if (masked_value < 3) {
            capacity = 0x33;
            if (masked_value != 1) {
                capacity = 0;
            }
        } else {
            capacity = 0x1e;
            if (4 < masked_value - 0xb) {
                capacity = 0;
            }
        }
    }
    masked_value = inventory_find_item_in_records((int)item_records, capacity, item_id);
    return masked_value;
}

/**
 * 在固定容量记录数组中查找物品编号。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t inventory_find_item_in_records(int item_records, uint32_t capacity, short item_id)
{
    short stored_item_id;
    uint32_t slot_index;
    uint32_t next_slot;

    if (!item_records) {
        return 0xfffe;
    }
    slot_index = 0xfffe;
    if (item_id != 0) {
        slot_index = 0;
        if ((capacity & 0xffff) != 0) {
            do {
                stored_item_id = *(short *)(slot_index * 4 + item_records + 2);
                if (stored_item_id == 0) {
                    return 0xfffe;
                }
                next_slot = slot_index + 1 & 0xffff;
                if (stored_item_id == item_id) {
                    return slot_index;
                }
                slot_index = next_slot;
            } while (next_slot < (capacity & 0xffff));
        }
        slot_index = 0xffff;
    }
    return slot_index;
}

/**
 * 在物品记录数组中查找第一个空槽。
 */
uint32_t inventory_find_empty_record(int item_records, uint32_t capacity)
{
    uint32_t slot_index;
    uint32_t next_slot;

    if (!item_records) {
        return 0xffff;
    }
    slot_index = 0;
    if ((capacity & 0xffff) != 0) {
        do {
            next_slot = slot_index + 1 & 0xffff;
            if (*(short *)(slot_index * 4 + item_records + 2) == 0) {
                return slot_index;
            }
            slot_index = next_slot;
        } while (next_slot < (capacity & 0xffff));
    }
    return 0xffff;
}

/**
 * 检查角色的背包、另一物品容器及装备槽中是否持有指定物品。
 * @param item_id 原物品或动态物品编号。
 */
static uint32_t actor_has_item(short item_id)
{
    short *item_value;
    uint32_t item_value_next;
    uint32_t masked_value;

    item_value_next = inventory_find_item_in_container(-0x7c3399e0, item_id, 1);
    masked_value = 1;
    if ((item_value_next + 2 & 0xffff) < 2) {
        item_value_next = inventory_find_item_in_container(-0x7c3399e0, item_id, 2);
        masked_value = 1;
        if ((item_value_next + 2 & 0xffff) < 2) {
            masked_value = 0;
            item_value_next = 1;
            do {
                item_value = &g_actors_record_field_8 + masked_value;
                masked_value = item_value_next & 0xffff;
                if (*item_value == item_id) {
                    return 1;
                }
                item_value_next = masked_value + 1;
            } while (masked_value < 10);
            masked_value = 0;
        }
    }
    return masked_value;
}

/**
 * 校验商店槽位、库存和金钱，把商品加入背包并扣款。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 * 修改状态：g_items_equipment_state, g_actors_money。
 */
uint32_t shop_buy_item(int actor_address, short item_id, uint32_t shop_slot, uint32_t shop_index)
{
    uint16_t inventory_term;
    uint32_t item_value;
    uint32_t item_id_next;
    uint8_t *message;
    short *masked_value;

    item_id_next = (uint32_t)(uint16_t)item_id;
    item_value = item_definition_get(item_id_next);
    if ((item_value != 0) &&
        (masked_value =
             &g_shared_item_containers + (shop_slot & 0xff) * 2 + (shop_index & 0xff) * 0x5b,
         (uint16_t)(&g_script_opcodes_world_state_previous)[(shop_slot & 0xff) * 2 +
                                                            (shop_index & 0xff) * 0x5b] ==
             item_id_next)) {
        message = &k_items_inventory_data;
        if (*masked_value != 0) {
            message = &k_items_inventory_data_next;
            if ((int)((uint32_t)*(uint16_t *)(item_value + 0x1c) * 100) <= g_actors_money) {
                item_id_next =
                    inventory_add_item_to_records(actor_address + 0xb8, 0x33, item_id_next);
                if (item_id_next == 0) {
                    return 0;
                }
                inventory_term = *(uint16_t *)(item_value + 0x1c);
                g_items_equipment_state = 1;
                *masked_value = *masked_value + -1;
                g_actors_money = g_actors_money + (uint32_t)inventory_term * -100;
                return 1;
            }
        }
        dialog_notice_show((uint32_t)message, 0x32, 0);
    }
    return 0;
}

/**
 * 移除物品记录并回收其资源。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 * 修改状态：g_items_equipment_state, g_actors_money。
 */
uint32_t inventory_release_item(int actor_address, short item_id, uint32_t container_kind)
{
    uint32_t item_value;
    uint32_t masked_value;
    int inventory_term;
    uint32_t inventory_result;

    item_value = item_definition_get((uint32_t)(uint16_t)item_id);
    inventory_result = 0;
    if ((item_value != 0) && ((uint32_t)*(uint16_t *)((container_kind & 0xff) * 4 + actor_address +
                                                      0xba) == (uint32_t)(uint16_t)item_id)) {
        masked_value = inventory_remove_record_quantity(actor_address + 0xb8, 0x33,
                                                        container_kind & 0xff, item_id, 1);
        inventory_result = 0;
        if (masked_value != 0) {
            g_items_equipment_state = 1;
            inventory_term = g_actors_money + (uint32_t)*(uint16_t *)(item_value + 0x1c) * 0x32;
            g_actors_money = 999999999;
            if (inventory_term < 1000000000) {
                g_actors_money = inventory_term;
            }
            inventory_result = 1;
        }
    }
    return inventory_result;
}

/**
 * 按容器类型返回角色或公共物品数组。
 * @param actor_address 角色记录的 32 位原生地址。
 */
uint16_t *inventory_container_records(int actor_address, uint8_t container_kind)
{
    switch (container_kind) {
    default:
        return (uint16_t *)0x0;
    case '\x01':
        return (uint16_t *)(actor_address + 0xb8);
    case '\x02':
        return (uint16_t *)(actor_address + 0x184);
    case '\v':
        return &g_shared_item_containers;
    case '\f':
        return (uint16_t *)&g_items_inventory_state;
    case '\r':
        return (uint16_t *)&g_items_inventory_state_next;
    case '\x0e':
        return (uint16_t *)&g_items_inventory_state_previous;
    case '\x0f':
        return (uint16_t *)&g_items_inventory_state_candidate;
    }
}

/**
 * 返回指定容器的最大记录数。
 * @param reserved 原接口保留的参数；当前函数不读取。
 */
uint32_t inventory_container_capacity(uint32_t reserved, uint32_t container_kind)
{
    uint32_t inventory_result;
    uint32_t masked_value;

    masked_value = container_kind & 0xff;
    inventory_result = 0x20;
    if (masked_value != 2) {
        if (masked_value < 3) {
            if (masked_value == 1) {
                return 0x33;
            }
        } else if (masked_value - 0xb < 5) {
            return 0x1e;
        }
        inventory_result = 0;
    }
    return inventory_result;
}
