# 60 FPS 角色动作播放

角色与怪物使用额外的 RIFE 中间姿势，原游戏动作索引、位移、寻路、命中、冷却和存档字段保持不变。原逻辑仍使用 30ms 计时；显示层在默认 60 FPS 的呈现时钟中选择姿势。它不会为了增加动画帧数而多运行战斗逻辑。

## 素材链路与覆盖

`bake_actor_animations.py` 从 type-4 运行时描述符读取角色格子和锚点，按角色／方向处理。RGB 为当前接受的高清 RGBA 在对比背景上的合成，依次运行 ComfyUI 官方 `FrameInterpolate`（RIFE v4.26，4 倍）和 `SAM3_VideoTrack`（SAM 3.1）。首帧用完整高清主体蒙版引导后续视频记忆，不逐帧套用旧蒙版，不放大原低清 alpha。

生成帧再做受限的透明边缘覆盖率细化：只处理距可靠不透明核心 6 像素以内、RGB 符合前景／背景颜色线的边缘。不确定内部、无可靠核心的细脚和刀刃保持原样。原关键帧仍使用已接受的高清 PNG；新增帧保存为独立 PNG。

105 套 type-4 角色共有 721 个方向：2 套 21 格英雄、74 套 8 格怪物、11 套 11 格 NPC、17 套 3 格 NPC，以及 1 套 17 格角色。单格死亡／受击图保留原图；不把死亡姿势拼进循环。行走末帧接回首帧；攻击不闭环。批处理内部为了保持同一主体的视频上下文会生成相邻动作之间的过渡，但这些跨动作中间帧全部丢弃，不能入游戏包。

批处理完成不等于全部候选可用。面积、连通性和新出现的背景色内部区域用于筛查，另保留人工发现的断剑／断腕反例。缺陷相位使用时间上最近的合格姿势，等距时取较早的姿势；仅当整段没有合格中间姿势或存在人工整段否决时保留原关键姿势。回退使用完整 PNG，不重新拼接身体部分。具体覆盖、隔离原因与待处理项以 `assets/mission-animations/profile.json` 和打包后的 `manifest.json` 为准，不将数值通过称为全量美术验收。

## 原生播放

`game/world/presentation.c` 在真实逻辑更新结束后观察英雄、怪物、NPC 的动作，不改写动作字段。`platform/actor_animation.c` 记录两次实际姿势变化之间的时长，绘制时沿上一段真实变化选择中间姿势。多 tick 停留的动作继续在同一实际间隔内细分；这不保证原本长时间停留的姿势每个显示帧都不同。

方向／动作变化、换地图、暂停恢复或资源替换会清除历史，避免跨方向和跨动作插值。位置仍使用原来的一个逻辑步延迟，姿势使用上一段实际姿势间隔；视频素材不会改变伤害触发时刻。鼠标选怪使用最后显示时刻的同一个中间姿势 alpha，寻路和近战判定仍读取真实世界坐标。

`platform/animation_pack.c` 按需解码 `.h1an` 中的一张稀疏 ARGB 图格，不加载完整动画图集。中间姿势和原关键帧共用有界 CPU LRU；GPU 缓存使用独立的子帧编号，避免将多个中间姿势误缓存成同一张图。没有动画包或整个间隔被隔离时自动使用原图。逐相位回退标记保存在母版 profile 和包清单中。

逻辑尺寸、实体锚点、纹理像素尺寸和输出分辨率分别保存。动画像素可以与原关键帧像素尺寸不同，例如把中间素材换成更高分辨率，无需改变原实体占地和输入坐标。

## 编辑与普通回包

接受的 PNG 母版与 `profile.json` 位于 `assets/mission-animations/`，打包不依赖模型、ComfyUI 或 GPU：

```powershell
python h1-mission-pc/tools/pack_actor_animations.py --profile assets/mission-animations/profile.json --out data/textures/animations
```

编辑 PNG 后，可显式接受新内容与统一画布尺寸再回包：

```powershell
python h1-mission-pc/tools/pack_actor_animations.py --profile assets/mission-animations/profile.json --resources 3001 --refresh-hashes --out data/textures/animations
```

同一角色全部中间帧使用同一物理画布，保留完整锚点留白；工具会核对尺寸与图格，不能把单张图片裁小后冒充原全画布。`.h1an` 头包含逻辑尺寸、物理尺寸、原网格、插帧倍率和前后姿势对；每帧使用透明跨度／原始 ARGB 跨度编码，不降低颜色精度。32 位文件偏移、目录范围和每条压缩指令均检查边界。

`package.py` 已递归复制构建目录的 `data/textures/`，其 `animations/` 子目录会随正常打包一起分发。

## 开发与验证边界

- `bake_actor_animations.py`：实际 RIFE → SAM 批处理，保存 prompt ID 和源图指纹，可恢复已完成任务。
- `audit_actor_animations.py`：边缘细化和独立的筛查记录，不改模型原始输出。
- `select_actor_animation_frames.py`：保留可用中间姿势，仅替换坏相位，检查选择不会逆转动作时间。
- `publish_actor_animations.py`：将完成并审核的角色发布为可编辑 PNG 母版。
- `pack_actor_animations.py`：工作目录或 PNG profile 普通回包。
- `review_baked_animations.py`：原帧／三个中间帧／原帧的等比例检查图。

已针对格式、透明通道、分辨率独立、缓存身份、边界错误、30ms／60ms 姿势节拍与切换恢复建立原生检查；边缘细化另外检查重合成误差和细肢体保留。真实 Windows GPU 游戏需另外验证实际载入中间帧、NPC／怪物、UI 返回和稳态帧率；运行证据与最终覆盖记录位于 `h1-mission-pc/evidence/actor-animation/`。

原生模型链可导入 [界面工作流](../workflows/mission-rife-sam31-actor.json) 或 [API JSON](../workflows/mission-rife-sam31-actor.api.json)。示例输入位于 assets/experiments/actor60/input；将 RGB APNG 和首帧蒙版分别复制到 ComfyUI/input/mission-rife-sam-hero-walk.png、mission-rife-sam-first-mask.png。批处理采用相同原生节点链；示例文件只做节点结构／插槽校验，未为文档重复执行模型。边缘细化和坏相位筛查在模型输出后由上述工具完成。


## 本轮接入验收

全部 105 套／721 个方向已处理。原始模型输出的 4,971 条动作间隔共有 14,913 个候选相位；按安全相位选择后导出 14,481 张播放相位 PNG，其中 853 个相位复用最近的合格姿势（265 个使用原关键帧），144 个完整间隔保持原关键姿势。该记录表示处理覆盖和自动／抽样筛查结果，不是对每张图片的人工解剖学验收。

同一 2560×1440、175% 地图视野、隔离存档和输入，窗口使用 Windows GPU。模型、细化和打包均停止后，旧版与新版在十秒稳态窗口内都完成 600 次实际窗口提交，平均约 60 FPS；新版提交间隔 P95 为 20.48ms，旧版为 21.70ms。单次对比未见稳定帧率下降，不将其解释为普遍提速或所有场景的帧率保证。`DISPLAY` 计数在真实 SDL 提交完成后测量，30ms 的玩法事件不被当成显示帧率。

原生 21 项检查通过，后续动作状态边界变化补测相关项目；另有透明边缘三项检查、可编辑 profile 回包一致性、不同物理分辨率的回包，以及 Windows GPU 的三种视野、菜单返回、地图切换等 8 项验收。详细版本与证据见 `h1-mission-pc/evidence/actor-animation/`。
