/** @file damage.c
 * combat/damage：按职责组织的原生 C 实现。
 */
#include "game/combat/damage.h"
#include "compat/data_layout.h"
#include "runtime/strings.h"

/** 在无符号存档范围内抽取攻击，保留原版三次随机抽样的顺序。 */
static int roll_player_attack(int actor_address,unsigned offset)
{
    unsigned minimum=*(uint16_t *)(actor_address+offset);
    unsigned maximum=*(uint16_t *)(actor_address+offset+2);
    if(maximum<minimum){unsigned swap=minimum;minimum=maximum;maximum=swap;}
    int random=(int)(*h1_gui->random_next)();
    return (int)minimum+integer_absolute(random%(int)(maximum-minimum+1));
}

/** 后续扣血接口保留原有有符号16位 ABI，在最后边界饱和，不能回绕为负伤害。 */
static int bounded_player_damage(int damage)
{
    return damage<0?0:damage>32767?32767:damage;
}

/** 使用宽整数计算防御、穿透和暴击；正常数值保留原版随机调用顺序与概率。 */
int combat_roll_player_damage(int attacker_address,int target_address,char attack_kind)
{
    int defense=*(uint16_t *)(target_address+0x14);
    unsigned enemy_skill=*(uint8_t *)(target_address+0x23);
    if(attack_kind==1 && enemy_skill<4) {
        unsigned type=*(uint8_t *)(target_address+0x5c+enemy_skill*0x48);
        if(type==1)defense+=*(uint16_t *)(target_address+0x28);
        else if(type==2)defense+=*(uint16_t *)(target_address+0x2a);
        defense&=0xffff;
    }
    int physical=roll_player_attack(attacker_address,0x60);
    int spirit=roll_player_attack(attacker_address,0x64);
    int skill=roll_player_attack(attacker_address,0x68);
    int attack=physical;
    unsigned selected=*(uint8_t *)(attacker_address+0x81);
    if(attack_kind==1 && selected<4) {
        unsigned type=*(uint8_t *)(attacker_address+0x210+selected*0x48);
        if(type==1)attack=spirit;
        else if(type==2)attack=skill;
    }
    int roll=integer_absolute((int)runtime_random()%100);
    if(roll<(unsigned char)g_actors_record_field_83)return bounded_player_damage(attack);
    int damage=attack-defense;
    roll=integer_absolute((int)runtime_random()%100);
    if(roll<(unsigned char)g_actors_record_field_84)damage*=2;
    return bounded_player_damage(damage);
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
