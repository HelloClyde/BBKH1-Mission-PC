# 2K 完整游戏素材母版

`profile.json` 现在覆盖 1,232 项纹理：原始 1,233 张图像中的17号数字由原生C绘制，其余全部接入。本轮新增786项并重做127项，共913项均有真实SeedVR作业，319项既有确认素材保留。原图格、逻辑尺寸、动作顺序和锚点不变；物理像素尺寸与输出分辨率分别配置，当前目标为2560×1440。母版、实际作业和接受记录在 `completion/`；普通回包只读PNG。详见 [遗漏素材补齐](../../docs/asset-omission-completion.md)。

下面的表格保留原446项批次的处理历史，随后重做项以当前 `sources.json` 和 `completion/acceptance.json` 为准；`profile-before-omissions.json`、`sources-before-omissions.json` 保存本轮起点。

| 唯一帧数 | 实际处理 |
| ---: | --- |
| 1,820 | 已缓存 SeedVR RGB + 新推理的 BiRefNet alpha |
| 27 | 新增 FLUX.2 Klein 空间 Tile 树木、新整图／分块 BiRefNet 遮罩与原图配色 |
| 2 | 逐字节保留的原先已确认 Tile 树木 1007、1036 |
| 1 | 同几何树木配色变体复用已确认 Tile RGB／新 alpha，再匹配自己的原配色 |
| 2 | 树石组合：新推理的保形结构和 alpha，融合限定的 Tile 亮度细节，再匹配原配色 |
| 450 | 实际地图邻接上下文，RealESRGAN 保形结构 + FLUX.2 有界亮度细节 + 原图配色 + 固定地形几何 alpha |
| 35 | SeedVR 不透明 RGB |
| 85 | 原形状素材重采样 |
| 16 | 原 UI 去字后 SeedVR、新白底 RGB 透明区、原配色与高清固定字 |
| 1 | 物品 HUD11：完整原图含原字直接 SeedVR，新留白 RGB 外轮廓；无贴字或额外校色 |
| 2 | 两页传送书：完整原图含原字直接 SeedVR、新灰底 RGB 透明边缘；不去字、不贴字 |
| 1 | 原结尾的 14 行文字按原内容及行区域重新排字 |
| 1 | 原三层倒角物品框的代码抗锯齿重绘，中心透明 |
| 2 | 原款退出菜单的 SeedVR RGB，保留原雕花和文字 |
| 15 | 原柔光透明素材保留 |
| 5 | 新抠图轮廓检查失败，原 RGBA 回退 |
| 1 | 已评审的 GPT Image 水面投影素材 |
| 2 | 先前已接受的原生 RGBA 静帧缓存 |

`sources.json` 记录逐帧方法、轮廓交并比、面积比及作业 ID；`jobs/` 保存初始静态批次实际提交的 BiRefNet 图和输出哈希；`source-identity.json` 保存上游计划、源素材指纹及模型信息；`cached-reviews.json` 保留四个特殊缓存的先前检查。初始静态批次没有执行 Qwen；后续树木 1036 使用了 Qwen 中间图作白底参考，再经过 FLUX.2 Tile、新遮罩和校色。实际图见 `tree-jobs/`，原生 Qwen 中间图不是运行时替换素材。

`actors/` 保存男女主角、一种敌人及 28 套 NPC 的全部 129 张朝向动作表、1,419 个姿势槽；`actor-jobs/` 保存实际 SeedVR/BiRefNet 作业，`actor-completion.json` 记录接入及男主白剑光的新 RGB alpha 补正。`shadows/` 保存18套旧阴影重采样的历史；当前这些阴影已由 `completion/` 中实际SeedVR结果替代。NPC 清单、完成检查及透明轮廓测量另存于 `npc-coverage.json`、`npc-alpha-review.json`。`ground-held-jobs/` 保留早先 168 份 SeedVR 保持帧的历史作业，现在这 168 张已纳入 450 张统一地表重导出。没有采用被否定的全新生成路面或代码重绘退出菜单。

`ground-context-jobs/`、`ground-init-jobs/` 保存后续 48 个实际地图邻接上下文的工作流与 RGB；最终地表以保形 CNN 结果为结构，仅融合有界的 FLUX 亮度细节。`ui-art-jobs/` 保存首轮 19 个 UI 精修作业；小框 61 的错误生成图未收录，拒绝原因在 `ui-rejected-trials.json`。`surface-completion.json` 记录 471 张母版对 31 张图集、2,601 个引用槽的覆盖，以及原图格和已接受树木、菜单、水面的保护哈希。模型身份在 `surface-model-identity.json`。

其中书页 45/46 的首轮 FLUX 纸面和旧字轮廓随后被用户否定，先由 `book-jobs/` 的纸面 SeedVR 与真实字体替换，随后按用户最终要求改为 `book-direct-jobs/` 的完整原图直接 SeedVR，不再去字或贴字。`ui-art-jobs/` 的这两份图仅保留为历史对照，当前方法以 `sources.json`、`book-completion.json` 为准；这 17 张 UI 随后也已被用户否定，当前已全部由原图 SeedVR 链路覆盖；实际输入、RGB 和图在 `seedvr-ui-jobs/`，接受及拒绝记录见 `seedvr-ui-completion.json`、`seedvr-ui-rejected-trials.json`。两页已在原游戏传送点实际打开并翻页，见 [书页修正说明](../../docs/book-ui.md)。

初始生成 RGB 使用新推理的 alpha。源 alpha 用于输入合成、矩形放置、配色采样和离线比较；新 UI 还使用原内部布局种子辅助新 RGB 白底连通区提取，固定地形则直接使用几何 alpha，不把旧 mask 放大套回生成图。初始批次以 IoU < 0.7 或面积比不在 0.65～1.5 时联合保留原 RGBA；这种粗筛不能代替视觉检查，对细碎树叶也不够严格。树木后续采用整图／分块 BiRefNet 和新 RGB 白底边缘校正，见 `tree-completion.json`。Color Match 保留这份新 alpha 的每个字节。

静态范围选择资源 ID < 3000 或 8000～8999，排除已由 C 绘制接管的 17；身体另加入 3001、3100、3181 及全部 28 套城镇／剧情 NPC 的完整方向表。该阶段未覆盖的74组敌人、其他图标和效果现已由 `completion/` 批次补齐；所有动作组按完整方向和姿势接入。动态字体已由原生 C 按配置画布大小光栅化，固定字体及许可位于 `../fonts/`。

重新打包无需 ComfyUI：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out build/scene-data
```

`ground-detail/` 另保存可编辑的 16 位草地细节 PNG、真实 SeedVR 输入／RGB／作业图及来源记录。新版 C 地表按世界坐标连续合成，避免逐菱形超分产生的色差和接缝；回包会自动生成额外约 4 MB 的 `terrain/grass-detail.h1td`。这份材质仅提供草地高频亮度，不改变上表 450 张母版的方法和计数。缺材质或不适用的图集自动沿用原绘制，详见 [连续地表](../../docs/terrain-surfaces.md)。

`.h1tx`、`.h1td` 为原始纹理产物，不入 Git。运行时逐格加载并回收缓存。PNG 母版可直接编辑，随后重新打包；详细运行、重建和验收见 [补齐版说明](../../docs/hd-completion.md) 与 [NPC 说明](../../docs/npc-assets.md)。

两种树的实际模型图、白底输入、RGB、遮罩和校色前 RGBA 保存在 `tree-jobs/01007/`、`tree-jobs/01036/`。配色复现与实际游戏验收见 [树木替换说明](../../docs/tree-detail.md)。后续地表、UI、高清字体与实际 Windows 验收见 [地表与界面说明](../../docs/surface-ui-detail.md)。角色和阴影沿用原来的方法。

树木家族随后补齐为 32 项，原先两项保留，新增 30 张母版。`tree-family-jobs/` 保存 29 个主要 RGB 作业及两张组合的额外细节来源，共 31 个本轮接受使用的独立 RGB 作业；1004 仅复用同几何结果再校色。新整图／分块遮罩和全部配色输入同时保留。两张树石组合保守融合细节，其增益小于其他直接 Tile 树木，不能据此声称每张图都有同等清晰度改善。流程、缓存复现与原地图检查边界见 [树木家族说明](../../docs/tree-family.md)，当前记录为 `tree-family-completion.json`；旧两树记录保留为历史。

17 张 UI 的原图 SeedVR 重做、精确文字与实际 Windows 验收见 [UI 修正说明](../../docs/seedvr-ui.md)。旧 `ui-art-jobs/` 不代表当前运行效果。

其中物品 HUD11 随后按原版细字和铭牌恢复，当前素材由 `hud-item-direct-jobs/00011/` 的完整原图直接 SeedVR 提供，详见 [物品 HUD 修正](../../docs/hud-item-panel.md)。其余 16 张保留。`seedvr-ui-completion.json` 中该项已更新，旧去字作业仅作历史对照。

传送书45/46当前保留原卷角与原字，完整原图直接SeedVR，详见 [直接超分说明](../../docs/book-ui.md)。`book-jobs/`仅保留上一轮去字后贴字的历史；当前输入在`book-direct-jobs/`。
