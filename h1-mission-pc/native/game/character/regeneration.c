/** @file regeneration.c
 * character/regeneration：按职责组织的原生 C 实现。
 */
#include "game/character/regeneration.h"
#include "compat/data_layout.h"

/**
 * 按各角色恢复周期补充生命、法力与体力。
 */
uint32_t actors_update_regeneration(void)
{
    uint16_t regeneration_term;
    uint16_t regeneration_term_next;
    int regeneration_term_previous;
    uint32_t regeneration_index;
    uint32_t attribute_word;
    uint32_t regeneration_result;

    attribute_word = (uint32_t)g_frame_counter;
    regeneration_result = 0;
    regeneration_index = 0;
    do {
        if ((&g_actors_id)[regeneration_index * 0x3ec] != 0) {
            regeneration_term = (&g_actors_max_health)[regeneration_index * 0x3ec];
            regeneration_term_next = (&g_actors_health)[regeneration_index * 0x3ec];
            if (((uint32_t)regeneration_term != (uint32_t)regeneration_term_next) &&
                (regeneration_term_previous =
                     0x65 -
                     (uint32_t)(uint8_t)(&g_actors_record_field_7b)[regeneration_index * 0x7d8],
                 (uint8_t)(&g_actors_record_field_7b)[regeneration_index * 0x7d8] != 0)) {
                if (regeneration_term_previous == 0) {
                    trap(7);
                }
                if ((int)attribute_word % regeneration_term_previous < 2) {
                    if ((uint32_t)regeneration_term <
                        (uint32_t)regeneration_term_next +
                            (uint32_t)(uint8_t)(&g_actors_record_field_7a)[regeneration_index *
                                                                           0x7d8]) {
                        (&g_actors_health)[regeneration_index * 0x3ec] = regeneration_term;
                    } else {
                        (&g_actors_health)[regeneration_index * 0x3ec] =
                            (uint8_t)(&g_actors_record_field_7a)[regeneration_index * 0x7d8] +
                            regeneration_term_next;
                    }
                    regeneration_result = 1;
                }
            }
            regeneration_term = (&g_actors_max_spirit)[regeneration_index * 0x3ec];
            regeneration_term_next = (&g_actors_spirit)[regeneration_index * 0x3ec];
            if (((uint32_t)regeneration_term != (uint32_t)regeneration_term_next) &&
                (regeneration_term_previous =
                     0x65 -
                     (uint32_t)(uint8_t)(&g_actors_record_field_7d)[regeneration_index * 0x7d8],
                 (uint8_t)(&g_actors_record_field_7d)[regeneration_index * 0x7d8] != 0)) {
                if (regeneration_term_previous == 0) {
                    trap(7);
                }
                if ((int)attribute_word % regeneration_term_previous < 2) {
                    if ((uint32_t)regeneration_term <
                        (uint32_t)regeneration_term_next +
                            (uint32_t)(uint8_t)(&g_actors_record_field_7c)[regeneration_index *
                                                                           0x7d8]) {
                        (&g_actors_spirit)[regeneration_index * 0x3ec] = regeneration_term;
                    } else {
                        (&g_actors_spirit)[regeneration_index * 0x3ec] =
                            (uint8_t)(&g_actors_record_field_7c)[regeneration_index * 0x7d8] +
                            regeneration_term_next;
                    }
                    regeneration_result = 1;
                }
            }
            regeneration_term = (&g_actors_max_skill)[regeneration_index * 0x3ec];
            regeneration_term_next = (&g_actors_skill)[regeneration_index * 0x3ec];
            if (((uint32_t)regeneration_term != (uint32_t)regeneration_term_next) &&
                (regeneration_term_previous =
                     0x65 -
                     (uint32_t)(uint8_t)(&g_actors_record_field_7f)[regeneration_index * 0x7d8],
                 (uint8_t)(&g_actors_record_field_7f)[regeneration_index * 0x7d8] != 0)) {
                if (regeneration_term_previous == 0) {
                    trap(7);
                }
                if ((int)attribute_word % regeneration_term_previous < 2) {
                    if ((uint32_t)regeneration_term <
                        (uint32_t)regeneration_term_next +
                            (uint32_t)(uint8_t)(&g_actors_record_field_7e)[regeneration_index *
                                                                           0x7d8]) {
                        (&g_actors_skill)[regeneration_index * 0x3ec] = regeneration_term;
                    } else {
                        (&g_actors_skill)[regeneration_index * 0x3ec] =
                            (uint8_t)(&g_actors_record_field_7e)[regeneration_index * 0x7d8] +
                            regeneration_term_next;
                    }
                    regeneration_result = 1;
                }
            }
        }
        regeneration_index = regeneration_index + 1 & 0xff;
    } while (regeneration_index < 5);
    return regeneration_result;
}
