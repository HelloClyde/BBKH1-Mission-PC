# 城镇与剧情 NPC 高清素材

NPC 清单来自实际 type-4 外观描述和 type-2 脚本的 NPC 创建指令。它包含 28 套身体图集：11 套八方向待机／行走角色，17 套固定方向角色，共 105 张朝向动作表、1,019 个原始身体姿势槽。脚本中的 39 处有效引用关联 26 套身体；另外两套间接选择或未使用的外观变体 3066、3149 也纳入检查。此范围不包含其余 74 套尚未高清化的敌人。

| 身体图集 ID |
| --- |
| 3005、3009、3025、3029、3037、3041、3061、3066、3071、3076 |
| 3086、3091、3096、3110、3112、3116、3121、3126、3131、3140 |
| 3143、3146、3149、3152、3155、3158、3161、3164 |

欧灵使用身体 3143、阴影 3144。其他 NPC 也按完整身体图集处理，不因当前截图只看见一个方向而只替换该方向。固定方向 NPC 保留原来的三个待机姿势，不补造其他朝向。

## 恢复与打包

身体沿用[视频 SeedVR 与 BiRefNet](temporal-assets.md)：同一角色、同一方向的完整原动作表进入一个视频上下文，每姿势保持四帧，取保持区中间帧。SeedVR 恢复 RGB，BiRefNet 从新 RGB 推理 alpha，再去除灰底混色并按固定几何放回原画布。不执行 Qwen、imagegen 或设计重绘，不把原 mask 放大后套到新 RGB。

18 套独立阴影只对原 RGBA 联合重采样，保留透明渐变和原有投影形状；这不是 AI 恢复。身体与阴影仍保留原始逻辑尺寸、锚点、朝向、姿势索引和播放时序。物理尺寸按 profile 的输出密度计算；2560×1440 下，120×120 的逻辑身体帧对应 640×635 物理像素。

```powershell
python h1-mission-pc/tools/upscale_animations.py --assets assets/mission `
  --out D:/H1-NPC-Temporal --comfy-input E:/ComfyUI/input --phase run `
  --resources 3005 3009 3025 3029 3037 3041 3061 3066 3071 3076 `
    3086 3091 3096 3110 3112 3116 3121 3126 3131 3140 `
    3143 3146 3149 3152 3155 3158 3161 3164 `
  --priority 3143 --hold 4 --width 2560 --height 1440

python h1-mission-pc/tools/prepare_hd_completion.py `
  --base assets/mission-hd-scene --out build/npc-candidate `
  --temporal D:/H1-NPC-Temporal --include-shadows `
  --resources 3005 3009 3025 3029 3037 3041 3061 3066 3071 3076 `
    3086 3091 3096 3110 3112 3116 3121 3126 3131 3140 `
    3143 3146 3149 3152 3155 3158 3161 3164
```

模型结果必须先做轮廓和外观检查，再作为可打包母版；作业完成不等于美术通过。透明度比较只用于发现空帧、主体或道具丢失，不作为替换 alpha。旧角色完成记录在合并时保留，重复合并同一角色不会重复累计方向数。

检查所有 NPC 的每个原方向／姿势、新 RGBA 尺寸及原生纹理完整性：

```powershell
python h1-mission-pc/tools/audit_npcs.py --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json `
  --runtime /path/to/game/data --out build/npc-coverage.json --check
```

缺整套、缺朝向、缺姿势、低清原图占位、原生文件缺失或截断都会使检查失败。首次检查正确报告 0/28，不能把只有主角高清的运行包当作 NPC 齐全。

已提供 PNG 母版，重新打包不需要 ComfyUI。现有运行包只增补这 28 套身体和 18 套阴影可用：

```powershell
python h1-mission-pc/tools/install_npc_textures.py --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --data /path/to/game/data
```

安装器先核对原始 DataLib/index、检查完整 NPC 覆盖，再在临时目录构建全部 46 个纹理后替换对应 ID；不写存档。完整打包仍使用 `asset_tool.py pack`。正在运行的游戏需要保存退出并重新启动，才能清除进程中的旧纹理／缺失缓存。

## 实机程序验证

`verify_npc_runtime.py` 要求显式提供 NPC 附近的私有测试存档，在新目录中复制存档并运行真实 SDL 程序：

```powershell
python h1-mission-pc/tools/verify_npc_runtime.py --game /path/to/game `
  --profile assets/mission-hd-scene/profile.json `
  --save-fixture /path/to/private-npc-test.lysav `
  --run-dir /path/to/new-npc-check --desktop
```

测试检查欧灵身体／阴影实际加载、短距离移动、绘图越界、漏绘待定对象、画布尺寸及私有存档未被修改。所有 NPC 的离线完整性检查与当前地图的真实程序验证分别记录，不能把当前地图测试称为全剧情逐场景验收。测试存档不入仓库。

## 本轮结果

- NPC 完整性检查 **28/28**：105 张朝向动作表、1,019 个身体姿势槽，以及 18 套阴影的 649 个原始图格。没有只完成一个朝向的 NPC 或低清身体占位。
- 全部 1,019 帧的空帧／透明轮廓检查通过；最低轮廓 IoU 为 0.907，面积比为 0.943～1.044。源 alpha 只用于比较，没有套回恢复后的 RGB。
- 已对照全部 28 套 NPC 的原图与多个姿势，并抽查 11 套移动 NPC 的全部八方向。商人 3161 的药瓶和原本带网格花纹的摊布保留；没有把原花纹误判为透明背景而删除。
- Windows SDL 实际读档和移动两项通过。欧灵身体 3143 与阴影 3144 正确加载，实际渲染了身体索引 33～35；没有 `RENDER_PENDING` 或 `BITMAP_OUTSIDE`，画布为 2560×1440，私有测试存档未改变。此处实际运行的是欧灵所在场景，其他 NPC 的完整性及外观为离线检查。
- 素材合并／阴影检查 4/4、NPC 引用及缺失检测检查 2/2 通过。原生 C 程序未改动，复用此前图形／分辨率和主角、菜单、地表验证。
- 已更新现用 2K 包：446 个 H1TX，8,449,924,936 字节。新增的 46 个身体／阴影纹理与 Windows 测试目录逐项哈希相同；原 DataLib/index 验证一致，现有一个存档文件更新前后哈希相同。

机器记录见 [NPC 运行与安装证据](../h1-mission-pc/evidence/npc-completion-validation.json)、[全清单覆盖记录](../assets/mission-hd-scene/npc-coverage.json) 和 [透明轮廓结果](../assets/mission-hd-scene/npc-alpha-review.json)。图像检查与轮廓指标不等于逐帧或全剧情美术保证。

下面两张是相同位置的实际游戏画面：

![欧灵原素材](screenshots/npc-ouling-before.jpg)
![欧灵高清素材](screenshots/npc-ouling-after.jpg)

下面是 PNG 母版预览，不是实际游戏录像；额外模型上下文帧没有加入游戏：

![全部 28 套 NPC 的动作母版预览](screenshots/npc-all-28-animation.gif)
