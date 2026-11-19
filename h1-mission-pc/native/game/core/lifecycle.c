/** @file lifecycle.c
 * core/lifecycle：按职责组织的原生 C 实现。
 */
#include "game/core/lifecycle.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"
#include "game/core/configuration.h"
#include "game/core/session.h"
#include "game/resources/archive.h"
#include "game/resources/images.h"
#include "runtime/strings.h"
#include "game/script/execution.h"
#include "game/ui/title.h"
#include "game/world/map_loading.h"
#include "game/world/render_order.h"

static uint32_t game_session_initialize(void);
static uint32_t game_state_reset(void);
static uint32_t game_clock_initialize(void);
static uint32_t game_session_shutdown(void);
static uint32_t game_initialize(void);
static uint32_t game_run(void);
static char game_session_loop(void);

/**
 * 查询文件系统容量，判断是否至少能保存一个存档。
 */
uint32_t game_has_save_space(void)
{
    struct FilesystemCapacity {
        uint32_t total_units;
        uint32_t free_units;
        uint32_t sectors_per_unit;
        uint32_t bytes_per_sector;
    } capacity;
    uint32_t result = h1_files->filesystem_capacity(0, (uint32_t)(uintptr_t)&capacity);
    if (result == UINT32_MAX)
        return 0;
    /* 与原 32 位容量乘法保持一致。最少预留 512 KiB。 */
    uint32_t available_bytes =
        capacity.free_units * capacity.sectors_per_unit * capacity.bytes_per_sector;
    return available_bytes >= 0x80000;
}

/**
 * 初始化计时、用户配置和本轮游戏状态。
 */
static uint32_t game_session_initialize(void)
{
    uint32_t lifecycle_value;
    uint32_t lifecycle_value_next;
    uint32_t lifecycle_result;

    lifecycle_value = game_clock_initialize();
    lifecycle_result = 0;
    if ((lifecycle_value & 1) != 0) {
        lifecycle_value_next = settings_load_default_path();
        lifecycle_value_next = lifecycle_value & 1 & lifecycle_value_next;
        lifecycle_result = 0;
        if (lifecycle_value_next != 0) {
            lifecycle_result = game_state_reset();
            lifecycle_result = lifecycle_value_next & lifecycle_result;
        }
    }
    return lifecycle_result;
}

/**
 * 重置角色、资源、脚本和画布状态，打开游戏数据文件。
 * 修改状态：g_persistence_savegame_state, g_selected_resource, g_quick_health_amount,
 * g_scene_script_flag。
 */
static uint32_t game_state_reset(void)
{
    uint32_t entry_index;
    uint32_t lifecycle_result;

    g_scenario_script_id = 100;
    g_core_session_state_next = 1;
    g_persistence_savegame_state_2 = 1;
    g_persistence_savegame_state_candidate = 1;
    g_items_equipment_state = 1;
    g_script_error = 0;
    g_selected_resource = 0;
    g_persistence_savegame_state = 0;
    g_ui_character_state_part = 0;
    g_archive_index_file = 0;
    g_archive_data_file = 0;
    g_scenario_script_data = 0;
    g_common_script_data = 0;
    g_scenario_script_cursor = 0;
    g_common_script_cursor = 0;
    g_scenario_script_running = 0;
    g_common_script_running = 0;
    g_persistence_savegame_state_4 = 0;
    g_map_redraw_required = 0;
    g_active_actor_slot = 0;
    g_persistence_savegame_state_previous = 0;
    g_scene_script_flag = 0;
    g_core_lifecycle_state_previous = 0;
    g_persistence_savegame_state_3 = 0;
    g_persistence_savegame_state_scaled = 0;
    g_ui_quests_state = 0;
    g_world_player_target_state = 0;
    g_camera_x = 0;
    g_camera_y = 0;
    g_previous_camera_x = 0;
    g_previous_camera_y = 0;
    g_world_rendering_state = 0;
    g_world_rendering_state_next = 0;
    g_world_map_loading_state_previous = 0;
    g_frame_counter = 1;
    g_script_opcodes_world_state = 0;
    g_persistence_savegame_state_remaining = 0;
    g_script_opcodes_world_state_next = 0;
    g_script_mode = 0;
    g_persistence_savegame_state_part = 0;
    g_persistence_savegame_state_saved = 0;
    g_loot_notification_page = 0;
    g_loot_notification_count = 0;
    g_world_map_loading_state = 0;
    bytes_fill(&g_image_is_decoded, '\0', 15000);
    bytes_fill(&g_decoded_images, '\0', 180000);
    bytes_fill((uint8_t *)&g_actors_id, '\0', 0x2738);
    bytes_fill((uint8_t *)&g_enemies_id, '\0', 0x52d0);
    bytes_fill((uint8_t *)&g_npcs_id, '\0', 0x730);
    bytes_fill(&g_combat_enemies_state_previous, '\0', 200);
    bytes_fill((uint8_t *)&g_item_extra_records, '\0', 800);
    bytes_fill(&g_persistence_savegame_state_17, '\0', 100);
    bytes_fill((uint8_t *)&g_core_lifecycle_state_part, '\0', 0x30);
    bytes_fill((uint8_t *)&g_world_map_loading_state_2, '\0', 0x1900);
    bytes_fill((uint8_t *)&g_quick_health_item, '\0', 6);
    bytes_fill((uint8_t *)&g_ui_quests_state_candidate, '\0', 0x280);
    bytes_fill((uint8_t *)&g_ui_quests_state_next, '\0', 0x4b0);
    bytes_fill(&g_ui_story_state_next, '\0', 800);
    bytes_fill((uint8_t *)&g_skills_learning_state_limit, '\0', 10);
    bytes_fill(&g_skills_casting_state, '\0', 12000);
    bytes_fill((uint8_t *)&g_loot_quantities, '\0', 0x50);
    bytes_fill((uint8_t *)&g_shared_item_containers, '\0', 0x38e);
    bytes_fill((uint8_t *)&g_core_lifecycle_state_6, '\0', 0x32);
    bytes_fill((uint8_t *)&g_core_lifecycle_state_8, '\0', 0x28);
    bytes_fill((uint8_t *)&g_core_lifecycle_state_saved, '\0', 0x27);
    bytes_fill((uint8_t *)&g_resource_buffers, '\0', 15000);
    bytes_fill(&g_world_pathfinding_state_remaining, '\0', 0x2714);
    bytes_fill(&g_world_pathfinding_state, '\0', 0x2714);
    g_story_flag_bits = (uint8_t *)0x0;
    entry_index = script_flags_allocate();
    lifecycle_result = 0;
    if (entry_index != 0) {
        bytes_fill(g_story_flag_bits, '\0', 400);
        (*h1_gui->text_foreground_set)(0x15f9fc, 0);
        (*h1_gui->text_background_set)(0, 0);
        (*h1_gui->font_select)(0, 0);
        g_map_canvas = (*h1_gui->canvas_create)();
        (*h1_gui->text_foreground_set)(0x15f9fc, g_map_canvas);
        (*h1_gui->text_background_set)(0, g_map_canvas);
        (*h1_gui->font_select)(0, g_map_canvas);
        g_scene_canvas = (*h1_gui->canvas_create)();
        (*h1_gui->text_foreground_set)(0x15f9fc, g_scene_canvas);
        (*h1_gui->text_background_set)(0, g_scene_canvas);
        (*h1_gui->font_select)(0, g_scene_canvas);
        if ((g_map_canvas == 0) || (g_scene_canvas == 0)) {
            g_script_error = 0x12;
            lifecycle_result = 0;
        } else {
            (*h1_gui->canvas_clear)(g_map_canvas);
            (*h1_gui->canvas_clear)(g_scene_canvas);
            entry_index = resource_index_open(0x83c6a6e0);
            lifecycle_result = 0;
            if (entry_index != 0) {
                entry_index = resource_data_open(0x83c6a708);
                lifecycle_result = 0;
                if (entry_index != 0) {
                    if (g_actors_record_field_34 == '\0') {
                        entry_index = 5;
                    } else {
                        entry_index = 0x24;
                    }
                    script_run_resource(99, '\x01', entry_index);
                    g_background_resource = g_selected_resource;
                    script_run_resource(99, '\x01', 6);
                    g_ui_character_state_limit = g_selected_resource;
                    script_run_resource(99, '\x01', 7);
                    g_ui_character_state_candidate = g_selected_resource;
                    script_run_resource(99, '\x01', 0x19);
                    g_ui_character_state = g_selected_resource;
                    script_run_resource(99, '\x01', 8);
                    g_ui_character_state_saved = g_selected_resource;
                    script_run_resource(99, '\x01', 10);
                    g_core_lifecycle_state_candidate = g_selected_resource;
                    script_run_resource(99, '\x01', 0x1a);
                    g_core_lifecycle_state_limit = g_selected_resource;
                    script_run_resource(99, '\x01', 0x39);
                    g_ui_character_state_previous = g_selected_resource;
                    script_run_resource(99, '\x01', 0x10);
                    g_ui_character_state_next = g_selected_resource;
                    script_run_resource(99, '\x01', 0x29);
                    g_ui_character_state_scaled = g_selected_resource;
                    script_run_resource(99, '\x01', 0x14);
                    g_ui_dialogs_state = g_selected_resource;
                    g_quick_health_amount = 0;
                    g_quick_skill_amount = 0;
                    lifecycle_result = 1;
                }
            }
        }
    }
    return lifecycle_result;
}

/**
 * 读取屏幕与系统计时参数，安装游戏定时事件。
 * 修改状态：g_ui_inventory_state, g_core_lifecycle_state_scaled, g_core_lifecycle_state_converted,
 * g_core_lifecycle_state_remaining。
 */
static uint32_t game_clock_initialize(void)
{
    /* 共用存储保持原输出记录的重叠字段与字节偏移。 */
    union {
        _Alignas(16) uint8_t storage[40];
        struct __attribute__((packed)) {
            uint16_t screen_rectangles[8];
        };
    } locals;
    _Static_assert(offsetof(__typeof__(locals), screen_rectangles) == 0, "local record offset");

    (*h1_gui->timer_start)(1, 0x1e);
    (*h1_gui->screen_bounds)((uint32_t)locals.screen_rectangles);
    (*h1_gui->random_seed)((uint32_t)locals.screen_rectangles[0]);
    g_core_lifecycle_state_scaled = 0x2b11;
    g_ui_inventory_state = 3;
    g_core_lifecycle_state_remaining = 0x1000;
    g_core_lifecycle_state_converted = 1;
    bytes_fill((uint8_t *)&g_core_lifecycle_state_2, '\0', 0x24);
    bytes_fill((uint8_t *)&g_core_lifecycle_state_7, '\0', 0x24);
    bytes_fill((uint8_t *)&g_core_lifecycle_state_3, '\0', 0xb4);
    bytes_fill((uint8_t *)&g_audio_playback_state_scaled, '\0', 80000);
    (*h1_system->audio_device_open)(0x83caa7e0);
    (*h1_system->audio_device_resume)();
    return 1;
}

/**
 * 停止声音和定时器，释放地图、画布及临时资源。
 * 修改状态：g_core_lifecycle_state_4, g_core_lifecycle_state_5。
 */
static uint32_t game_session_shutdown(void)
{
    uint32_t allocation;
    uint32_t lifecycle_index;

    lifecycle_index = 0;
    (*h1_system->audio_volume_set)((int)g_original_system_volume);
    audio_play_sample(0, (int *)0x0, 0, 0);
    audio_play_sample(1, (int *)0x0, 0, 0);
    audio_play_sample(2, (int *)0x0, 0, 0);
    audio_play_sample(3, (int *)0x0, 0, 0);
    audio_play_sample(4, (int *)0x0, 0, 0);
    audio_play_sample(5, (int *)0x0, 0, 0);
    audio_play_sample(6, (int *)0x0, 0, 0);
    audio_play_sample(7, (int *)0x0, 0, 0);
    (*h1_system->audio_device_pause)();
    (*h1_system->audio_device_close)();
    audio_release_sample_buffers();
    (*h1_system->audio_volume_set)((int)g_original_system_volume);
    (*h1_gui->timer_stop)(1);
    map_release();
    world_release_entity_cache();
    resource_release_all();
    render_order_shutdown();
    script_flags_release();
    do {
        allocation = (&g_item_extra_records)[lifecycle_index];
        if (allocation != 0) {
            (*h1_gui->heap_release)(allocation);
            (&g_item_extra_records)[lifecycle_index] = 0;
        }
        lifecycle_index = lifecycle_index + 1 & 0xffff;
    } while (lifecycle_index < 800);
    if (g_core_lifecycle_state_5 != 0) {
        (*h1_gui->heap_release)(g_core_lifecycle_state_5);
        g_core_lifecycle_state_5 = 0;
    }
    if (g_core_lifecycle_state_4 != 0) {
        (*h1_gui->heap_release)(g_core_lifecycle_state_4);
        g_core_lifecycle_state_4 = 0;
    }
    if (g_core_lifecycle_state != 0) {
        (*h1_gui->canvas_release)(g_core_lifecycle_state);
    }
    image_release_decoded_frames();
    if (g_map_canvas != 0) {
        (*h1_gui->canvas_release)(g_map_canvas);
    }
    if (g_scene_canvas != 0) {
        (*h1_gui->canvas_release)(g_scene_canvas);
    }
    resource_index_close();
    resource_data_close();
    return 1;
}

/**
 * 设置退出标志，让主流程返回宿主。
 * 修改状态：g_script_error。
 */
uint32_t game_request_exit(void)
{
    g_script_error = 0xfe;
    return 1;
}

/**
 * 初始化平台接口后进入游戏主流程。
 */
uint32_t game_entry(void)
{
    uint32_t exit_status;

    game_initialize();
    exit_status = game_run();
    return exit_status;
}

/**
 * 清空游戏状态并绑定宿主提供的接口表。
 * 修改状态：g_reserved_api。
 */
static uint32_t game_initialize(void)
{
    H1ResourceApi **state_cursor;
    uint32_t log_result;

    state_cursor = &h1_resources;
    do {
        *(uint8_t *)state_cursor = 0;
        state_cursor = (H1ResourceApi **)((int)state_cursor + 1);
    } while (state_cursor != (H1ResourceApi **)&g_core_lifecycle_state_9);
    h1_gui = loader_gui_api;
    h1_files = loader_file_api;
    g_reserved_api = loader_reserved_api;
    h1_system = loader_system_api;
    h1_resources = loader_resource_api;
    (*loader_resource_api->diagnostic_log)(0x83c6a2d0, 0x83c00000);
    (*h1_resources->diagnostic_log)(0x83c6a2ec, (uint32_t)h1_gui);
    (*h1_resources->diagnostic_log)(0x83c6a30c, (uint32_t)h1_files);
    (*h1_resources->diagnostic_log)(0x83c6a32c, (uint32_t)h1_system);
    (*h1_resources->diagnostic_log)(0x83c6a350, g_reserved_api);
    log_result = (*h1_resources->diagnostic_log)(0x83c6a374, (uint32_t)h1_resources);
    return log_result;
}

/**
 * 检查运行环境，创建应用会话并进入主循环。
 */
static uint32_t game_run(void)
{
    uint32_t operation_status;

    operation_status = (*h1_gui->application_ready)();
    if (operation_status != 0) {
        operation_status = game_has_save_space();
        if (operation_status == 0) {
            operation_status = (*h1_gui->message_box_extended)(0, 0x83c6a894, 0x83c6a8b4, 0);
            return operation_status;
        }
        operation_status = (*h1_gui->application_enable)(1);
        if (operation_status != 0) {
            operation_status = (*h1_gui->application_register)(0x83c6a8c0, 1);
            if (operation_status == 0) {
                return 0;
            }
            operation_status = (*h1_gui->session_begin)();
            if (operation_status != 0) {
                game_session_loop();
                (*h1_gui->application_unregister)(0x83c6a8c0, 1);
                operation_status = (*h1_gui->session_end)();
                return operation_status;
            }
        }
    }
    return 0;
}

/**
 * 在标题菜单与地图会话间切换，退出时释放本轮资源。
 */
static char game_session_loop(void)
{
    char lifecycle_flag;
    uint32_t lifecycle_value;
    uint32_t inherited_result;

    do {
        lifecycle_value = game_session_initialize();
        if ((lifecycle_value == 0) || (g_script_error != '\0')) {
            game_session_shutdown();
            return g_script_error;
        }
        do {
            lifecycle_value = title_menu_run();
            if (lifecycle_value == 0xfe) {
                game_session_shutdown();
                return -2;
            }
            if ((lifecycle_value == 1) || (lifecycle_flag = world_session_run(),
                                           CONCAT31(inherited_result, lifecycle_flag) == 0xfe)) {
                game_session_shutdown();
                break;
            }
        } while (g_script_error == '\0');
    } while (true);
}
