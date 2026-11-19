# 2K 静态场景试玩母版

`profile.json` 覆盖 397 张图集、2,468 个去重后的可编辑 RGBA PNG，保留全部图格排列、原逻辑尺寸和落点。目标画布为 2560×1440。空白格以 profile 中的 `solid` 表达。`complete` 仅表示该范围内的打包输入齐全，不表示全游戏或所有场景已通过人工美术验收。

| 唯一帧数 | 实际处理 |
| ---: | --- |
| 2,300 | 已缓存 SeedVR RGB + 新推理的 BiRefNet alpha |
| 37 | SeedVR 不透明 RGB |
| 85 | 原形状素材重采样 |
| 22 | 原 UI 联合 RGBA 重采样，保留文字和细边 |
| 15 | 原柔光透明素材保留 |
| 5 | 新抠图轮廓检查失败，原 RGBA 回退 |
| 1 | 已评审的 GPT Image 水面投影素材 |
| 3 | 先前已接受的原生 RGBA 静帧缓存 |

`sources.json` 记录逐帧方法、轮廓交并比、面积比及作业 ID；`jobs/` 保存本轮实际提交的 BiRefNet 图和输出哈希；`source-identity.json` 保存上游计划、源素材指纹及模型信息；`cached-reviews.json` 保留四个特殊缓存的先前检查。上游计划包含其他试验模型的信息，不能据此认定本轮使用了 Qwen；本轮没有执行 Qwen 推理。

生成的新 RGB 使用新推理的 alpha。源 alpha 仅用于矩形放置和离线比较，不放大套回新 RGB。IoU < 0.7 或面积比不在 0.65～1.5 时联合保留原 RGBA。这些阈值用于阻止严重缺边，不能代替视觉检查，也可能保守地回退部分可用素材。

本范围选择资源 ID < 3000 或 8000～8999，排除已由 C 绘制接管的 17。角色、怪物、其他效果和字体尚未全量高清化。人物动画保持原版；单方向视频试验不会混入本包。

重新打包无需 ComfyUI：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out build/scene-data
```

`.h1tx` 为约 5.04 GB 的原始纹理产物，不入 Git。运行时逐格加载并回收缓存。PNG 母版可直接编辑，随后重新打包；详细运行、重建和验收见 [场景试玩说明](../../docs/scene-playtest.md)。
