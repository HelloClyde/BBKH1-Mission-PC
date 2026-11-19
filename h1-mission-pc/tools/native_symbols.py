"""Reviewed source names used when organizing the recovered native backend.

Addresses are provenance keys, not runtime dispatch keys. The normal C build
does not import this file or regenerate hand-maintained modules.
"""

FUNCTIONS = {}


def symbols(module, records):
    for record in records.strip().splitlines():
        key, name, summary, *parameters = record.split('|')
        old = 'game_83c' + key if len(key) == 5 else key
        FUNCTIONS[old] = dict(module=module, name=name, summary=summary,
                              parameters=parameters[0].split(',') if parameters else [])


symbols('core/lifecycle', '''
game_entry|game_entry|初始化平台接口后进入游戏主流程。
game_initialize|game_initialize|清空游戏状态并绑定宿主提供的接口表。
game_run|game_run|检查运行环境，创建应用会话并进入主循环。
game_session_loop|game_session_loop|在标题菜单与地图会话间切换，退出时释放本轮资源。
16450|game_has_save_space|查询文件系统容量，判断是否至少能保存一个存档。
165a4|game_session_initialize|初始化计时、用户配置和本轮游戏状态。
165fc|game_state_reset|重置角色、资源、脚本和画布状态，打开游戏数据文件。
16cd0|game_clock_initialize|读取屏幕与系统计时参数，安装游戏定时事件。
16e00|game_session_shutdown|停止声音和定时器，释放地图、画布及临时资源。
178e0|game_request_exit|设置退出标志，让主流程返回宿主。
''')

symbols('core/configuration', '''
16dd8|settings_load_default_path|从游戏约定路径加载用户配置。
170b4|settings_load_or_create|读取配置文件；文件不存在时写入默认值再加载。|config_path
1c41c|settings_read_audio|读取音量和声音开关，并同步宿主音量。|file_handle
1c4dc|settings_read_display|读取显示配置字段。|file_handle
1c53c|settings_apply_defaults|将游戏配置字段恢复为默认值。
1c57c|settings_read_controls|读取键位配置字段。|file_handle
''')

symbols('ui/title', '''
title_menu_run|title_menu_run|播放标题音乐，处理新游戏、读档、设置和退出选项。
173c0|title_menu_select|绘制标题菜单并返回用户选择的菜单项。
17834|title_start_new_game|加载新游戏入口脚本并执行角色创建流程。
17878|title_load_saved_game|选择存档槽并恢复选中存档。
''')

symbols('ui/settings', '''
1ad88|settings_dialog_run|处理声音、显示及控制设置页面，并保存用户配置。
''')

symbols('core/session', '''
178f4|world_session_run|处理地图事件，更新游戏状态并提交场景画面。
17aac|world_session_update|推进角色、怪物、技能和地图实体的逐帧逻辑。
17bd8|world_session_update_music|根据当前场景状态选择并更新背景音乐。
17d94|world_session_handle_event|分派菜单、角色面板、物品面板及场景输入。|event_type,event_code,event_position
18300|world_session_handle_pointer|把场景中的触屏位置转换为角色移动或交互目标。|event_type,event_code,event_position
186dc|world_session_handle_key|将游戏按键转换成场景操作事件。|event_type,event_code,event_position
187a8|world_open_system_action|执行系统菜单中的返回、设置和保存操作。|action
19220|world_interact_at_player|检测角色附近实体并执行交互脚本。
''')

symbols('ui/system_menu', '''
18844|system_menu_run|绘制系统菜单并处理选项选择。
358f4|exit_confirmation_run|显示是否离开游戏的确认窗口。
''')

symbols('ui/character_creation', '''
19288|character_creation_run|选择新角色外观并输入姓名，校验角色名称和存档冲突。|actor_address
19fd0|character_name_exists|检查指定角色名对应的存档是否已经存在。|character_name
''')

symbols('ui/save_slots', '''
1a054|save_slot_dialog_run|绘制存档槽列表，选择读取或删除的存档。
1a77c|save_slot_draw_summary|读取并绘制存档槽中的角色摘要。|slot_index,canvas
1a974|save_slot_exists|检查指定编号的存档文件是否存在。|slot_index
1a9d8|save_slot_read_actor|读取存档头部中的角色数据用于预览。|slot_index,actor_buffer
1ab24|save_slot_delete|确认后删除指定存档槽文件。|slot_index
1abcc|save_slot_read_summary|读取并解码存档中用于列表显示的摘要。|slot_index,summary_buffer
''')

symbols('persistence/savegame', '''
32fb0|savegame_write|序列化角色、地图、物品和脚本状态到已经打开的文件。|file_handle
33854|savegame_load|打开指定存档并恢复角色、场景及脚本状态。|save_path
33c6c|savegame_read_header|校验存档版本和签名，读取头部状态。|file_handle
33f6c|savegame_read_sections|按段读取并恢复存档中的变长数据。|file_handle
3469c|savegame_rebind_resources|根据恢复后的游戏状态重新绑定图片和声音资源。
348dc|savegame_encode_bytes|按原存档格式对字节流进行编码。|buffer,length
349c0|savegame_decode_bytes|按原存档格式还原字节流。|buffer,length
34aa4|savegame_save_current_slot|检查磁盘空间并将当前游戏保存到选定存档槽。
''')

symbols('resources/archive', '''
resource_load|resource_load|在缓存中定位资源，必要时分配并从数据文件读取。|resource_id
resource_allocate|resource_cache_allocate|为资源创建缓存节点和数据缓冲区。|resource_id,resource_size
resource_read|resource_archive_read|从数据文件读取资源头和主体。|resource_id,resource_buffer
resource_release|resource_release|释放指定资源的缓存节点。|resource_id
resources_release_all|resource_release_all|释放当前资源链表中的全部缓存。
1d718|resource_index_open|打开资源索引文件，缺失时显示原游戏的提示信息。|index_path
1d794|resource_index_close|关闭资源索引文件。
1d850|resource_data_open|打开资源数据文件，缺失时显示原游戏的提示信息。|data_path
1d8cc|resource_data_close|关闭资源数据文件。
1d918|resource_data_get|读取资源描述并返回缓存中的资源数据。|resource_id
''')

symbols('resources/images', '''
resource_draw|image_draw|加载图片资源并绘制指定源矩形。|resource_id,destination_x,destination_y,width,height,source_x,source_y,draw_flags,canvas
resource_draw_blended|image_draw_blended|加载图片资源并按原透明绘制规则合成。|resource_id,destination_x,destination_y,width,height,source_x,source_y,draw_flags,canvas
1c9b0|image_frame_draw|按资源帧描述绘制普通图片。|resource_id,destination_x,destination_y,frame_index,canvas
1ccc4|image_frame_draw_blended|按资源帧描述绘制透明图片。|resource_id,destination_x,destination_y,frame_index,canvas
1cfe0|image_frame_descriptor|读取图片帧的尺寸、偏移及资源描述。|resource_id,frame_index,descriptor
1de98|image_release_decoded_frames|释放已解码图片画布和相关描述缓存。
''')

symbols('resources/records', '''
1df28|item_definition_read|读取并复制物品定义到调用者提供的缓冲区。|item_definition,item_id
1dff4|item_definition_get|按物品编号返回定义记录。|item_id
1e098|item_record_extent|返回原物品记录约定的大小。
1e0b0|item_record_list_allocate|为物品记录链表分配并清空节点。|record_count
1e104|item_record_list_release|逐项释放物品记录链表。|record_list
1e210|item_record_chain_release|释放临时物品记录链上的全部节点。|record_chain
''')

symbols('audio/playback', '''
audio_play_sample|audio_play_sample|将声音资源描述交给宿主播放接口。|channel,sample_descriptor,loop,enabled
3b960|audio_update_world_effects|按场景中的声音事件更新音效通道。
3bf3c|audio_play_effect|按音效编号加载资源并选择播放通道。|effect_id
3c1cc|audio_read_sample_descriptor|读取声音资源的采样描述和数据位置。|resource_id,sample_descriptor
3c2ac|audio_read_sample_data|读取声音资源并准备指定长度的采样缓冲区。|resource_id,sample_descriptor
3c3a8|audio_play_music_resource|加载资源并播放背景音乐。|resource_id
3c4e0|audio_play_positional_effect|播放与场景实体或位置相关的音效。|effect_id,source_position
3c5f0|audio_release_sample_buffers|释放动态读取的声音缓冲区。
3c664|audio_apply_volume|将配置中的音量值应用到宿主音频接口。
''')

symbols('ui/dialogs', '''
11cf0|dialog_confirm_run|绘制确认窗口并返回用户选择。|message
12610|dialog_message_run|绘制消息窗口并等待用户确认。|message
12e04|text_measure_wrapped_lines|按窗口宽度计算换行后的文本尺寸。|text,width
12f20|text_draw_wrapped|在指定矩形内分行绘制文本。|left,top,right,bottom,text,align,canvas,transparent,line_spacing
131e8|dialog_text_panel_run|显示带滚动文本的通用内容面板。|text
13578|text_replace_tokens|替换脚本或对话文本中的格式占位内容。|text,substitutions
136ac|dialog_wait_confirmation|等待确认或取消输入，并处理截图快捷键。
13760|dialog_wait_key|等待一个有效按键或触屏事件。
1382c|dialog_wait_message_event|等待提示窗口的确认事件。
13910|dialog_notice_show|绘制短消息提示并播放提示音。|message
1560c|dialog_choice_run|绘制通用选项窗口，返回选中的条目。|choice_data
15ec4|dialog_wait_dismissal|等待关闭消息窗口的输入事件。
''')

symbols('ui/hud', '''
ui_draw_tooltip|hud_draw_location_label|绘制地名提示的背景和文字。|text,canvas
16088|hud_draw_number|使用数字资源绘制状态栏数值。|value,x,y,canvas
16224|hud_format_number|将数字转换为状态栏使用的显示文本。|value,text_buffer
16288|hud_update_status_values|更新状态栏中需要刷新的角色数值。
163bc|hud_apply_player_death|扣除死亡损失并更新玩家显示状态。
''')

symbols('core/events', '''
15cd8|event_clear|清空原游戏事件记录。|event
15d58|event_handle_common_shortcuts|处理通用事件中的截图等快捷操作。|event
15d9c|save_slot_format_path|根据槽位编号构造存档文件路径。|path_buffer,slot_index
15e74|script_read_u32_unaligned|按小端顺序读取未对齐的四字节整数。|source
15970|screenshot_capture|抓取当前画布并按原文件格式写出截图。
15bf8|game_abort_to_title|停止声音并释放当前游戏会话中的临时资源。
''')

symbols('character/progression', '''
00778|actor_try_level_up|检查经验阈值，提升等级并发放属性与技能点。|actor_address
07260|actor_award_scaled_experience|按原经验倍率增加经验并检查升级。|actor_address,experience
072a8|actor_award_experience|增加击杀奖励经验并处理升级。|actor_address,experience
0733c|actor_apply_death_penalty|扣除本级经验的一半作为死亡损失。|actor_address
0735c|actor_adjust_experience|按脚本要求调整角色经验并检查升级。|actor_address,experience
07460|actor_create_player|在指定角色槽创建玩家并初始化位置和基础属性。|actor_slot,spawn_resource,appearance_resource,spawn_state
075d4|actor_initialize_spawn_state|设置新角色的初始朝向、动作与场景标志。|actor_address,spawn_state
0760c|actor_initialize_appearance|读取并复制角色外观和动画定义。|actor_address,appearance_resource
07690|actor_initialize_progression|初始化等级、经验、属性点及战斗派生数值。|actor_address
0779c|actor_update_portrait_origin|根据当前角色图片尺寸计算头像和显示原点。
''')

symbols('character/stats', '''
001a0|actor_rebuild_weapon_attack|根据武器、属性和基础攻击重算攻击上下界。|actor_address
06774|actor_rebuild_derived_stats|重算角色攻击、防御、生命和法力等派生属性。|actor_address
06d10|actor_rebuild_base_attack|由基础力量计算攻击上下界。|actor_address
06d38|actor_rebuild_secondary_attack|根据武器和角色属性重算另一组攻击上下界。|actor_address
06eb8|actor_rebuild_accuracy|由属性和等级计算命中数值。|actor_address
06ee0|actor_rebuild_agility_value|将角色敏捷同步到对应派生字段。|actor_address
06eec|actor_reset_attack_rate|将基础攻击速率恢复为默认值。|actor_address
06ef8|actor_rebuild_base_defense|由角色基础属性计算防御基值。|actor_address
06f18|actor_rebuild_primary_defense|计入装备和属性后重算第一组防御。|actor_address,unused_value,equipment_bonus
06ff8|actor_rebuild_secondary_defense|计入装备和属性后重算第二组防御。|actor_address,unused_value,equipment_bonus
070d8|actor_rebuild_evasion|由角色属性计算闪避基值。|actor_address
070f8|actor_rebuild_max_health|根据角色属性和等级重算最大生命值。|actor_address
071a4|actor_rebuild_max_mana|根据角色属性和等级重算最大法力值。|actor_address
071cc|actor_rebuild_max_stamina|根据角色属性和等级重算最大体力值。|actor_address
071e8|combat_player_hit_chance|按玩家命中与目标闪避计算命中百分比。|actor_address,target_address
07224|combat_enemy_hit_chance|按敌方命中与玩家闪避计算命中百分比。|actor_address,target_address
''')

symbols('combat/damage', '''
00320|combat_roll_player_damage|抽取玩家攻击范围并应用防御、穿透和暴击概率。|attacker_address,target_address,attack_kind
005a8|combat_roll_enemy_damage|计算敌方攻击造成的伤害，并应用闪避和减伤。|defender_address,attacker_address,attack_kind
''')

symbols('character/equipment_bonuses', '''
0086c|item_rebuild_upgrade_bonuses|按物品类别分派强化后的属性重算。|item_id,item_address
00954|item_rebuild_dual_power_bonuses|重算第一类装备的两组主属性与附加数值。|item_address
009a0|item_rebuild_armor_bonuses|重算第二类装备的强化属性。|item_address
009e4|item_rebuild_light_gear_bonuses|重算第三类装备的强化属性。|item_address
00a20|item_rebuild_accessory_bonuses|重算第四类装备的强化属性。|item_address
00a5c|item_rebuild_weapon_bonuses|重算第五类武器装备的强化属性。|item_address
00aa8|item_rebuild_multi_stat_bonuses|重算同时影响多项数值的第六类装备。|item_address
00b1c|item_rebuild_secondary_weapon_bonuses|重算第七类装备的强化属性。|item_address
00b60|item_rebuild_small_gear_bonuses|重算第八类装备的强化属性。|item_address
00b94|item_rebuild_triple_power_bonuses|重算第九类装备的强化属性。|item_address
00bc8|item_rebuild_triple_power_accessory_bonuses|重算第十类装备的强化属性。|item_address
00bfc|item_copy_upgrade_tiers|把原始强化等级复制到当前计算字段。|item_address
013b0|actor_apply_equipment_bonuses|对指定装备槽增加或移除装备属性；特殊槽值表示全部槽。|actor_address,equipment_slot,add_bonus
015cc|actor_apply_first_equipment_bonus|增减第一个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
01f34|actor_apply_second_equipment_bonus|增减第二个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
0287c|actor_apply_third_equipment_bonus|增减第三个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
031c4|actor_apply_fourth_equipment_bonus|增减第四个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
03b0c|actor_apply_equipment_slot_weapon|增减第五个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
04454|actor_apply_sixth_equipment_bonus|增减第六个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
04964|actor_apply_seventh_equipment_bonus|增减第七个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
04e74|actor_apply_eighth_equipment_bonus|增减第八个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
05384|actor_apply_ninth_equipment_bonus|增减第九个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
05894|actor_apply_tenth_equipment_bonus|增减第十个装备槽的属性并重算角色派生数值。|actor_address,add_bonus
05da4|actor_apply_equipment_special_bonuses|增减装备中的特殊附加属性。|actor_address,bonus_kind,add_bonus
''')

symbols('script/execution', '''
37a80|actor_adjust_money|调整角色金钱并限制上界。|amount
37aac|actor_set_world_action|按角色编号设置动作状态并标记场景需要刷新。|actor_id,action
37b30|script_reserved_hook|保留原脚本接口中的空钩子；调用方不依赖返回值。
37b40|script_run_resource|校验 SCRIPT 资源头，定位入口并执行游戏脚本。|resource_id,entry_kind,entry_index
37c74|script_execute|按游戏脚本操作码执行剧情命令，直到停止或出现错误。|running,script_data,cursor
3b6a8|script_flags_allocate|为剧情标志位集合分配空间。
3b6f4|script_flags_release|释放剧情标志位集合。
3b738|script_start_scenario|读取场景脚本，校验头部并执行默认入口。|resource_id
3b808|script_restore_scenario|重新绑定存档对应的场景脚本，不立即执行。|resource_id
3b8b0|script_run_scenario_entry|从场景脚本入口表定位并执行指定入口。|entry_index
''')

symbols('script/opcodes_flow', '''
38220|script_op_switch_scenario|读取场景脚本编号，结束旧场景并执行新场景入口。|script_data,cursor
38374|script_op_enter_map|读取地图编号和初始坐标后切换地图。|script_data,cursor
38420|script_op_stop|清除脚本运行标志并跨过停止命令。|running,script_data,cursor
38434|script_op_branch_if_flag_set|标志位置位时跳转到指定脚本偏移。|script_data,cursor
384f0|script_op_set_flag|将指定剧情标志位置位。|script_data,cursor
38570|script_op_clear_flag|清除指定剧情标志位。|script_data,cursor
38efc|script_op_jump|读取脚本相对入口区的目标偏移并跳转。|script_data,cursor
38f64|script_op_confirm_branch|显示确认窗口，按用户选择执行不同分支。|script_data,cursor
39590|script_op_enable_scene_flag|启用脚本控制的场景标志。|cursor
395ac|script_op_disable_scene_flag|关闭脚本控制的场景标志。|cursor
395c4|script_op_reserved_noop|跨过原格式保留的单字节命令。|script_data,cursor
397c0|script_op_reserved_advance|跨过未产生游戏状态变更的保留命令。|cursor
39908|script_op_set_mode|读取并更新脚本模式字段。|script_data,cursor
399c0|script_op_skip_dword|消耗原格式保留的四字节参数。|script_data,cursor
39a60|script_op_branch_if_flag_clear|标志位未置位时跳转到指定脚本偏移。|script_data,cursor
''')

symbols('script/opcodes_world', '''
385f4|script_op_spawn_npc|读取名称、坐标、外观与行为参数后创建场景角色。|script_data,cursor
387d8|script_op_define_item_container|将脚本文本中的物品记录写入指定容器。|script_data,cursor
38988|script_op_select_resource|更新脚本选中的图片资源编号。|script_data,cursor
389d4|script_op_show_actor_dialog|读取角色和文本参数后显示场景对话。|script_data,cursor
38a6c|script_op_adjust_money|读取金钱变化值并应用到当前角色。|script_data,cursor
38ac0|script_op_move_actor|读取角色编号、动作与目标位置后执行移动。|script_data,cursor
38ba0|script_op_turn_actor|读取角色编号与朝向并更新场景显示。|script_data,cursor
38c0c|script_op_wait|读取等待参数并处理等待期间的宿主输入。|script_data,cursor
38c60|script_op_create_player|读取角色槽、外观和生成参数后创建玩家。|script_data,cursor
38d50|script_op_move_player|读取玩家动作和目标坐标并执行移动。|script_data,cursor
38e30|script_op_set_actor_action|读取角色编号并设置其动作。|script_data,cursor
38e9c|script_op_give_generated_item|生成指定物品记录并加入玩家物品容器。|script_data,cursor
3902c|script_op_define_small_table|解析脚本文本并写入十项剧情数据表。|script_data,cursor
39150|script_op_define_large_table|解析脚本文本并写入五十项剧情数据表。|script_data,cursor
39274|script_op_spawn_enemy|读取敌人资源、位置和巡逻范围后生成敌人。|script_data,cursor
39430|script_op_set_enemy_route|解析敌人标识和路线文本并设置行走路径。|script_data,cursor
395d4|script_op_remove_enemy|根据编号或资源匹配找到敌人并移除。|script_data,cursor
396a0|script_op_clear_enemies|移除当前场景中的全部敌人。|cursor
396c4|script_op_set_npc_visibility|按角色标识显示或隐藏 NPC。|script_data,cursor,visibility
3979c|script_op_clear_npcs|清空当前场景的 NPC 状态。|cursor
397d0|script_op_add_quest|读取任务编号并添加到角色任务记录。|script_data,cursor
39824|script_op_remove_quest|读取任务编号并从角色任务记录移除。|script_data,cursor
39878|script_op_learn_skill|读取角色槽和技能编号并执行学习。|script_data,cursor
39934|script_op_set_experience_target|更新当前角色的经验阈值和经验差值字段。|script_data,cursor
39a0c|script_op_apply_death_penalty|对指定角色执行死亡经验扣除。|script_data,cursor
39b1c|script_op_play_audio|解析声音资源与播放参数并提交音频描述。|script_data,cursor
39d2c|script_op_open_shop|读取商店参数后进入交易界面。|script_data,cursor
39d88|script_op_set_scene_control|读取脚本参数并更新场景控制字段。|script_data,cursor
39dd0|script_op_show_input_dialog|解析输入窗口的文本、选项和分支并等待用户输入。|script_data,cursor
3a20c|script_op_open_upgrade_dialog|进入装备强化界面。|script_data,cursor
3a23c|script_op_open_upgrade_variant|按另一种脚本入口打开装备强化界面。|script_data,cursor
3a26c|script_op_set_dialog_state|解析文本与数值并更新剧情对话状态。|script_data,cursor
3a324|script_op_open_dialog_choices|进入脚本定义的选择界面。|script_data,cursor
3a348|script_op_update_enemy_state|读取敌人参数并调整场景中的敌人状态。|script_data,cursor
3a434|script_op_reserved_callback|调用原脚本接口中的保留钩子。|script_data,cursor
3a458|script_op_remove_item|读取物品编号与数量并从容器移除。|script_data,cursor
3a4bc|script_op_set_actor_values|解析并写入脚本指定的角色字段。|script_data,cursor
3a5ac|script_op_adjust_actor_values|按脚本参数增减角色字段。|script_data,cursor
3a698|script_op_copy_actor_values|按脚本参数复制或比较角色字段。|script_data,cursor
3a790|script_op_open_storage|进入物品存储界面。|script_data,cursor
3a7c0|script_op_show_text_panel|读取文本后打开通用文本面板。|script_data,cursor
3a818|script_op_take_container_item|读取容器和物品参数并执行移除。|script_data,cursor
3a944|script_op_format_text_state|解析脚本文本并生成剧情显示数据。|script_data,cursor
3aa1c|script_op_load_image|读取图片编号与显示参数并准备资源。|script_data,cursor
3ac10|script_op_call_nested_script|读取新脚本数据并切换执行上下文。|running,script_data,cursor
3aeac|script_op_expand_text|读取文本与替换参数并生成字符串。|script_data,cursor
3afcc|script_op_update_progress|解析剧情进度参数并更新对应记录。|script_data,cursor
3b16c|script_op_randomized_branch|读取带随机条件的剧情参数并计算下一步状态。|script_data,cursor
3b520|script_op_confirm_exit|显示离开游戏的确认界面。|script_data,cursor
3b544|script_op_refresh_equipment_stats|刷新角色派生属性及装备特殊加成。|script_data,cursor
''')

symbols('ui/character', '''
0785c|character_draw_status_panel|绘制角色属性、装备图标及状态提示。|actor_address,canvas
080e4|character_dialog_run|处理角色属性、加点及装备状态窗口。|actor_address
07e84|actor_apply_consumable|根据物品定义和容器记录应用消耗品效果。|actor_address,item_id,container_kind
''')

symbols('character/regeneration', '''
09768|actors_update_regeneration|按各角色恢复周期补充生命、法力与体力。
''')

symbols('world/npcs', '''
09984|npc_choose_spawn_position|按场景障碍和活动范围为角色选择生成位置。|npc_address
09d58|npc_update_action|根据角色当前动作分派等待、移动和交互逻辑。|npc_slot
09fcc|npc_update_idle|处理角色等待时的朝向、目标和巡逻选择。|npc_slot
0a508|npc_update_path_movement|按寻路结果推进角色到目标位置。|npc_slot
0a70c|npc_update_target_movement|更新已有目标角色的移动状态。|npc_slot
0a8b4|npc_update_combat|推进 NPC 对应的战斗行为。|npc_slot
0a8d4|npc_spawn|解析角色描述并分配场景角色记录。|name,resource_id,action,x,y,direction,flags,appearance,script_id,interaction_id,range_x,range_y,actor_id
0abb0|npcs_update|遍历当前场景角色并推进各自动作。
0ad44|enemies_update|遍历当前场景敌人并推进各自动作。
0af54|npc_update_animation|推进单个角色的移动、朝向及动画帧。|npc_slot
0aff8|npc_update_walk_frame|按行走方向推进角色位置和动画帧。|npc_slot
0b1e0|npc_update_idle_frame|处理角色空闲动画及随机朝向。|npc_slot
0b458|npc_update_sprite_descriptor|根据角色动作刷新图片帧描述。|npc_slot
0b608|npc_move_step|执行角色移动一步并更新碰撞与绘制顺序。|npc_slot
0b814|npcs_draw_names|在场景角色上方绘制姓名和文字提示。|canvas
0b9e0|npc_release_sprite|释放角色使用的解码画布和图片缓存。|npc_slot
0bac0|npcs_update_actions|遍历角色槽并分派逐帧动作。
0bb4c|npc_remove|清空指定角色记录。|npc_slot
0bb90|npc_hide|将指定角色标记为隐藏。|npc_slot
0bbc4|npcs_clear|清空场景中全部角色记录。
0bc24|npc_find_by_id|按角色编号搜索角色槽。|actor_id,slot_out
''')

symbols('combat/player', '''
0bc80|player_update_melee_attack|检测近战目标并推进普通攻击状态。
0be78|player_resolve_hit|计算玩家对目标的命中和伤害并应用结果。|actor_address,target_address
0bed8|enemy_apply_damage|扣除敌人生命，处理死亡、经验和剧情入口。|enemy_slot,damage
0c060|enemy_drop_loot|根据敌人掉落表生成物品与声音事件。|enemy_slot
0c2b0|player_find_attack_target|根据玩家位置和朝向搜索近战目标。
0c4c4|player_update_casting|更新玩家技能释放与攻击动作。
0c848|player_update_skill_animation|推进技能动作帧，并在命中帧应用技能。
0d8c8|player_update_combat|依次处理玩家普通攻击和技能施放。
''')

symbols('combat/enemies', '''
0cce8|enemy_update_melee_attack|搜索玩家目标并推进敌人的普通攻击。|enemy_slot
0d060|enemy_resolve_hit|计算敌人对玩家的命中和伤害并应用结果。|actor_address,enemy_address
0d0c8|player_apply_damage|扣除玩家生命并在死亡时进入失败处理。|actor_slot,damage
0d1f0|enemy_find_attack_target|根据敌人位置、攻击范围和朝向寻找玩家。|enemy_slot
0d404|enemy_update_casting|按敌人动作状态推进技能释放。|enemy_slot
0d654|player_handle_death|处理死亡经验、装备状态和重生场景脚本。|actor_slot
0d93c|enemy_update_combat|依次处理敌人的普通攻击与技能动作。|enemy_slot
0d9d0|enemy_spawn|读取敌人资源并分配初始属性、位置和活动范围。|resource_id,x,y,direction,action,flags,appearance,script_id,interaction_id,level,range_x,range_y
0ddc8|enemy_update_idle_timers|处理敌人空闲计时与随机状态切换。|enemy_slot
0e1cc|player_update_action_state|根据当前动作推进玩家状态与场景位置。
0e550|enemy_update_action_timers|按动作持续时间推进敌人状态。|enemy_slot
0e79c|enemy_set_route|将路线节点写入指定敌人的移动记录。|enemy_slot,node_count,nodes
0e870|enemy_update_action|按敌人状态分派待机、追踪、攻击和技能逻辑。|enemy_slot
0e958|enemy_choose_wander_target|为待机敌人选择活动范围内的随机目标。|enemy_slot
0eba4|enemy_seek_player|搜索玩家并设置追踪目标。|enemy_slot
0ee28|enemy_move_step|推进敌人的一个移动步并处理碰撞。|enemy_slot
0f1d4|world_move_entity_step|按方向检查通行条件并更新场景实体的位置。|entity_kind,entity_slot,direction
0f900|enemy_update_chase_target|重新计算敌人追踪玩家时的目标点。|enemy_slot
0fbf4|enemy_follow_path|按寻路节点推进追踪与攻击状态。|enemy_slot
1021c|enemy_update_wander_path|推进敌人巡逻或返回出生区的寻路逻辑。|enemy_slot
108b4|enemy_choose_attack_direction|根据玩家相对位置选择攻击朝向。|enemy_slot
10c70|enemy_can_reach_player|检查敌人和玩家间的位置与可攻击条件。|enemy_slot
10f90|entity_position_reached|比较实体当前位置和移动目标。|entity_address
11024|npc_find_at_position|根据场景坐标查找角色。|x,y
111a0|enemy_target_is_active|检查敌人当前目标角色是否仍有效。|enemy_slot
11af0|enemies_update_states|更新敌人生成、待机计时和动作状态。
11bd8|enemy_find_by_resource|按资源编号查找敌人并返回槽位。|resource_id,slot_out
11c3c|enemy_remove|清空指定敌人记录。|enemy_slot
11c88|enemies_clear|清空当前地图的全部敌人记录。
''')

symbols('world/rendering', '''
1136c|world_draw_entities|根据资源帧描述绘制场景实体。|canvas
11554|world_draw_health_bars|在场景实体附近绘制生命条及选中标记。|canvas
118cc|world_draw_entity_labels|绘制场景实体名称等文字标签。|canvas
2bbb0|map_draw_objects|绘制地图中的静态物体和对应图片帧。|canvas
2bdb0|map_sync_viewport|按视口变化滚动画布，补绘新增地图区域。
2c100|map_draw_viewport_tiles|遍历视口中的瓦片并提交绘制。|canvas
2c240|map_world_to_tile|将场景像素坐标转换为交错等距瓦片坐标。|world_x,world_y,tile_x_out,tile_y_out
2c3a4|map_draw_tile_region|绘制指定瓦片范围内的地图图层。|first_column,first_row,last_column,last_row
2c598|map_tile_offset|计算瓦片在地图记录数组中的偏移。|column,row
2e9f0|world_render_frame|按绘制顺序合成地图、实体、名称和状态条，并提交画布。
''')

symbols('world/render_order', '''
21d20|render_order_remove_object|移除绘制对象及其前后遮挡关系。|object_index
21f30|render_order_add_dependency|为两个绘制对象建立前后遮挡关系。|back_object,front_object
220f0|render_order_remove_dependency|从对象关系链中移除一条依赖。|object_index,edge_index
221c0|render_order_insert_sorted|按地图坐标将对象插入基础绘制序列。|object_index
22344|render_order_remove_sorted|从基础绘制序列中移除指定对象。|object_index
22420|render_order_link_predecessors|根据对象边界和位置建立前向遮挡依赖。|object_index
22628|render_order_link_successors|根据相邻对象的覆盖关系建立后向依赖。|object_index
22870|render_order_edge_allocate|从空闲链表取出一个遮挡关系节点。
228b8|render_order_edge_release|将遮挡关系节点放回空闲链表。|edge_index
22904|render_order_objects_overlap|根据图片偏移和尺寸判断两个对象是否覆盖。|first_object,second_object
22a5c|render_order_object_bounds|计算对象在等距地图上的覆盖边界。|object_index,left_out,right_out,top_out
22c58|render_order_has_dependency|检查两个对象之间是否已经建立绘制依赖。|back_object,front_object
22cac|render_order_draw_objects|根据遮挡依赖选择可绘制对象并输出图片。|canvas
233e0|render_order_next_object|寻找依赖已满足的下一个绘制对象。|cursor
2355c|render_order_visit_object|标记对象完成，并推进后续依赖的满足计数。|object_index
236f8|render_order_initialize|分配对象、排序和依赖节点的工作区。|object_capacity,edge_capacity
23a80|render_order_shutdown|释放绘制对象和遮挡关系工作区。
23ca0|render_order_add_object|创建绘制对象并计算其排序和遮挡关系。|object_kind,column,row,sprite_descriptor,object_data
''')

symbols('world/map_loading', '''
2afb0|map_enter|执行地图切换脚本，重建图层、实体和场景资源。|map_id,x,y
2b780|map_load|读取地图资源并初始化图层与瓦片记录。|map_id
2b96c|map_release|释放当前地图图层和临时瓦片缓存。
2ba84|map_prepare_object_frames|为地图物件准备资源帧描述。|map_data
2dcbc|world_release_entity_cache|释放当前场景实体描述缓存。
2dd50|entity_descriptor_get|按资源编号取得实体外观、碰撞与动画描述。|resource_id
2de94|world_spawn_map_object|创建地图中的静态物体并注册绘制对象。|resource_id,x,y
2ed10|world_sprite_descriptor_get|加载并缓存实体图片帧所需的解码描述。|resource_id
''')

symbols('world/movement', '''
2c5e0|player_move_step|依据目标与输入推进玩家移动，处理碰撞及触发点。
2cce0|player_update_move_target|更新角色目标位置和下一步移动方向。
2cf9c|player_read_movement_keys|把当前方向键状态转换为原游戏的移动方向。
2d0a0|map_can_enter_tile|检查目标瓦片的通行与占用标志。|column,row,entity_kind
2d138|map_can_cross_tile_edge|检查交错瓦片之间的边缘与阻挡条件。|source_column,source_row,target_column,target_row
2d2d0|player_follow_move_target|按目标位置选取下一步，并检查场景触发条件。
2da90|world_trigger_tile_script|检测当前位置的触发区域并运行对应场景脚本。|column,row
2dbc4|world_mark_entity_tile|设置地图实体占用标志。|column,row,entity_kind
2dc40|world_clear_entity_tile|清除地图实体占用标志。|column,row,entity_kind
2e194|world_interact_nearby|检查玩家附近可交互实体并执行其脚本。
2e3c0|world_interact_target|对选定位置或实体执行场景交互。|target
2e5a0|map_tile_is_trigger|检查瓦片是否携带场景触发标志。|column,row
2e634|world_find_entity_at_tile|按瓦片坐标查找角色、敌人或场景物件。|column,row,entity_kind
2ec10|player_update_movement|读取方向输入，推进移动并同步攻击状态。
''')

symbols('world/pathfinding', '''
317f0|path_find|为实体构建到目标瓦片的路径。|source_column,source_row,target_column,target_row,path_out
31d48|path_open_set_best|从开启列表选择估计总代价最小的节点。|search_nodes
31e10|path_find_node|在搜索记录中查找指定坐标的节点。|reference_node,column,row,search_nodes
31ef8|path_expand_neighbors|根据瓦片交错布局扩展相邻节点。|search_nodes,current_node
3215c|path_relax_neighbor|检查一个相邻节点并更新路径代价。|search_nodes,current_node,column,row
323f8|path_expand_cardinal_neighbors|扩展当前瓦片周边的基础方向节点。|search_nodes,current_node
325c0|path_expand_diagonal_neighbors|按交错行位置扩展斜向相邻节点。|search_nodes,current_node
327b0|path_tile_walkable|检查瓦片边界、图层和不可通行标志。|column,row
32844|path_has_walkable_neighbor|判断目标瓦片周围是否存在可通行节点。|column,row
329bc|path_reconstruct|沿父节点关系回溯并写出最终路径。|search_nodes,target_node,path_out
''')

symbols('skills/learning', '''
23f10|skills_dialog_run|显示技能列表、学习条件及当前等级，处理学习与选择。
26200|skill_learn_from_selection|从选择的技能记录加载定义并提交学习。|actor_address,skill_id
263c4|skill_learn|校验技能点和学习条件，更新角色技能记录。|actor_address,skill_id,show_message
2655c|skill_find_slot|按技能编号搜索角色技能记录数组。|skill_id,skill_records,record_count
''')

symbols('skills/casting', '''
265a8|skill_cast|根据技能效果类型生成特效、投射物或范围作用。|skill_address,x,y,direction,caster_address
26810|skill_effect_spawn|分配技能效果实例，绑定施法者、目标和绘制对象。|x,y,skill_address,direction,phase,caster_kind,target_kind,caster_address,target_address
26af8|skill_effects_update|遍历活动技能效果，更新寿命并回收结束的实例。
26dcc|skill_effect_update|按效果运动类型分派技能实例的逐帧处理。|effect_address
26e6c|skill_relocate_caster|寻找目标周围的可通行位置并移动施法实体。|caster_address,x,y
26fd0|skill_capture_repeated_cast_origin|记录持续施法所需的初始位置和方向。|skill_address,x,y,direction
2701c|skill_emit_spread_positions|按方向间隔生成一组扩散技能位置。|skill_address,x,y,direction,caster_kind,caster_address
27290|skill_emit_projectile_fan|按方向间隔生成扇形投射物。|skill_address,x,y,direction,caster_kind,caster_address
27534|skill_emit_spread_alias|按原技能入口转发到扩散位置生成逻辑。|skill_address,x,y,direction,caster_kind,caster_address
27570|skill_apply_to_targets|筛选技能范围内的玩家或敌人并生成作用实例。|skill_address,x,y,direction,caster_kind,caster_address
2813c|skill_emit_positions_on_ray|根据技能方向、距离和数量生成射线上的作用位置。|x,y,skill_address,direction,caster_kind,caster_address
28584|skill_target_in_sector|检查目标与施法原点的距离和角度范围。|direction,ray_count,angle_step,range,source_x,source_y,target_x,target_y
''')

symbols('skills/effects', '''
288dc|skill_effect_update_projectile|推进移动投射物，检查碰撞并更新绘制记录。|effect_address
29304|skill_effect_update_directional|按方向向量推进技能效果并处理命中。|effect_address
29cb4|skill_effect_update_area|处理区域效果的周期触发和目标筛选。|effect_address
2a638|skill_effect_update_attached|将效果附着到目标位置并应用持续状态。|effect_address
2a84c|skill_effect_apply_to_target|按施法方、目标方和效果类型分派命中结果。|effect_address,target_slot
2a8cc|skill_effect_damage_player|计算敌方技能命中玩家后的伤害。|effect_address,actor_slot
2a92c|skill_effect_damage_enemy|计算玩家技能命中敌人后的伤害。|effect_address,enemy_slot
2a994|skill_effect_heal_player|对玩家应用技能中的生命恢复量。|effect_address,actor_slot
2a9e4|skill_effect_heal_enemy|对敌人应用技能中的生命恢复量。|effect_address,enemy_slot
2aa34|skill_effect_restore_player_health|增加玩家生命并限制到最大生命值。|effect_address,actor_slot
2aaa0|skill_effect_restore_enemy_health|增加敌人生命并限制到最大生命值。|effect_address,enemy_slot
2ab0c|skill_effect_apply_timed_modifier|在效果开始和结束时增减目标属性，处理中途伤害。|effect_address,actor_address,enemy_address
''')

symbols('world/geometry', '''
13b70|direction_unit_vector|按原游戏的七十二方向表返回单位向量。|direction,x_word_out,y_word_out
28770|direction_between_points|由两个世界坐标计算七十二方向编号。|source_x,source_y,target_x,target_y
2ae5c|angle_between_points|由两个世界坐标计算角度和象限。|source_x,source_y,target_x,target_y
30c24|angle_to_facing|将角度转换成角色朝向或象限编号。|angle,mode
30d54|direction_apply_signs|按朝向为位移分量设置正负号。|direction,delta_x,delta_y,signed_x_out,signed_y_out
30dc8|direction_target_reached|按目标所在象限判断移动是否已越过目标。|angle,current_x,current_y,target_x,target_y
30e6c|map_positions_adjacent|判断两个世界坐标是否位于相邻等距瓦片。|first_x,first_y,second_x,second_y
''')

symbols('world/player_target', '''
2f3d0|player_select_pointer_target|将触屏位置解析为移动、角色或敌人目标。
2f614|world_pick_entity|按场景坐标命中检测角色和敌人，并编码返回类型。|world_x,world_y
2f7b4|player_update_selected_target|按当前目标类型推进移动或交互动作。
2f8b8|player_move_to_selected_point|向用户选择的场景坐标移动。
2ff08|player_move_to_blocked_point|处理目标不可直接到达时的移动和方向。
302c8|player_approach_selected_entity|向选中角色或敌人靠近并触发交互。|target_kind
3109c|player_set_world_position|移动指定玩家到新坐标，更新占用和绘制对象。|actor_slot,action,x,y
3144c|player_steer_to_target|根据当前位置和目标角度推进玩家移动。
''')

symbols('ui/quests', '''
140d8|quest_add|读取任务资源并写入当前角色的任务记录。|quest_id
14214|quest_remove|从当前角色的任务记录移除指定任务。|quest_id
142e8|quest_dialog_run|显示任务列表与任务说明，处理选择和删除。
15564|quest_draw_description|读取任务内容并计算或绘制说明文本。|quest_id,canvas
''')

symbols('ui/story', '''
34b50|story_dialog_run|显示场景角色头像与剧情文本，等待对话推进。|actor_kind,actor_id,text
354ec|story_move_npc|按剧情参数推进角色移动并在期间重绘场景。|actor_id,action,x,y,wait
356a4|story_turn_npc|改变剧情角色朝向并重绘场景。|actor_id,direction
35730|story_move_player|按剧情参数推进玩家移动并处理等待。|actor_id,action,x,y,wait
35ccc|story_input_dialog_run|显示剧情输入窗口并收集玩家输入或选项。|dialog_data
36898|story_dialog_set_state|复制脚本提供的对话状态字段。|dialog_data
369f0|story_choices_run|显示剧情选择列表并返回用户选择。
3796c|story_update_music|根据剧情声音状态切换或停止背景音乐。
''')

symbols('network/trade', '''
1e280|trade_offer_send_dialog|显示卖方等待界面并提交无线交易报价。|trade_record
1ecc4|trade_offer_review_dialog|显示买方可见的物品、品质、价格和金钱。|trade_record
1fc9c|trade_receive|接收对方报价并显示交易结果。|trade_record
1ffac|trade_receive_dialog|等待报价数据，显示物品列表并处理接受或拒绝。|trade_record
21b34|trade_begin_offer|分配交易记录并发起物品报价。|item_id,quantity,price
21c88|trade_complete_purchase|处理接收后的物品转移及容器更新。
''')

symbols('items/generation', '''
1d154|item_generate|读取物品模板并分配动态物品编号及附加属性。|template_id
1d568|item_roll_affixes|按原品质与随机规则生成物品附加属性。|item_address,quality
41214|item_id_find_free|在物品编号位图中查找未占用位置。|id_bitmap,bitmap_bytes
41270|item_id_mark_used|在物品编号位图中标记已使用编号。|id_bitmap,item_id
42bfc|item_id_release|清除动态物品编号对应的占用位。|item_id
''')

symbols('items/inventory', '''
50908|inventory_container_records|按容器类型返回角色或公共物品数组。|actor_address,container_kind
50984|inventory_container_capacity|返回指定容器的最大记录数。|actor_address,container_kind
492a0|inventory_add_item_to_records|把物品加入指定记录数组，检查可叠加数量和空槽。|item_records,capacity,item_id
493a0|inventory_give_item|根据物品定义把物品加入当前角色可用的容器。|item_id
494d0|inventory_count_record_items|统计容器记录中的已有物品数量。|item_records,capacity
4950c|inventory_find_record_slot|在容器记录中查找可接纳物品的位置。|item_records,capacity,item_id
49554|inventory_append_item_record|复制物品记录并更新容器末尾位置。|item_records,item_id
4ac74|inventory_remove_item_by_id|按物品编号查找并扣除指定数量。|actor_address,item_id,quantity,container_kind
4ad94|inventory_remove_item_at|从指定容器槽扣除数量，清空时压缩记录。|actor_address,slot_index,item_id,container_kind,quantity
4ae8c|inventory_compact_records|移除空记录并回收动态物品与相关缓存。|actor_address,item_id,container_kind
4b0a4|inventory_find_item|在原接口约定的容器中查找物品。|actor_address,item_id,container_kind
4b0c4|inventory_find_item_in_container|选择容器及容量后搜索物品编号。|actor_address,item_id,container_kind
4b1ac|inventory_find_item_in_records|在固定容量记录数组中查找物品编号。|item_records,capacity,item_id
4b200|inventory_find_empty_record|在物品记录数组中查找第一个空槽。|item_records,capacity
4b244|inventory_item_quantity|查找物品并返回容器中对应的数量。|actor_address,item_id,container_kind
4b9ec|inventory_transfer_item|校验物品定义后把物品转入角色容器。|actor_address,item_id,source_container
4bb58|inventory_release_item|移除物品记录并回收其资源。|actor_address,item_id,container_kind
''')

symbols('items/equipment', '''
48e64|item_use|加载完整物品定义并执行装备或消耗。|actor_address,item_id,container_kind
48f4c|item_use_definition|根据物品类型分派装备、消耗品和其他使用行为。|actor_address,item_id,item_address,container_kind
49000|equipment_equip_item|读取物品定义并执行装备更换。|actor_address,item_id
490d8|equipment_equip_definition|校验装备要求，交换旧装备并更新属性。|actor_address,item_id,item_address
4b2f0|equipment_take_from_inventory|校验并装备容器中的物品，移除原物品数量。|actor_address,slot_index,item_address,container_kind
4b3dc|equipment_unequip|卸下物品，移回背包并扣除装备加成。|actor_address,item_id
4b47c|item_consume|按物品定义应用消耗效果并扣减容器数量。|actor_address,slot_index,item_address,container_kind
4b794|equipment_requirements_met|依次校验装备的等级、体格和属性要求。|actor_address,item_address
4b818|equipment_level_requirement_met|校验装备等级或特殊强化等级要求。|actor_address,item_address
4b8e0|equipment_physique_requirement_met|校验装备需要的基础体格属性。|actor_address,item_address
4b93c|equipment_strength_requirement_met|校验武器需要的体能属性。|actor_address,item_address
4b994|equipment_spirit_requirement_met|校验武器需要的精神属性。|actor_address,item_address
''')

symbols('ui/inventory', '''
42d24|inventory_dialog_run|处理背包、装备槽、物品选择、使用和拖动。
44cd0|storage_dialog_run|处理背包与公共容器之间的物品移动。
468d0|shop_dialog_run|处理商店商品列表、价格和买卖操作。|shop_data
4963c|item_selection_dialog_run|显示物品选择列表并返回选中的物品。
48244|inventory_draw_item_entry|绘制物品图标、名称、数量和选中状态。|item_id,quantity,x,y,canvas
484f4|item_display_name|从物品定义返回用于界面显示的名称。|item_id
4852c|inventory_draw_bag_item|绘制背包列表中的一个物品条目。|item_id,quantity,x,y,canvas
486f8|inventory_draw_storage_item|绘制存储列表中的一个物品条目。|item_id,quantity,x,y,canvas
488c4|inventory_draw_shop_item|绘制商店列表中的一个物品条目。|item_id,quantity,x,y,canvas
48a90|inventory_draw_trade_item|绘制交易列表中的一个物品条目。|item_id,quantity,x,y,canvas
48c5c|inventory_draw_selected_item|绘制选择列表中的一个物品条目。|item_id,quantity,x,y,canvas
48e28|item_icon_resource|从物品定义读取界面图标资源编号。|item_id
4aa14|inventory_discard_item|校验物品是否允许丢弃并更新对应容器。|actor_address,item_id,container_kind
4b640|inventory_draw_item_icon|读取图标资源并在指定矩形绘制。|item_id,x,y,canvas
4bc34|item_details_draw|分行绘制品质、属性、要求与附加效果说明。|draw_enabled,item_id,canvas,page,line_offset
50ac8|item_draw_tooltip|绘制物品悬浮提示的背景、名称和图标。|item_id,x,y,canvas
''')

symbols('items/crafting', '''
3e7b0|upgrade_dialog_run|显示普通强化和特殊属性合成界面，并校验材料。
3fa90|upgrade_draw_material_entry|绘制强化界面中的材料图标和数量。|item_id,quantity,x,y,canvas
3fc5c|item_upgrade|按物品类型分派强化操作。|actor_address,item_id,container_kind
3fd44|item_upgrade_primary_tier|校验材料与概率并提升物品主强化等级。|actor_address,item_id,container_kind
400d4|item_upgrade_secondary_tier|校验材料与概率并提升物品第二强化等级。|actor_address,item_id,container_kind
403ac|item_upgrade_special_tier|校验材料与概率并提升物品特殊强化等级。|actor_address,item_id,container_kind
40684|item_upgrade_confirm_materials|构建材料清单，确认后扣除材料并写回强化结果。|actor_address,item_id,container_kind,upgrade_kind
40960|item_upgrade_apply_result|根据强化类别写入成功或失败后的物品字段。|item_address,upgrade_kind,success
40bc0|item_upgrade_show_unavailable|提示当前物品不能继续强化。
40c20|crafting_materials_available|检查所需材料的种类和数量是否足够。|actor_address,material_ids,material_counts,material_count,container_kind
40e14|crafting_consume_materials|按材料清单扣除容器中的物品。|actor_address,material_ids,material_counts,material_count,container_kind
41038|inventory_material_count|选择容器并统计指定材料的数量。|actor_address,item_id,container_kind
410c0|inventory_material_count_records|在物品记录数组中累加指定材料数量。|item_records,capacity,item_id
41298|item_synthesize_affix|按物品当前状态分派特殊属性合成。|actor_address,item_id,container_kind
413b0|item_synthesize_first_affix|检查第一组特殊属性所需材料并提交合成。|actor_address,item_id,container_kind
4154c|item_synthesize_second_affix|检查第二组特殊属性所需材料并提交合成。|actor_address,item_id,container_kind
416f4|item_synthesize_third_affix|检查第三组特殊属性所需材料并提交合成。|actor_address,item_id,container_kind
41888|item_synthesize_fourth_affix|检查第四组特殊属性所需材料并提交合成。|actor_address,item_id,container_kind
41a24|item_synthesize_fifth_affix|检查第五组特殊属性所需材料并提交合成。|actor_address,item_id,container_kind
41bc0|item_synthesis_confirm|构建合成说明并确认材料和空槽条件。|actor_address,item_id,container_kind,affix_kind
41ebc|item_roll_synthesis_result|按合成类别生成附加属性并写回记录。|item_address,affix_kind
41fbc|item_roll_primary_affixes|随机生成第一组物品附加属性。|item_address
422c8|item_roll_secondary_affixes|随机生成第二组物品附加属性。|item_address
4251c|item_roll_special_affixes|随机生成特殊属性和其对应数值。|item_address
42ac4|item_can_synthesize_affix|检查物品是否具有合成所需的普通属性。|item_address
42c30|inventory_find_ui_slot|在当前界面容器中查找可放置物品的位置。|container_kind
''')

symbols('items/restocking', '''
50c2c|containers_update_restock|按补充周期逐步恢复公共容器中的物品数量。
''')

symbols('runtime/strings', '''
50d94|string_length|返回零结尾字符串的字节数，空指针返回零。|text
50dd0|string_to_integer_base|解析带符号与进制前缀的整数，并更新结束指针。|text,end_pointer,base
51024|string_to_decimal|按十进制解析字符串中的整数。|text
51088|string_copy|复制字符串及其末尾零字节，返回目标地址。|destination,source
510ac|bytes_fill|将指定字节重复写入目标缓冲区。|destination,value,byte_count
510d4|bytes_copy_forward|按地址递增顺序复制字节；保持原版重叠复制规则。|destination,source,byte_count
66000|ascii_digit_value|判断字符是否为十进制数字，保留原返回约定。|character
66020|ascii_space_value|判断字符是否为原运行库认可的空白。|character
66050|ascii_uppercase|把 ASCII 小写字母转换为大写。|character
676b0|string_append|把源字符串追加到目标字符串末尾。|destination,source
676f0|string_compare|按无符号字节比较两个零结尾字符串。|left,right
67720|bytes_compare|比较固定长度的两个字节区间。|left,right,byte_count
67818|bytes_compare_unaligned_left|比较未对齐左缓冲区与右缓冲区的字节序列。|left,right,byte_count
679d4|bytes_compare_unaligned_right|比较不同对齐方式的两个字节区间。|left,right,byte_count
67de0|integer_absolute|返回原运行库的整数绝对值。|value
67e00|runtime_random|推进原运行库随机状态并返回伪随机数。
''')

symbols('runtime/formatting', '''
51108|runtime_errno_address|返回原运行库错误码的存储地址。
51114|runtime_math_message_hook|保留原数学运行库的空消息钩子。
519c4|runtime_stream_write_hook|保留原流输出空钩子；游戏使用的内存格式化路径不走此分支。
66070|runtime_write_text|向原运行库的标准流接口写出零结尾字符串。|text,stream_handle
66110|format_to_buffer|按格式串和原字参数序列向缓冲区写入文本。|destination,format,first_argument,second_argument
66170|format_words|执行原 printf 格式解析，将参数字序列输出到流或内存。|output_kind,destination,format,arguments
668bc|format_emit_value|按格式说明输出一个整数、字符串或浮点参数。|format_state,argument_cursor
66c38|format_emit_integer|按进制和宽度生成整数文本。|value,format_state,output
66d74|format_emit_float|把浮点参数转换为带精度和指数的文本。|value_low,value_high,format_state,output
674c8|format_float_decimal_digits|计算浮点格式化所需的十进制数字与指数。|value_low,value_high,digits,exponent_out
67e40|runtime_write_character|向原标准流接口输出单个字符。|character,stream_handle
''')

symbols('runtime/math_functions', '''
519d0|math_pow_words|按原数学库错误处理约定计算双精度幂。|base_low,base_high,exponent_low,exponent_high
51ad0|math_sqrt_words|计算双精度平方根，并处理负数域错误。|value_low,value_high
51ba0|math_f64_is_nan|通过指数和尾数字段判断双精度 NaN。|value_low,value_high
51bd0|math_report_domain_error|按数学错误类型更新错误码和兼容返回值。|left_low,left_high,right_low,right_high,error_kind
54590|math_error_user_hook|返回原数学库用户错误处理钩子的默认结果。
545a0|math_pow_kernel|执行双精度幂的范围归约、多项式近似和边界处理。|base_low,base_high,exponent_low,exponent_high
62514|math_pow_high_precision|在多精度工作区重算幂函数的边界结果。|base_low,base_high,exponent_low,exponent_high,sign_low,sign_high,result_low,result_high
62604|math_apply_result_sign|根据原符号判定规则修正双精度结果的符号。|sign_low,sign_high,result_low,result_high
62674|math_pow_refine_precision|逐步提高工作精度，直到幂函数结果满足舍入条件。|base_low,base_high,exponent_low,exponent_high,precision
62800|math_sqrt_kernel|通过查表、迭代和指数缩放计算双精度平方根。|value_low,value_high
62f30|math_round_to_integer_word_pair|根据指数屏蔽小数位，返回按原规则取整的双精度值。|value_low,value_high
63150|math_copy_sign_words|复制第二个双精度参数的符号位到第一个参数。|value_low,value_high,sign_low,sign_high
65d68|math_log_polynomial|计算高精度幂辅助流程使用的对数近似项。|value_low,value_high
''')

symbols('runtime/multiprecision', '''
63180|mp_compare_digits|逐段比较两个多精度数的数字部分。|left,right,precision
63258|mp_compare|比较多精度数的零值、符号、指数和数字。|left,right,precision
6343c|mp_copy|按当前精度复制多精度数的指数和数字。|source,destination,precision
6351c|mp_round_normal|把常规范围多精度数舍入到双精度字对。|source,result,precision
63b98|mp_round_subnormal|把很小的多精度数转换成非规格化双精度结果。|source,result,precision
64070|mp_to_f64_words|根据指数范围选择多精度数的双精度转换方法。|source,result,precision
6416c|mp_from_f64_words|把双精度字对展开成指定精度的数字序列。|value_low,value_high,result,precision
644e8|mp_add_magnitudes|对齐指数后相加两个多精度数的绝对值部分。|left,right,result,precision
64820|mp_subtract_magnitudes|对齐指数后相减两个多精度数的绝对值部分。|left,right,result,precision
64c9c|mp_add|按符号选择多精度绝对值加减并规范化结果。|left,right,result,precision
64e5c|mp_subtract|计算两个多精度数之差并保留结果符号。|left,right,result,precision
65048|mp_multiply|逐段卷积两个多精度数字序列并规范化乘积。|left,right,result,precision
65364|mp_reciprocal|通过迭代求多精度数的倒数。|source,result,precision
654e8|mp_divide|用多精度倒数与乘法求商。|numerator,denominator,result,precision
655b0|mp_log_ratio|对多精度参数比值进行对数辅助计算。|numerator,denominator,result,precision
65770|mp_log_series|通过范围归约与级数计算多精度对数。|source,result,precision
65b50|mp_sqrt|通过初值估计和迭代计算多精度平方根。|source,result,precision
''')

symbols('runtime/float32', '''
67f30|soft_f32_to_u32|把单精度位模式转换为原约定的无符号整数。|value_word
67fa0|soft_f32_add_parts|对齐并相加已展开的单精度符号、指数和尾数。|left_parts,right_parts,result_parts
681dc|soft_f32_add|计算两个单精度位模式的和。|left_word,right_word
6823c|soft_f32_subtract|计算两个单精度位模式的差。|left_word,right_word
682b0|soft_f32_multiply|计算两个单精度位模式的乘积。|left_word,right_word
684a0|soft_f32_divide|计算两个单精度位模式的商。|numerator_word,denominator_word
68610|soft_f32_compare_unordered_positive|比较单精度数；无序比较返回正值。|left_word,right_word
686a0|soft_f32_compare_unordered_negative|比较单精度数；无序比较返回负值。|left_word,right_word
68730|soft_f32_compare_for_less_equal|比较单精度数，保持原小于等于辅助入口的无序约定。|left_word,right_word
687c0|soft_i32_to_f32|将有符号整数转换为单精度位模式。|value
68880|soft_f32_to_i32|按原舍入约定将单精度位模式转换为有符号整数。|value_word
68920|soft_f32_to_f64|将单精度位模式扩展为双精度字对。|value_word
699c0|soft_f32_pack|把展开的符号、指数和尾数舍入并打包为单精度。|parts
69b30|soft_f32_unpack|把单精度位模式拆解为分类、符号、指数和尾数。|value_word,parts
69c00|soft_f32_compare_parts|比较两个已经展开的单精度数。|left_parts,right_parts
69d40|soft_f32_pack_components|按独立参数提供的各字段构建单精度位模式。|classification,sign,exponent,mantissa
''')

symbols('runtime/float64', '''
68980|soft_f64_add_parts|对齐并相加已展开的双精度符号、指数和尾数。|left_parts,right_parts,result_parts
68ce0|soft_f64_add|计算两个双精度字对的和，返回完整 64 位结果。|left_low,left_high,right_low,right_high
68d48|soft_f64_subtract|计算两个双精度字对的差。|left_low,left_high,right_low,right_high
68dc0|soft_f64_multiply|计算两个双精度字对的乘积。|left_low,left_high,right_low,right_high
69150|soft_f64_divide|计算两个双精度字对的商。|numerator_low,numerator_high,denominator_low,denominator_high
69380|soft_f64_compare_equal|比较双精度字对，保持原相等判定入口的无序约定。|left_low,left_high,right_low,right_high
69410|soft_f64_compare_not_equal|比较双精度字对，保持原不等判定入口的无序约定。|left_low,left_high,right_low,right_high
694a0|soft_f64_compare_greater|比较双精度字对，无序时返回负值。|left_low,left_high,right_low,right_high
69530|soft_f64_compare_greater_equal|比较双精度字对，保持原大于等于入口的无序约定。|left_low,left_high,right_low,right_high
695c0|soft_f64_compare_less|比较双精度字对，无序时返回正值。|left_low,left_high,right_low,right_high
69650|soft_f64_compare_less_equal|比较双精度字对，保持原小于等于入口的无序约定。|left_low,left_high,right_low,right_high
696e0|soft_i32_to_f64|将有符号整数转换为双精度字对。|value
697d0|soft_f64_to_i32|将双精度字对转换为有符号整数。|value_low,value_high
698b0|soft_f64_negate|反转双精度数的符号，保留特殊值约定。|value_low,value_high
69900|soft_f64_pack_components|按独立字段构造展开格式，再打包成双精度字对。|classification,sign,exponent,mantissa_low,mantissa_high,guard_bits
69940|soft_f64_to_f32|将双精度字对舍入为单精度位模式。|value_low,value_high
69d80|soft_f64_pack|把展开的双精度数规范化、舍入并打包。|parts
6a020|soft_f64_unpack|把双精度字对拆解为分类、符号、指数和尾数。|value_words,parts
6a140|soft_f64_compare_parts|比较两个已经展开的双精度数。|left_parts,right_parts
''')

symbols('character/equipment_attributes', '''
00c18|item_apply_primary_grade_curve|按普通属性等级曲线更新物品的第一项基本数值。|item_address
00ca8|item_apply_secondary_grade_curve|按普通属性等级曲线更新物品的第二项基本数值。|item_address
00d38|item_apply_first_bonus_five|按强化属性等级乘五更新第一项派生加成。|item_address
00d54|item_apply_second_bonus_five|按强化属性等级乘五更新第二项派生加成。|item_address
00d70|item_apply_primary_special_bonus_seven|按特殊属性等级乘七更新第一项特殊加成。|item_address
00d8c|item_apply_secondary_special_bonus_seven|按特殊属性等级乘七更新第二项特殊加成。|item_address
00da8|item_apply_first_bonus_four|按强化属性等级乘四更新第一项派生加成。|item_address
00dc0|item_apply_second_bonus_four|按强化属性等级乘四更新第二项派生加成。|item_address
00dd8|item_apply_primary_special_bonus_seven|按特殊属性等级乘七更新第一项特殊加成。|item_address
00df4|item_apply_first_bonus_two|按强化属性等级乘二更新第一项派生加成。|item_address
00e0c|item_apply_primary_special_bonus_five|按特殊属性等级乘五更新第一项特殊加成。|item_address
00e28|item_apply_first_bonus_two|按强化属性等级乘二更新第一项派生加成。|item_address
00e40|item_apply_primary_special_bonus_five|按特殊属性等级乘五更新第一项特殊加成。|item_address
00e5c|item_apply_primary_grade_curve|按普通属性等级曲线更新物品的第一项基本数值。|item_address
00eec|item_apply_middle_grade_curve|按普通属性等级曲线更新物品的中间基本数值。|item_address
00f7c|item_apply_secondary_grade_curve|按普通属性等级曲线更新物品的第二项基本数值。|item_address
0100c|item_apply_first_bonus_five|按强化属性等级乘五更新第一项派生加成。|item_address
01028|item_apply_second_bonus_twenty|按强化属性等级乘二十更新第二项派生加成。|item_address
01048|item_apply_primary_special_bonus_seven|按特殊属性等级乘七更新第一项特殊加成。|item_address
01064|item_apply_primary_grade_curve|按普通属性等级曲线更新物品的第一项基本数值。|item_address
010f4|item_apply_secondary_grade_curve|按普通属性等级曲线更新物品的第二项基本数值。|item_address
01184|item_apply_first_bonus_five|按强化属性等级乘五更新第一项派生加成。|item_address
011a0|item_apply_second_bonus_five|按强化属性等级乘五更新第二项派生加成。|item_address
011bc|item_apply_third_bonus_five|按强化属性等级乘五更新第三项派生加成。|item_address
011d8|item_apply_fourth_bonus_five|按强化属性等级乘五更新第四项派生加成。|item_address
011f4|item_apply_fifth_bonus_five|按强化属性等级乘五更新第五项派生加成。|item_address
01210|item_apply_primary_special_bonus_direct|将特殊属性等级直接累加到第一项特殊加成。|item_address
01224|item_apply_secondary_special_bonus_direct|将特殊属性等级直接累加到第二项特殊加成。|item_address
01238|item_apply_tertiary_special_bonus_direct|将特殊属性等级直接累加到第三项特殊加成。|item_address
0124c|item_apply_quaternary_special_bonus_direct|将特殊属性等级直接累加到第四项特殊加成。|item_address
01260|item_apply_primary_grade_direct|将普通属性等级直接累加到第一项基本数值。|item_address
01274|item_apply_secondary_grade_direct|将普通属性等级直接累加到第二项基本数值。|item_address
01288|item_apply_first_bonus_five|按强化属性等级乘五更新第一项派生加成。|item_address
012a4|item_apply_second_bonus_five|按强化属性等级乘五更新第二项派生加成。|item_address
012c0|item_apply_primary_special_bonus_direct|将特殊属性等级直接累加到第一项特殊加成。|item_address
012d4|item_apply_primary_grade_direct|将普通属性等级直接累加到第一项基本数值。|item_address
012e8|item_apply_first_bonus_five|按强化属性等级乘五更新第一项派生加成。|item_address
01304|item_apply_primary_special_bonus_direct|将特殊属性等级直接累加到第一项特殊加成。|item_address
01318|item_apply_primary_grade_tripled|将基本值与普通属性等级之和乘三后写回。|item_address
01334|item_apply_first_bonus_five|按强化属性等级乘五更新第一项派生加成。|item_address
01350|item_apply_primary_special_bonus_direct|将特殊属性等级直接累加到第一项特殊加成。|item_address
01364|item_apply_primary_grade_tripled|将基本值与普通属性等级之和乘三后写回。|item_address
01380|item_apply_first_bonus_five|按强化属性等级乘五更新第一项派生加成。|item_address
0139c|item_apply_primary_special_bonus_direct|将特殊属性等级直接累加到第一项特殊加成。|item_address
''')

# Game-specific stat names come from the corresponding on-screen item labels,
# rather than assuming that every fantasy RPG uses strength/mana/stamina.
for old, new_name, summary in [
    ('game_83c001a0', 'actor_rebuild_spirit_attack', '根据武器、灵气点和基础攻击重算灵气攻击上下界。'),
    ('game_83c06d38', 'actor_rebuild_skill_attack', '根据武器、技能点和基础攻击重算技能攻击上下界。'),
    ('game_83c071a4', 'actor_rebuild_max_spirit', '根据灵气点和等级重算最大灵气值。'),
    ('game_83c071cc', 'actor_rebuild_max_skill', '根据技能点和等级重算最大技能值。'),
    ('game_83c4b93c', 'equipment_spirit_requirement_met', '校验装备需要的角色灵气点。'),
    ('game_83c4b994', 'equipment_skill_requirement_met', '校验装备需要的角色技能点。'),
]:
    FUNCTIONS[old].update(name=new_name, summary=summary)


def reviewed(key, *, name=None, module=None, summary=None, parameters=None):
    old='game_83c'+key if len(key)==5 else key
    for field,value in [('name',name),('module',module),('summary',summary)]:
        if value is not None:FUNCTIONS[old][field]=value
    if parameters is not None:FUNCTIONS[old]['parameters']=parameters.split(',') if parameters else []


# Interface review: distinguish IDs, buffers, coordinates and output records.
reviewed('1c53c',name='settings_key_is_unassigned',summary='在十七项键位表中检查指定键码是否尚未分配。')
reviewed('1cfe0',name='image_count_grid_frames',summary='解码图像尺寸，计算按指定帧宽和帧高划分后的帧数。')
reviewed('1e098',name='item_extra_record_get',summary='按动态物品编号取得对应的附加记录。')
reviewed('1e0b0',name='item_extra_record_allocate',summary='分配并清空一条八十六字节的动态物品附加记录。')
reviewed('07e84',name='actor_refresh_quick_items',summary='从背包中查找恢复类物品，更新角色的快捷使用物品。')
reviewed('0b9e0',name='player_draw_transition_effect',module='world/rendering',summary='推进玩家转场效果的组合图片帧，并释放过期帧缓存。')
reviewed('0ddc8',name='enemy_roll_spawn_parameters',summary='生成敌人刷新所需的资源、位置、动作和范围参数。')
reviewed('10f90',name='direction_between_world_points',module='world/geometry',summary='根据两个世界坐标的差值返回八方向编号。')
reviewed('11024',name='direction_between_tiles',module='world/geometry',summary='根据交错瓦片邻接关系返回八方向编号。')
reviewed('2c598',name='map_tile_to_world',summary='将交错等距瓦片坐标转换为世界像素坐标。')
reviewed('2ed10',name='world_draw_sprite_group',module='world/rendering',summary='解析组合图片帧中的子图片，裁剪后绘制到目标画布。')
reviewed('1d568',name='item_roll_stat_range',summary='按原分布模式在属性取值区间内采样整数。')
reviewed('16224',name='text_last_character_width',summary='按 GBK 字节序列计算末尾字符占用的一或两个字节。')
reviewed('16288',name='rectangles_have_corner_overlap',summary='按原角点判断规则检测两个矩形的覆盖关系。')
reviewed('41038',name='inventory_find_matching_item',module='items/inventory',summary='选择容器后按类别、子类和等级查找物品槽。')
reviewed('410c0',name='inventory_find_matching_record',module='items/inventory',summary='在物品记录数组中按定义字段筛选匹配槽位。')
reviewed('4ae8c',name='inventory_remove_record_quantity',summary='扣除指定记录中的物品数量，清空时压缩记录并回收物品资源。')
reviewed('4b244',name='actor_has_item',summary='检查角色的背包、另一物品容器及装备槽中是否持有指定物品。')
reviewed('4b9ec',name='shop_buy_item',summary='校验商店槽位、库存和金钱，把商品加入背包并扣款。')
reviewed('493a0',name='loot_queue_add_item',module='world/loot',summary='将掉落物品加入二十项待显示列表，已有物品可累加数量。')
reviewed('494d0',name='loot_queue_find_empty',module='world/loot',summary='查找掉落列表中的第一个空槽。')
reviewed('4950c',name='loot_queue_find_item',module='world/loot',summary='按物品编号查找掉落列表中的槽位。')
reviewed('49554',name='loot_queue_remove_obsolete',module='world/loot',summary='移除失效的掉落记录，为新物品释放列表空间。')

PARAMETER_REVIEW = '''
1c53c|key_bindings,key_code
17d94|event
18300|event
186dc|event
187a8|
19fd0|
1a77c|slot_index
1abcc|slot_index,level_out,appearance_out,actor_kind_out
33f6c|file_handle,load_flags
34aa4|slot_index
resource_load|resource_id,byte_count_out
resource_allocate|byte_count
resource_read|resource_id,file_offset,byte_count
resource_draw_blended|resource_id,destination_x,destination_y,width,height,source_x,source_y,canvas,draw_flags,opacity
1c9b0|resource_id,frame_width,frame_height,frame_index,destination_x,destination_y,canvas,draw_flags
1ccc4|resource_id,frame_width,frame_height,frame_index,destination_x,destination_y,canvas,draw_flags,opacity
1cfe0|resource_id,frame_width,frame_height,decode_flags
1e098|item_id
1e0b0|
3b960|sound_state,world_position
3bf3c|effect_id,sample_index,channel_cursor,enabled
3c2ac|sample_group,sample_index,resource_id
3c4e0|effect_id,item_definition,source_flags,channel_cursor
3c664|volume
12e04|left,top,right,bottom,text,font_kind
136ac|wait_mode
13760|wait_ticks
1382c|wait_mode
13910|message,delay_ticks,wait_mode
1560c|
ui_draw_tooltip|left,top,right,bottom,text,canvas
16088|x,y,value,digit_resource,digit_width,render_flags,digit_count,digit_height,fixed_width,canvas
16224|text
16288|first_rectangle,second_rectangle
163bc|actor_id
15cd8|
15d9c|slot_index,path_buffer
0785c|actor_address
07e84|actor_address
09984|npc_address,tile_column,tile_row
0b814|
0b9e0|
0bc80|actor_slot
0be78|actor_slot,enemy_slot,attack_kind
0bed8|actor_slot,enemy_address,damage,hit_chance
0c060|actor_slot,enemy_address
0c2b0|actor_slot
0c4c4|actor_slot
0d8c8|actor_slot
0cce8|enemy_slot,attack_kind
0d060|actor_slot,enemy_slot,attack_kind
0d0c8|actor_slot,attacker_address,damage,hit_chance
0d654|
0ddc8|resource_id_out,x_out,y_out,direction_out,action_out,flags_out,appearance_out,script_id_out,interaction_id_out,level_out,range_x_out,range_y_out
0f900|enemy_slot,target_x_out,target_y_out
10c70|enemy_slot,target_column,target_row
10f90|source_x,source_y,target_x,target_y
11024|source_column,source_row,target_column,target_row
1136c|
11554|
118cc|
2bbb0|viewport_x,viewport_y
2c100|viewport_x,viewport_y
2c598|column,row,world_x_out,world_y_out
22cac|viewport_x,viewport_y
2ba84|
2de94|
2ed10|resource_id,x,y,frame_index,canvas
2c5e0|actor_slot,movement_mode
2cce0|actor_slot,target_x_out,target_y_out
2d2d0|actor_slot,target_column,target_row,direction
2da90|source_column,source_row,target_column,target_row,entity_slot,entity_kind
2dbc4|column,row
2dc40|column,row
2e3c0|
2e5a0|entity_slot,entity_kind,column,row
317f0|source_column,source_row,target_column,target_row,path_out,path_count_out,entity_kind
3215c|column,row,search_nodes,parent_node,entity_kind
323f8|search_node
325c0|column,row,search_nodes,entity_kind
329bc|target_node,search_nodes,path_out,path_count_out,entity_kind
23f10|actor_address
26200|actor_address,previous_skill_id,new_skill_id,show_message
3144c|source_x,source_y,target_x,target_y
15564|
35ccc|dialog_id,layout_resource,text,response_data
36898|dialog_mode,dialog_id,option_id,dialog_data
3796c|enabled,resource_id
1e280|actor_address,item_id,offer_price,trade_record
1ecc4|item_id,quantity,price,canvas,offer_id,trade_record,button_state,dialog_mode
1fc9c|item_id,quantity,trade_flags
1ffac|item_id_out,quantity_out,trade_flags,price_out,trade_record,offer_id,response_out
21b34|trade_record
21c88|actor_address,item_id,trade_flags
1d568|minimum,maximum,distribution
42bfc|id_bitmap,item_id
494d0|
4950c|item_id
49554|
4ae8c|item_records,capacity,slot_index,item_id,quantity
4b244|item_id
4b9ec|actor_address,item_id,shop_slot,shop_index
48f4c|actor_address,item_definition,container_kind
49000|actor_address,item_id,container_kind
42d24|actor_address
44cd0|actor_address
468d0|actor_address,shop_index
48244|x,y,width,height,item_id,canvas,detail_mode,page,quantity,show_quantity
4852c|item_records,capacity,first_slot,canvas
486f8|item_records,capacity,first_slot,canvas
488c4|item_records,capacity,first_slot,canvas
48a90|item_records,capacity,first_slot,canvas
48c5c|item_records,capacity,first_slot,canvas
4aa14|slot_index,container_kind
4b640|item_records,slot_index
4bc34|draw_enabled,item_id,canvas,left,top,right,bottom,detail_mode,page,line_offset
50ac8|
3e7b0|actor_address
3fa90|item_records,capacity,first_slot,canvas
3fc5c|actor_address,container_kind,item_definition,item_id,upgrade_kind
3fd44|actor_address,container_kind,item_definition,item_id
400d4|actor_address,container_kind,item_definition,item_id
403ac|actor_address,container_kind,item_definition,item_id
40684|upgrade_kind,upgrade_result,record_kind,actor_address,container_kind,item_definition,item_id,water_count,wind_count,fire_count,earth_count,auxiliary_count
40960|actor_address,record_kind,extra_records,item_index,upgrade_kind,upgrade_result
40bc0|item_definition
40c20|actor_address,water_count,wind_count,fire_count,earth_count,auxiliary_count
40e14|actor_address,water_count,wind_count,fire_count,earth_count,auxiliary_count
41038|actor_address,container_kind,category,subtype,grade
410c0|item_records,capacity,category,subtype,grade
41298|actor_address,container_kind,item_definition,item_id,affix_kind
413b0|actor_address,container_kind,item_definition,item_id
4154c|actor_address,container_kind,item_definition,item_id
416f4|actor_address,container_kind,item_definition,item_id
41888|actor_address,container_kind,item_definition,item_id
41a24|actor_address,container_kind,item_definition,item_id
41bc0|affix_kind,record_kind,actor_address,container_kind,item_definition,item_id,water_count,wind_count,fire_count,earth_count,auxiliary_count
41ebc|actor_address,extra_records,item_index,affix_kind
4251c|actor_address,item_address
42ac4|item_address,affix_kind
42c30|actor_address,container_kind,default_slot
668bc|format_state,argument_cursor,end_pointer
66c38|value,format_state,output,end_pointer
66d74|value_low,value_high,format_state,output,end_pointer
674c8|value_low,value_high,digits,exponent_out,end_pointer
'''
for entry in PARAMETER_REVIEW.strip().splitlines():
    key,parameters=entry.split('|');reviewed(key,parameters=parameters)

reviewed('resource_draw',parameters='resource_id,destination_x,destination_y,width,height,source_x,source_y,canvas,draw_flags')
reviewed('ui_draw_tooltip',parameters='left,top,width,height,text,canvas')
reviewed('1a9d8',parameters='save_path,actor_buffer')
reviewed('2d0a0',name='direction_to_tile_delta',module='world/geometry',
         summary='将八方向编号转换为交错瓦片坐标增量。',parameters='direction,column_delta_out,row_delta_out')
reviewed('2d138',name='direction_to_pixel_step',module='world/geometry',
         summary='将朝向和移动模式转换为一个更新步的像素增量。',parameters='direction,delta_x_out,delta_y_out,movement_mode')
reviewed('40bc0',name='item_upgrade_allowed',summary='校验物品类别和可升级标志，不满足时显示提示。')
