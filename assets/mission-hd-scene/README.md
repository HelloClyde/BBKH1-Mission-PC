# 2K 场景、主角与 NPC 动画母版

`profile.json` 覆盖 446 张图集：397 张静态场景、31 套完整朝向的角色身体及 18 套独立 NPC 阴影。静态图包含 2,468 个去重 RGBA PNG，角色包含 1,419 个可编辑姿势槽 PNG。保留原图格排列、逻辑尺寸、空槽和落点；目标画布为 2560×1440。`complete` 仅表示该范围的打包输入齐全，不代表全游戏或所有素材已通过人工美术验收。

| 唯一帧数 | 实际处理 |
| ---: | --- |
| 2,130 | 已缓存 SeedVR RGB + 新推理的 BiRefNet alpha |
| 2 | 已确认的 FLUX.2 Klein Tile 树木、新 BiRefNet 遮罩与原图配色 Color Match |
| 168 | 原地表图格保持 5 帧的 SeedVR，使用中间帧和固定地形几何 alpha |
| 36 | SeedVR 不透明 RGB |
| 85 | 原形状素材重采样 |
| 21 | 原 UI 联合 RGBA 重采样，保留文字和细边 |
| 2 | 原款退出菜单的 SeedVR RGB，保留原雕花和文字 |
| 15 | 原柔光透明素材保留 |
| 5 | 新抠图轮廓检查失败，原 RGBA 回退 |
| 1 | 已评审的 GPT Image 水面投影素材 |
| 3 | 先前已接受的原生 RGBA 静帧缓存 |

`sources.json` 记录逐帧方法、轮廓交并比、面积比及作业 ID；`jobs/` 保存初始静态批次实际提交的 BiRefNet 图和输出哈希；`source-identity.json` 保存上游计划、源素材指纹及模型信息；`cached-reviews.json` 保留四个特殊缓存的先前检查。初始静态批次没有执行 Qwen；后续树木 1036 使用了 Qwen 中间图作白底参考，再经过 FLUX.2 Tile、新遮罩和校色。实际图见 `tree-jobs/`，原生 Qwen 中间图不是运行时替换素材。

`actors/` 保存男女主角、一种敌人及 28 套 NPC 的全部 129 张朝向动作表、1,419 个姿势槽；`actor-jobs/` 保存实际 SeedVR/BiRefNet 作业，`actor-completion.json` 记录接入及男主白剑光的新 RGB alpha 补正。`shadows/` 保存 18 套原阴影的 RGBA 联合重采样，不能计为 AI 超分。NPC 清单、完成检查及透明轮廓测量另存于 `npc-coverage.json`、`npc-alpha-review.json`。`ground-held-jobs/` 保存 168 份实际静态保持帧图和输出哈希，关联 7 张图集、1,073 个原资源槽。没有收录被否定的新生成路面或代码重绘菜单。

生成的新 RGB 使用新推理的 alpha。源 alpha 仅用于输入合成、矩形放置、配色采样和离线比较，不放大套回新 RGB。初始批次以 IoU < 0.7 或面积比不在 0.65～1.5 时联合保留原 RGBA；这种粗筛不能代替视觉检查，对细碎树叶也不够严格。树木后续采用整图／分块 BiRefNet 和新 RGB 白底边缘校正，见 `tree-completion.json`。Color Match 保留这份新 alpha 的每个字节。

静态范围选择资源 ID < 3000 或 8000～8999，排除已由 C 绘制接管的 17；身体另加入 3001、3100、3181 及全部 28 套城镇／剧情 NPC 的完整方向表。其余 74 套敌人、部分效果和字体尚未全量高清化；没有混入只有一个方向完成的角色。

重新打包无需 ComfyUI：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out build/scene-data
```

`.h1tx` 为原始纹理产物，不入 Git。运行时逐格加载并回收缓存。PNG 母版可直接编辑，随后重新打包；详细运行、重建和验收见 [补齐版说明](../../docs/hd-completion.md) 与 [NPC 说明](../../docs/npc-assets.md)。

两种树的实际模型图、白底输入、RGB、遮罩和校色前 RGBA 保存在 `tree-jobs/01007/`、`tree-jobs/01036/`。配色复现与实际游戏验收见 [树木替换说明](../../docs/tree-detail.md)。其余 2,466 个静态唯一帧、角色和阴影沿用原来的方法。
