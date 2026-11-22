# SAM 3.1 视频抠图候选

[方法、结论和复现](../../../docs/sam31-video-matte.md)。这些是离线试验，不是游戏现行素材。

- `input/frog-walk-rgb.png`：未抠图的 SeedVR 深蓝背景四帧 APNG。
- `input/frog-walk-first-mask.png`：首帧完整高清 alpha，用于视频跟踪初始化。
- `review/seedvr-frog-walk.gif`：首帧引导，脚和刀可保持，和旧版差异有限。
- `review/seedvr-frog-walk-text.gif`：单目标提示误删的反例。
- `review/seedvr-frog-walk-text-union.gif`：分别识别蛙怪与刀后合并的候选，无需旧蒙版。
- `review/hero426-walk.gif`：男主行走。
- `review/hero426-attack.gif`、`review/froglite-walk.gif`：RGB 插帧已坏，换 SAM 不能修复的反例。

同名 JPG 是静态帧检查表。三列依次为 RGB、旧 alpha、SAM alpha，所有方法位置和比例一致。GIF 每帧 120ms 放慢预览；mask 一致性统计不是人工真值准确率。
