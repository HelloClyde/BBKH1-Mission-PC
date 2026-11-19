/** @file equipment.c
 * items/equipment：按职责组织的原生 C 实现。
 */
#include "game/items/equipment.h"
#include "compat/data_layout.h"
#include "game/character/actor_record.h"
#include "game/character/equipment_bonuses.h"
#include "game/items/inventory.h"
#include "game/resources/records.h"
#include "runtime/strings.h"
#include "game/ui/character.h"
#include "game/ui/dialogs.h"

static uint32_t item_use_definition(uint32_t actor_address, uint16_t *item_definition,
                                    uint8_t container_kind);
static uint32_t equipment_equip_definition(int actor_address, uint16_t *item_id,
                                           uint32_t item_address);
static uint32_t equipment_take_from_inventory(int actor_address, uint16_t slot_index,
                                              uint16_t *item_address, uint8_t container_kind);
static uint32_t item_consume(int actor_address, uint16_t slot_index, uint16_t *item_address,
                             uint8_t container_kind);
static uint32_t equipment_requirements_met(uint32_t actor_address, uint32_t item_address);
static uint32_t equipment_level_requirement_met(int actor_address, int item_address);
static uint32_t equipment_physique_requirement_met(int actor_address, int item_address);
static uint32_t equipment_spirit_requirement_met(int actor_address, int item_address);
static uint32_t equipment_skill_requirement_met(int actor_address, int item_address);

/**
 * 加载完整物品定义并执行装备或消耗。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t item_use(uint32_t actor_address, short item_id, uint8_t container_kind)
{
    uint32_t equipment_result;
    uint16_t *allocation;

    equipment_result = 0;
    if (item_id != 0) {
        allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
        equipment_result = 0;
        if (allocation != (uint16_t *)0x0) {
            bytes_fill((uint8_t *)allocation, '\0', 0x6e);
            equipment_result = item_definition_read(allocation, (uint32_t)(uint16_t)item_id);
            if ((equipment_result == 0) ||
                (equipment_result = item_use_definition(actor_address, allocation, container_kind),
                 equipment_result == 0)) {
                (*h1_gui->heap_release)((uint32_t)allocation);
                equipment_result = 0;
            } else {
                (*h1_gui->heap_release)((uint32_t)allocation);
                equipment_result = 1;
            }
        }
    }
    return equipment_result;
}

/**
 * 根据物品类型分派装备、消耗品和其他使用行为。
 * @param actor_address 角色记录的 32 位原生地址。
 */
static uint32_t item_use_definition(uint32_t actor_address, uint16_t *item_definition,
                                    uint8_t container_kind)
{
    uint32_t slot_index;
    uint32_t equipment_result;
    uint32_t item_value;

    slot_index = inventory_find_item(actor_address, *item_definition, container_kind);
    equipment_result = 0;
    if (1 < (slot_index + 2 & 0xffff)) {
        if ((char)item_definition[2] == '\x01') {
            item_value = equipment_take_from_inventory(actor_address, (uint16_t)slot_index,
                                                       item_definition, container_kind);
        } else if ((char)item_definition[2] == '\x02') {
            item_value =
                item_consume(actor_address, (uint16_t)slot_index, item_definition, container_kind);
        }
        equipment_result = (uint32_t)(item_value != 0);
    }
    return equipment_result;
}

/**
 * 读取物品定义并执行装备更换。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t equipment_equip_item(uint32_t actor_address, uint16_t item_id, uint8_t container_kind)
{
    uint16_t *allocation;
    uint32_t equipment_result;

    allocation = (uint16_t *)(*h1_gui->heap_allocate)(0x6e);
    equipment_result = 0;
    if (allocation != (uint16_t *)0x0) {
        bytes_fill((uint8_t *)allocation, '\0', 0x6e);
        equipment_result = item_definition_read(allocation, (uint32_t)item_id);
        if ((equipment_result == 0) || (equipment_result = equipment_equip_definition(
                                            actor_address, allocation, (uint32_t)container_kind),
                                        equipment_result == 0)) {
            (*h1_gui->heap_release)((uint32_t)allocation);
            equipment_result = 0;
        } else {
            (*h1_gui->heap_release)((uint32_t)allocation);
            equipment_result = 1;
        }
    }
    return equipment_result;
}

/**
 * 校验装备要求，交换旧装备并更新属性。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 * @param item_address 展开后的物品定义地址。
 * 修改状态：g_items_equipment_state。
 */
static uint32_t equipment_equip_definition(int actor_address, uint16_t *item_id,
                                           uint32_t item_address)
{
    uint32_t equipment_term;
    uint16_t *item_records;
    uint16_t capacity;
    uint32_t masked_value;

    masked_value = item_address & 0xff;
    if ((*(char *)((int)item_id + 0x15) != '\x01') || (equipment_term = 0, *item_id >> 0xe == 3)) {
        if (masked_value == 1) {
            if ((char)item_id[2] == '\x01') {
                if ((*(short *)((uint32_t)*(uint8_t *)((int)item_id + 5) * 2 + actor_address + 6) ==
                     0) &&
                    (equipment_term = equipment_requirements_met(actor_address, (uint32_t)item_id),
                     equipment_term == 1)) {
                    *(uint16_t *)((uint32_t)*(uint8_t *)((int)item_id + 5) * 2 + actor_address +
                                  6) = *item_id;
                    actor_apply_equipment_bonuses(actor_address, *(char *)((int)item_id + 5) + 0xff,
                                                  '\x01');
                    return 1;
                }
            } else if ((char)item_id[2] == '\x02') {
                g_items_equipment_state = 1;
            }
        }
        item_records = (uint16_t *)0x0;
        switch (masked_value) {
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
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
        equipment_term =
            inventory_add_item_to_records((int)item_records, capacity, (uint32_t)*item_id);
    }
    return equipment_term;
}

/**
 * 校验并装备容器中的物品，移除原物品数量。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t equipment_take_from_inventory(int actor_address, uint16_t slot_index,
                                              uint16_t *item_address, uint8_t container_kind)
{
    uint8_t equipment_term;
    short item_id;
    uint32_t equipment_term_next;
    uint32_t equipment_result;
    int equipment_term_previous;

    equipment_term_next = equipment_requirements_met(actor_address, (uint32_t)item_address);
    equipment_result = 0;
    if (equipment_term_next != 0) {
        equipment_term = *(uint8_t *)((int)item_address + 5);
        equipment_term_previous = (uint32_t)equipment_term * 2 + actor_address;
        item_id = *(short *)(equipment_term_previous + 6);
        if ((item_id != 0) && (equipment_term_next = equipment_unequip(actor_address, item_id),
                               equipment_term_next == 0)) {
            return 0;
        }
        *(uint16_t *)(equipment_term_previous + 6) = *item_address;
        actor_apply_equipment_bonuses(actor_address, equipment_term - 1, '\x01');
        equipment_term_next = inventory_remove_item_at(actor_address, slot_index, *item_address,
                                                       (uint32_t)container_kind, 1);
        equipment_result = 0;
        if (equipment_term_next != 0) {
            equipment_result = 1;
        }
    }
    return equipment_result;
}

/**
 * 卸下物品，移回背包并扣除装备加成。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_id 原物品或动态物品编号。
 */
uint32_t equipment_unequip(int actor_address, short item_id)
{
    uint32_t item_value;
    uint32_t equipment_result;

    equipment_result = 0;
    if (item_id != 0) {
        item_value =
            inventory_add_item_to_records(actor_address + 0xb8, 0x33, (uint32_t)(uint16_t)item_id);
        equipment_result = 0;
        if (item_value != 0) {
            item_value = item_definition_get((uint32_t)(uint16_t)item_id);
            equipment_result = 0;
            if (item_value != 0) {
                actor_apply_equipment_bonuses(actor_address, *(char *)(item_value + 1) + 0xff,
                                              '\0');
                equipment_result = 1;
                *(uint16_t *)((uint32_t)*(uint8_t *)(item_value + 1) * 2 + actor_address + 6) = 0;
            }
        }
    }
    return equipment_result;
}

/**
 * 按物品定义应用消耗效果并扣减容器数量。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_address 展开后的物品定义地址。
 * 修改状态：g_items_equipment_state。
 */
static uint32_t item_consume(int actor_address, uint16_t slot_index, uint16_t *item_address,
                             uint8_t container_kind)
{
    uint8_t equipment_term;
    uint32_t equipment_term_next;
    int inherited_result;

    equipment_term = *(uint8_t *)((int)item_address + 5);
    if (equipment_term == 2) {
        equipment_term = (uint8_t)item_address[3];
        if (equipment_term == 2) {
            inherited_result = 0x96;
        } else if (equipment_term < 3) {
            if (equipment_term == 1) {
                inherited_result = 200;
            }
        } else if (equipment_term == 3) {
            inherited_result = 100;
        }
        if ((int)(uint32_t)actor_record(actor_address)->max_spirit <
            (int)((uint32_t)actor_record(actor_address)->spirit + inherited_result)) {
            actor_record(actor_address)->spirit = actor_record(actor_address)->max_spirit;
        } else {
            actor_record(actor_address)->spirit =
                (short)inherited_result + actor_record(actor_address)->spirit;
        }
        goto continue_equipment_next;
    }
    if (equipment_term < 3) {
        if (equipment_term == 1) {
            equipment_term = (uint8_t)item_address[3];
            if (equipment_term == 2) {
                inherited_result = 0xfa;
            } else if (equipment_term < 3) {
                if (equipment_term == 1) {
                    inherited_result = 400;
                }
            } else if (equipment_term == 3) {
                inherited_result = 0x96;
            }
            if ((int)(uint32_t)actor_record(actor_address)->max_health <
                (int)((uint32_t)actor_record(actor_address)->health + inherited_result)) {
                actor_record(actor_address)->health = actor_record(actor_address)->max_health;
            } else {
                actor_record(actor_address)->health =
                    (short)inherited_result + actor_record(actor_address)->health;
            }
        }
        goto continue_equipment_next;
    }
    if (equipment_term != 3)
        goto continue_equipment_next;
    equipment_term = (uint8_t)item_address[3];
    if (equipment_term == 2) {
    continue_equipment:
        inherited_result = 0;
    } else if (equipment_term < 3) {
        if (equipment_term == 1)
            goto continue_equipment;
    } else if (equipment_term == 3) {
        inherited_result = 0;
    }
    if ((int)(uint32_t)actor_record(actor_address)->max_skill <
        (int)((uint32_t)actor_record(actor_address)->skill + inherited_result)) {
        actor_record(actor_address)->skill = actor_record(actor_address)->max_skill;
    } else {
        actor_record(actor_address)->skill =
            (short)inherited_result + actor_record(actor_address)->skill;
    }
continue_equipment_next:
    equipment_term_next = inventory_remove_item_at(actor_address, slot_index, *item_address,
                                                   (uint32_t)container_kind, 1);
    actor_refresh_quick_items(-0x7c3399e0);
    g_items_equipment_state = 1;
    return equipment_term_next;
}

/**
 * 依次校验装备的等级、体格和属性要求。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t equipment_requirements_met(uint32_t actor_address, uint32_t item_address)
{
    uint32_t item_value;
    uint32_t equipment_result;

    item_value = equipment_level_requirement_met(actor_address, item_address);
    equipment_result = 0;
    if (item_value != 0) {
        item_value = equipment_physique_requirement_met(actor_address, item_address);
        equipment_result = 0;
        if (item_value != 0) {
            item_value = equipment_spirit_requirement_met(actor_address, item_address);
            equipment_result = 0;
            if (item_value != 0) {
                item_value = equipment_skill_requirement_met(actor_address, item_address);
                equipment_result = (uint32_t)(item_value != 0);
            }
        }
    }
    return equipment_result;
}

/**
 * 校验装备等级或特殊强化等级要求。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t equipment_level_requirement_met(int actor_address, int item_address)
{
    bool equipment_term;
    uint16_t equipment_term_next;

    if (*(char *)(item_address + 5) == '\x06') {
        equipment_term_next = *(uint16_t *)(item_address + 0x22);
        if (equipment_term_next == 2) {
            equipment_term_next = *(short *)(item_address + 0x44) * 4 + 200;
        } else if (equipment_term_next < 3) {
            if (equipment_term_next != 1) {
                return 0;
            }
            equipment_term_next = *(short *)(item_address + 0x44) * 3 + 100;
        } else {
            if (equipment_term_next != 3) {
                return 0;
            }
            equipment_term_next = *(short *)(item_address + 0x44) * 5 + 300;
        }
        equipment_term = actor_record(actor_address)->level < equipment_term_next;
    } else {
        equipment_term = actor_record(actor_address)->level < *(uint16_t *)(item_address + 0x18);
    }
    if (equipment_term) {
        dialog_notice_show(0x83c6c618, 100, 0);
        return 0;
    }
    return 1;
}

/**
 * 校验装备需要的基础体格属性。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t equipment_physique_requirement_met(int actor_address, int item_address)
{
    uint32_t equipment_result;

    equipment_result = 1;
    if ((*(uint8_t *)(item_address + 5) - 1 < 4) &&
        (actor_record(actor_address)->physique < *(uint16_t *)(item_address + 0x1a))) {
        dialog_notice_show(0x83c6c62c, 100, 0);
        equipment_result = 0;
    }
    return equipment_result;
}

/**
 * 校验装备需要的角色灵气点。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t equipment_spirit_requirement_met(int actor_address, int item_address)
{
    uint32_t equipment_result;

    if ((*(char *)(item_address + 5) == '\x05') &&
        (actor_record(actor_address)->spirit_points < *(uint16_t *)(item_address + 0x1c))) {
        dialog_notice_show(0x83c6c640, 100, 0);
        equipment_result = 0;
    } else {
        equipment_result = 1;
    }
    return equipment_result;
}

/**
 * 校验装备需要的角色技能点。
 * @param actor_address 角色记录的 32 位原生地址。
 * @param item_address 展开后的物品定义地址。
 */
static uint32_t equipment_skill_requirement_met(int actor_address, int item_address)
{
    uint32_t equipment_result;

    if ((*(char *)(item_address + 5) == '\x05') &&
        (actor_record(actor_address)->skill_points < *(uint16_t *)(item_address + 0x1e))) {
        dialog_notice_show(0x83c6c654, 100, 0);
        equipment_result = 0;
    } else {
        equipment_result = 1;
    }
    return equipment_result;
}
