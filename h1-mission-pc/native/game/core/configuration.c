/** @file configuration.c
 * core/configuration：按职责组织的原生 C 实现。
 */
#include "game/core/configuration.h"
#include "game/core/control_bindings.h"
#include "compat/data_layout.h"
#include "game/audio/playback.h"

static uint32_t settings_load_or_create(uint32_t config_path);
static uint32_t settings_read_audio(uint32_t file_handle);
static uint32_t settings_read_display(uint32_t file_handle);
static uint32_t settings_read_controls(uint32_t file_handle);

/**
 * 从游戏约定路径加载用户配置。
 */
uint32_t settings_load_default_path(void)
{
    settings_load_or_create(0x83c6a948);
    return 1;
}

/**
 * 读取配置文件；文件不存在时写入默认值再加载。
 */
static uint32_t settings_load_or_create(uint32_t config_path)
{
    uint32_t config_file;

    config_file = (*h1_gui->file_open)(config_path, 0x83c6a72c);
    if (config_file == 0) {
        config_file = (*h1_gui->file_open)(config_path, 0x83c6a730);
        if (config_file == 0) {
            return 0;
        }
        (*h1_gui->file_write)(0x83c6b7c0, 4, 1, config_file);
        (*h1_gui->file_write)(0x83c6b7c4, 1, 1, config_file);
        (*h1_gui->file_write)(0x83c6a734, 1, 1, config_file);
        (*h1_gui->file_write)(0x83c6b7c8, 4, 1, config_file);
        (*h1_gui->file_write)(0x83c6a734, 1, 1, config_file);
        (*h1_gui->file_write)(0x83c6b7cc, 2, 0x11, config_file);
        (*h1_gui->file_write)(0x83c6a734, 1, 1, config_file);
        (*h1_gui->file_close)(config_file);
        config_file = (*h1_gui->file_open)(config_path, 0x83c6a72c);
    }
    settings_read_audio(config_file);
    settings_read_display(config_file);
    settings_read_controls(config_file);
    (*h1_gui->file_close)(config_file);
    return 1;
}

/**
 * 读取音量和声音开关，并同步宿主音量。
 * @param file_handle 宿主文件接口返回的文件句柄。
 * 修改状态：g_original_system_volume。
 */
static uint32_t settings_read_audio(uint32_t file_handle)
{
    uint32_t volume;

    volume = (*h1_system->audio_volume_get)();
    g_original_system_volume = (uint16_t)volume;
    (*h1_gui->file_seek)(file_handle, 0, 0);
    (*h1_gui->file_read)(0x83c793e4, 4, 1, file_handle);
    (*h1_gui->file_read)(0x83c79428, 1, 1, file_handle);
    volume = 0;
    if (g_audio_enabled != 0) {
        volume = (uint32_t)g_audio_volume;
    }
    audio_apply_volume(volume);
    return 1;
}

/**
 * 读取显示配置字段。
 * @param file_handle 宿主文件接口返回的文件句柄。
 */
static uint32_t settings_read_display(uint32_t file_handle)
{
    (*h1_gui->file_seek)(file_handle, 6, 0);
    (*h1_gui->file_read)(0x83c79498, 4, 1, file_handle);
    return 1;
}

/**
 * 在十七项键位表中检查指定键码是否尚未分配。
 */
uint32_t settings_key_is_unassigned(int key_bindings, short key_code)
{
    int binding_offset;
    uint32_t binding_index;

    binding_index = 0;
    do {
        binding_offset = binding_index * 2;
        binding_index = binding_index + 1 & 0xff;
        if (*(short *)(binding_offset + key_bindings) == key_code) {
            return 0;
        }
    } while (binding_index < 0x11);
    return 1;
}

/**
 * 读取键位配置字段。
 * @param file_handle 宿主文件接口返回的文件句柄。
 */
static uint32_t settings_read_controls(uint32_t file_handle)
{
    (*h1_gui->file_seek)(file_handle, 0xb, 0);
    (*h1_gui->file_read)(0x83cc1030, 2, 0x11, file_handle);
    controls_upgrade_defaults((uint16_t *)&g_core_session_state_saved);
    return 1;
}
