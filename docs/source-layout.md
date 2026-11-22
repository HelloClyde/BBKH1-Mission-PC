# 源码模块与命名约定

默认工程编译 `h1-mission-pc/native/` 中维护的 C 模块，不运行离线恢复工具。

| 目录 | 职责 |
| --- | --- |
| `app/main.c` | 数据区初始化、SDL 宿主启动、游戏入口、退出清理和截图导出 |
| `game/core/` | 初始化、配置、事件及地图会话循环 |
| `game/character/` | 角色属性、装备加成、升级与恢复 |
| `game/combat/` | 玩家攻击、敌人行为、伤害结算 |
| `game/world/` | 地图加载、坐标几何、移动、寻路、遮挡排序、NPC 和掉落 |
| `game/items/`、`game/skills/` | 背包、装备、合成、物品生成与技能学习、施放、效果 |
| `game/ui/` | 标题、角色创建、状态、背包、任务、对话、设置和存档选择 |
| `game/script/` | 剧情脚本执行、流程与场景指令 |
| `game/resources/` | 资源索引、缓存、图片及数据记录 |
| `game/persistence/` | 存档格式、读写与恢复 |
| `game/audio/`、`game/network/` | 游戏声音控制与原交易流程；无线硬件通信仍未实现 |
| `platform/` | SDL 图形、音频、输入、文件、内存及接口表；`display` 管理画布配置和坐标，`bitmap` 采样图格，`textures` 管理独立尺寸纹理与缓存；`terrain` 管理世界坐标连续地表、64 MiB 分块缓存及后台预取 |
| `runtime/` | 字符串、格式化、软浮点、数学和多精度算法 |
| `compat/` | 原数据地址、标量位操作和初始常量，不含指令执行器 |

首次整理把可达的 624 个原函数整理成 602 个有职责名称的函数，分布于 55 个模块；22 个函数与已有实现完全相同，因此共用实现。排除 63 个入口不可达的函数；分析包含函数取址引用，初始化数据中也未找到这些函数的入口指针。原始对应表在 `h1-mission-pc/tools/native-name-map.json`，迁移记录在 `h1-mission-pc/evidence/source-layout.json`。旧版源码可从 Git 历史取得。

后续维护增加 `game/ui/character_numbers.[ch]`，将完整的等级坐标读取集中到一个有回归验证的接口。`game/combat/targeting.[ch]` 集中管理近战范围、接近后的朝向和精灵点击选择；`game/world/presentation.[ch]` 管理显示插值与真实坐标还原。当前游戏与数学运行库为 59 个模块。`platform/gpu_scene.[ch]` 管理有界 GPU 场景和界面合成；`platform/fonts.[ch]` 管理高清字形；`platform/terrain.[ch]` 管理连续地表。当前源码检查覆盖 854 个带注释的维护函数，最新检查见 `h1-mission-pc/evidence/rendering-60fps/source-layout.txt`；早期地表验证保留在 `h1-mission-pc/evidence/terrain-surface-validation.json`。

例如，`actor_rebuild_spirit_attack(actor_address)` 使用 `ActorRecord.spirit_points`、`attack_min` 和 `spirit_attack_max` 等字段；`resource_load(resource_id, byte_count_out)` 负责资源缓存；`savegame_load(save_path)` 负责存档恢复。原来的 `game_83c...`、`param_N`、`uVarN` 不再出现在维护的实现中。模块头文件只声明跨模块接口，私有辅助函数使用 `static`。函数注释说明用途，关键接口补充参数、输出与状态影响。

`game/character/actor_record.h` 用结构表达已确认的角色字段，并检查记录长度及关键偏移。未确认用途的字节明确保留为 `reserved_*`，其他仍在研究的数据别名留在 `compat/data_layout.h`；不能把这些兼容字段理解为全部游戏数据结构均已恢复。模块内仍有恢复算法的位运算和复用临时值，后续修改应结合业务行为继续细化。

新增函数使用“对象或模块 + 动作”名称，变量表达业务对象、单位、索引或算法角色。保留数值算法中的位级行为；不要为简化表达而更改符号扩展、截断、溢出或软浮点舍入顺序。原 API 的输出记录使用显式结构或带偏移检查的局部视图，禁止依赖不同 C 局部变量恰好连续。

`modules.cmake` 显式列出源文件；游戏、数学运行库和 SDL 平台分别编译。统一格式使用仓库 `.clang-format`，本次使用 clang-format 19.1.7。执行 `python h1-mission-pc/tools/check_source_layout.py` 可检查文件清单、模块头文件、遗留命名和函数注释。

`organize_native.py`、`organize_platform.py` 是一次迁移的分析工具；当前代码还经过人工整理。它们与 `emit_native_*.py` 均要求显式指定空的临时输出目录，并拒绝写入维护的 `native/`，不可用来重新生成并覆盖现有模块。
