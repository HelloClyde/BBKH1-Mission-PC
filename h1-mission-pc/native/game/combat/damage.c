/** @file damage.c
 * combat/damage：按职责组织的原生 C 实现。
 */
#include "game/combat/damage.h"
#include "compat/data_layout.h"
#include "runtime/strings.h"

/**
 * 抽取玩家攻击范围并应用防御、穿透和暴击概率。
 */
int combat_roll_player_damage(int attacker_address, int target_address, char attack_kind)
{
    char damage_term;
    short damage_term_next;
    uint16_t damage_term_previous;
    short damage_value;
    short damage_term_candidate;
    uint32_t random_value;
    int remainder;
    int remainder_next;
    int remainder_previous;
    uint32_t damage_value_next;
    uint32_t random_value_next;

    if (attack_kind == '\x01') {
        damage_term =
            *(char *)((uint32_t)*(uint8_t *)(target_address + 0x23) * 0x48 + target_address + 0x5c);
        if (damage_term == '\x01') {
            damage_term_previous = *(uint16_t *)(target_address + 0x28);
        } else {
            if (damage_term != '\x02')
                goto continue_damage;
            damage_term_previous = *(uint16_t *)(target_address + 0x2a);
        }
        random_value_next =
            (uint32_t)*(uint16_t *)(target_address + 0x14) + (uint32_t)damage_term_previous &
            0xffff;
    } else {
    continue_damage:
        random_value_next = (uint32_t)*(uint16_t *)(target_address + 0x14);
    }
    random_value = (*h1_gui->random_next)();
    remainder = ((uint32_t)*(uint16_t *)(attacker_address + 0x62) -
                 (uint32_t)*(uint16_t *)(attacker_address + 0x60)) +
                1;
    if (remainder == 0) {
        trap(7);
    }
    remainder = integer_absolute((int)random_value % remainder);
    damage_term_next = *(short *)(attacker_address + 0x60);
    random_value = (*h1_gui->random_next)();
    remainder_next = ((uint32_t)*(uint16_t *)(attacker_address + 0x66) -
                      (uint32_t)*(uint16_t *)(attacker_address + 100)) +
                     1;
    if (remainder_next == 0) {
        trap(7);
    }
    remainder_next = integer_absolute((int)random_value % remainder_next);
    damage_term_candidate = *(short *)(attacker_address + 100);
    random_value = (*h1_gui->random_next)();
    remainder_previous = ((uint32_t)*(uint16_t *)(attacker_address + 0x6a) -
                          (uint32_t)*(uint16_t *)(attacker_address + 0x68)) +
                         1;
    if (remainder_previous == 0) {
        trap(7);
    }
    remainder_previous = integer_absolute((int)random_value % remainder_previous);
    damage_value = (short)random_value_next;
    if (attack_kind == '\x01') {
        damage_term = *(char *)((uint32_t)*(uint8_t *)(attacker_address + 0x81) * 0x48 +
                                attacker_address + 0x210);
        damage_term_candidate = (damage_term_candidate + (short)remainder_next) - damage_value;
        if ((damage_term == '\x01') ||
            (damage_term_candidate =
                 (*(short *)(attacker_address + 0x68) + (short)remainder_previous) - damage_value,
             damage_term == '\x02'))
            goto continue_damage_next;
    }
    damage_term_candidate = (damage_term_next + (short)remainder) - damage_value;
continue_damage_next:
    damage_value_next = (uint32_t)g_actors_record_field_83;
    remainder_next = (int)damage_term_candidate;
    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 100);
    if (remainder < (int)damage_value_next) {
        remainder = (remainder_next + random_value_next) * 0x10000;
    } else {
        random_value = (uint32_t)g_actors_record_field_84;
        random_value_next = runtime_random();
        remainder_previous = integer_absolute((int)random_value_next % 100);
        remainder = remainder_next << 0x11;
        if ((int)random_value <= remainder_previous) {
            if (-1 < remainder_next) {
                return remainder_next;
            }
            return 0;
        }
    }
    remainder = remainder >> 0x10;
    if (remainder < 0) {
        remainder = 0;
    }
    return remainder;
}

/**
 * 计算敌方攻击造成的伤害，并应用闪避和减伤。
 */
int combat_roll_enemy_damage(int defender_address, int attacker_address, char attack_kind)
{
    char damage_term;
    uint16_t damage_term_next;
    uint32_t random_value;
    int remainder;
    uint32_t random_value_next;
    uint32_t damage_value;
    int damage_term_previous;

    random_value_next = (uint32_t)g_actors_record_field_85;
    random_value = runtime_random();
    remainder = integer_absolute((int)random_value % 100);
    if (remainder < (int)random_value_next) {
        return 0;
    }
    if (attack_kind == '\x02') {
        damage_term = *(char *)((uint32_t)*(uint8_t *)(defender_address + 0x81) * 0x48 +
                                defender_address + 0x210);
        if (damage_term == '\x01') {
            damage_term_next = *(uint16_t *)(defender_address + 0x54);
        } else {
            if (damage_term != '\x02')
                goto continue_damage;
            damage_term_next = *(uint16_t *)(defender_address + 0x56);
        }
        random_value =
            (uint32_t)*(uint16_t *)(defender_address + 0x52) + (uint32_t)damage_term_next & 0xffff;
    } else {
    continue_damage:
        random_value = (uint32_t)*(uint16_t *)(defender_address + 0x52);
    }
    if (attack_kind == '\x02') {
        damage_term = *(char *)((uint32_t)*(uint8_t *)(attacker_address + 0x23) * 0x48 +
                                attacker_address + 0x5c);
        if (damage_term == '\x01') {
            damage_term_next = *(uint16_t *)(attacker_address + 0x24);
        } else {
            if (damage_term != '\x02')
                goto continue_damage_next;
            damage_term_next = *(uint16_t *)(attacker_address + 0x2a);
        }
        random_value_next =
            (uint32_t)*(uint16_t *)(attacker_address + 0xc) + (uint32_t)damage_term_next;
    } else {
    continue_damage_next:
        random_value_next = (uint32_t)*(uint16_t *)(attacker_address + 0xc);
    }
    damage_value = (uint32_t)g_actors_record_field_86;
    damage_term_previous = (int)((random_value_next - (random_value >> 1)) * 0x10000) >> 0x10;
    random_value_next = runtime_random();
    remainder = integer_absolute((int)random_value_next % 100);
    if (remainder < (int)damage_value) {
        remainder = (int)((damage_term_previous - (random_value >> 1)) * 0x10000) >> 0x10;
        if (remainder < 0) {
            remainder = 0;
        }
    } else {
        remainder = 0;
        if (-1 < damage_term_previous) {
            remainder = damage_term_previous;
        }
    }
    return remainder;
}
