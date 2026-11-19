# 原生 RGBA 试验素材

此目录不属于默认打包输入 `assets/mission/`，不会自动替换运行素材。

- `03001-frame-00000-direct-qwen-800.png`：原始 150×150 图格直接输入 Qwen Image 2.1，生成 800×800 / 25 步原生 RGBA；没有经过 SeedVR。补测原生 2048×2048 / 40 步已完成，但用户否定画面，已停止纯 Qwen 2K 路线。
- `03001-uncut-seedvr-rgb.png`：SeedVR2 的原始 RGB 输出，没有套旧 mask。
- `03001-frame-00000-native-rgba.png`：以上 RGB 经 Qwen Image 2.1 生成的原生 RGBA，800×800；保持服务器 PNG 字节未改动，仍待边缘噪声和动画连续性验收。
- `00065-uncut-seedvr-rgb.png`：未裁切光效 RGB。
- `00065-frame-00000-native-rgba-rejected.png`：2560×1440 原生 RGBA 光效，形态变化较大，质量不通过，作为失败样本保留。
- 两个 `*-prompt.txt`：实际使用的 UTF-8 提示词。

原逻辑图格分别为人物 150×150、光效 480×272。这里是各自图集的第 0 格，不能直接当作完整图集覆盖原 PNG。Alpha 为模型生成结果，不是原 mask 放大后套回；低透明度像素也保持原样。方法、合成对比和验证记录见 [原生透明素材说明](../../../docs/native-rgba.md)。
