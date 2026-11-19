#ifndef MISSION_ACTOR_RECORD_H
#define MISSION_ACTOR_RECORD_H
#include <stdint.h>
#include <stddef.h>

/** 原存档中的角色记录。保留字段表示尚未确认用途的字节，不改变磁盘布局。 */
typedef struct __attribute__((packed)) ActorRecord {
    uint16_t id;
    uint8_t reserved_02[2];
    uint32_t gold;
    uint16_t equipped_item_ids[10];
    uint16_t physique;
    uint16_t agility;
    uint8_t reserved_20[2];
    uint16_t spirit_points;
    uint16_t skill_points;
    uint8_t reserved_26[0x12];
    uint16_t level;
    uint8_t reserved_3a[2];
    uint32_t experience;
    uint32_t level_experience;
    uint8_t reserved_44[4];
    uint32_t next_level_experience;
    uint16_t hit_rating;
    uint16_t agility_rating;
    uint16_t movement_rate;
    uint16_t defense;
    uint16_t spirit_defense;
    uint16_t skill_defense;
    uint16_t evasion_rating;
    uint16_t health;
    uint16_t spirit;
    uint16_t skill;
    uint16_t attack_min;
    uint16_t attack_max;
    uint16_t spirit_attack_min;
    uint16_t spirit_attack_max;
    uint16_t skill_attack_min;
    uint16_t skill_attack_max;
    uint16_t max_health;
    uint16_t max_spirit;
    uint16_t max_skill;
    uint16_t attribute_points;
    uint8_t reserved_74[2];
    uint16_t learning_points;
    uint8_t reserved_78[9];
    uint8_t selected_equipment_slot;
    uint8_t reserved_82[0x2c];
    uint16_t world_x;
    uint16_t world_y;
    uint16_t sprite_id;
    uint8_t reserved_b4[0x724];
} ActorRecord;

_Static_assert(sizeof(ActorRecord) == 0x7d8, "actor save record size");
_Static_assert(offsetof(ActorRecord, physique) == 0x1c, "actor physique offset");
_Static_assert(offsetof(ActorRecord, spirit_points) == 0x22, "actor spirit offset");
_Static_assert(offsetof(ActorRecord, attack_min) == 0x60, "actor attack offset");
_Static_assert(offsetof(ActorRecord, selected_equipment_slot) == 0x81, "actor equipment offset");
_Static_assert(offsetof(ActorRecord, world_x) == 0xae, "actor position offset");

/** 将角色记录地址转为带字段名的存档视图；调用方负责提供有效角色地址。 */
static inline ActorRecord *actor_record(uint32_t actor_address)
{
    return (ActorRecord *)(uintptr_t)actor_address;
}
#endif
