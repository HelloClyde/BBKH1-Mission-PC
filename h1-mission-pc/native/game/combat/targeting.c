#include "game/combat/targeting.h"
#include "compat/data_layout.h"
#include "game/world/rendering.h"
#include "game/world/movement.h"
#include "game/world/map_loading.h"
#include "game/world/presentation.h"
#include "platform/bitmap.h"
#include "platform/runtime.h"
#include "platform/actor_animation.h"
#include <stdlib.h>
#include <limits.h>

typedef struct MeleeTile {
    int column;
    int row;
} MeleeTile;

/** 复用原版的朝向/奇偶行偏移，但逐格检查边界，避免扁平索引跨行绕到地图另一端。 */
static int melee_front_tiles(unsigned actor, unsigned facing, MeleeTile tiles[3])
{
    if (actor >= 5 || facing >= 8 || !g_map_tiles)
        return 0;
    int columns = FIELD2(g_map_dimensions_word, 2), rows = g_map_rows;
    if (columns < 2 || !rows)
        return 0;
    uint16_t column, row;
    map_world_to_tile((&g_actors_world_x)[actor * 0x3ec],
                      (&g_actors_world_y)[actor * 0x3ec], &column, &row);
    union {
        int words[2];
        int16_t offsets[4];
    } offset;
    world_find_entity_at_tile(offset.words, (uint8_t)facing, (short)row);
    int center_column = (int16_t)column + offset.offsets[0];
    int center_row = (int16_t)row + offset.offsets[1];
    for (int index = 0; index < 3; ++index) {
        int delta = index ? offset.offsets[index + 1] : 0;
        int row_delta = !index ? 0 : facing == 0 ? -1 : facing == 4 ? 1 :
                        (facing == 2 || facing == 6) ? (index == 1 ? -1 : 1) : 0;
        tiles[index] = (MeleeTile){center_column + delta - row_delta * columns,
                                  center_row + row_delta};
    }
    for (int index = 0; index < 3; ++index) {
        if (tiles[index].column < 0 || tiles[index].column >= columns ||
            tiles[index].row < 0 || tiles[index].row >= rows)
            tiles[index] = (MeleeTile){-1, -1};
    }
    return 1;
}

/** 仅在原版三格范围内选择；保留正前方优先，再按实际距离选择同格的活目标。 */
uint32_t combat_pick_melee_target(unsigned actor, unsigned facing)
{
    MeleeTile tiles[3];
    if (!melee_front_tiles(actor, facing, tiles))
        return 0xffff;
    int actor_x = (int16_t)(&g_actors_world_x)[actor * 0x3ec];
    int actor_y = (int16_t)(&g_actors_world_y)[actor * 0x3ec];
    for (unsigned tile = 0; tile < 3; ++tile) {
        if (tiles[tile].column < 0)
            continue;
        unsigned best = 0xffff;
        uint64_t best_distance = UINT64_MAX;
        for (unsigned enemy = 0; enemy < 50; ++enemy) {
            if (!(&g_enemies_id)[enemy * 0xd4] || !(&g_enemies_health)[enemy * 0xd4])
                continue;
            int enemy_x = (int16_t)(&g_enemies_world_x)[enemy * 0xd4];
            int enemy_y = (int16_t)(&g_enemies_world_y)[enemy * 0xd4];
            uint16_t column, row;
            map_world_to_tile(enemy_x, enemy_y, &column, &row);
            if ((int16_t)column != tiles[tile].column || (int16_t)row != tiles[tile].row)
                continue;
            int64_t delta_x = enemy_x - actor_x, delta_y = enemy_y - actor_y;
            uint64_t distance = delta_x * delta_x + 4 * delta_y * delta_y;
            if (distance < best_distance) {
                best_distance = distance;
                best = enemy;
            }
        }
        if (best != 0xffff)
            return best;
    }
    return 0xffff;
}

/** 接近后重新面向目标的实际格子，防止路径最后一步的朝向让自动攻击一直挥空。 */
int combat_face_melee_target(unsigned actor, unsigned enemy)
{
    if (actor >= 5 || enemy >= 50 || !(&g_enemies_id)[enemy * 0xd4] ||
        !(&g_enemies_health)[enemy * 0xd4])
        return 0;
    uint16_t column, row;
    map_world_to_tile((&g_enemies_world_x)[enemy * 0xd4],
                      (&g_enemies_world_y)[enemy * 0xd4], &column, &row);
    unsigned current = (&g_actors_facing)[actor * 0x7d8] % 8, best = 8, best_score = UINT_MAX;
    for (unsigned direction = 0; direction < 8; ++direction) {
        MeleeTile tiles[3];
        if (!melee_front_tiles(actor, direction, tiles))
            continue;
        for (unsigned tile = 0; tile < 3; ++tile) {
            if (tiles[tile].column != (int16_t)column || tiles[tile].row != (int16_t)row)
                continue;
            unsigned turn = abs((int)direction - (int)current);
            if (turn > 4)
                turn = 8 - turn;
            unsigned score = tile * 16 + turn;
            if (score < best_score) {
                best_score = score;
                best = direction;
            }
        }
    }
    if (best == 8)
        return 0;
    (&g_actors_facing)[actor * 0x7d8] = (uint8_t)best;
    (&g_actors_record_field_91)[actor * 0x7d8] = 1;
    return 1;
}

/** 当前图格已由游戏正常绘制/解码；透明留白使用同一原图或高清 alpha 检测。 */
static int enemy_sprite_contains(const uint16_t *descriptor, unsigned frame, int x, int y)
{
    unsigned resource = descriptor[4];
    if (!resource || resource > 15000 || !(&g_image_is_decoded)[resource])
        return -1;
    uint32_t image = *(uint32_t *)(&g_decoded_images + resource * 12);
    return sdl_bitmap_frame_hit(&g_sdl_runtime, image, frame, descriptor[2], descriptor[3], x, y);
}

/** 用实际绘制锚点对齐点击区域；重叠时优先脚点更靠前的可见活怪。 */
int combat_pick_enemy_sprite(int world_x, int world_y)
{
    int best = -1, best_depth = INT_MIN;
    for (unsigned enemy = 0; enemy < 50; ++enemy) {
        if (!(&g_enemies_id)[enemy * 0xd4] || !(&g_enemies_health)[enemy * 0xd4])
            continue;
        const uint8_t *record = (const uint8_t *)&g_enemies_id + enemy * 0x1a8;
        int enemy_x = (int16_t)(&g_enemies_world_x)[enemy * 0xd4];
        int enemy_y = (int16_t)(&g_enemies_world_y)[enemy * 0xd4];
        world_presentation_enemy_position(enemy, &enemy_x, &enemy_y);
        const uint16_t *descriptor =
            (const uint16_t *)(uintptr_t)entity_descriptor_get(*(int16_t *)(record + 0x44));
        int hit = 0;
        if (descriptor && descriptor[2] > 0 && descriptor[2] <= 4096 &&
            descriptor[3] > 0 && descriptor[3] <= 4096) {
            int left = enemy_x - 16 - (int16_t)descriptor[0];
            int top = enemy_y - 8 - (int16_t)descriptor[1];
            if (world_x < left || world_y < top || world_x >= left + descriptor[2] ||
                world_y >= top + descriptor[3])
                continue;
            int frame = (int8_t)record[0x2d] + record[0x2c] * (record[0x37] == 3 ? 17 : 8);
            sdl_actor_animation_begin(&g_sdl_runtime, (uint32_t)(uintptr_t)(record + 0x2c), descriptor[4], (unsigned)frame);
            hit = enemy_sprite_contains(descriptor, (unsigned)frame, world_x - left, world_y - top) != 0;
            sdl_actor_animation_end(&g_sdl_runtime);
        } else {
            hit = world_x > enemy_x - 20 && world_x < enemy_x + 20 &&
                  world_y > enemy_y - 50 && world_y < enemy_y + 20;
        }
        if (hit && enemy_y > best_depth) {
            best = (int)enemy;
            best_depth = enemy_y;
        }
    }
    return best;
}
