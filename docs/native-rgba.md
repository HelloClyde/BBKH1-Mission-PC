# Qwen Image 2.1 原生透明素材试验

本文保留历史静帧结果。逐帧 SeedVR/Qwen 在男主发型上出现漂移，动画改为评估 [视频 SeedVR 与 BiRefNet](temporal-assets.md)；下方单张人物画面的改善不代表动画一致性通过。整套逐帧 Qwen 生成没有启动。

SeedVR2 只恢复 RGB，旧方案把原 Alpha 用 Lanczos 放大后套回。RGB 的轮廓已经变化时，旧遮罩可能裁掉新细节、留下漏底和边缘杂片。此前“Alpha 与原图放大结果一致”只验证了复制行为，不是边缘质量通过。

本次使用 [Qwen Image 2.1 官方原生 RGBA 能力](https://github.com/QwenLM/Qwen-Image-2.1) 做了三次真实 ComfyUI 试验。输出由新采样的潜变量经 **2.1 配套四通道 VAE → SaveImage** 直接生成，保留服务器返回的原始 PNG 字节。输出后不套旧 mask，不执行抠背景，也不做 Alpha 阈值清理。

## 实测结果

| 输入与目标 | 输出尺寸 | 步数 / 秒数 | 结果 |
| --- | --- | --- | --- |
| 原始人物首格直接重绘 | 800×800 | 25 / 10.688 | 确有新 Alpha，RGB 仍偏软 |
| SeedVR 未裁切 RGB → Qwen RGBA | 800×800 | 40 / 55.859 | 人物轮廓更连贯，保留更多纹理；仍是候选样本 |
| SeedVR 未裁切光效 RGB → Qwen RGBA | 2560×1440 | 25 / 76.891 | 光束与光晕形态变化较大，**质量不通过** |
| 原始人物直接生成原生 2K（CPU cache 重试） | 2048×2048 | 40 / 123.094 | 已生成，用户否定画面，停止此路线 |

纯 Qwen 的 800×800 样本确实已执行：参考图直接取原始 150×150 图格，没有 SeedVR 节点或中间生成图。以下最右列为这次直接生成的结果，中间 SeedVR 仅作对照。它比混合路径偏软；不能把这次小尺寸试验等同于原生 2K 的质量结论。

![原图、SeedVR对照、纯Qwen直接生成800版本](screenshots/qwen21-direct-comparison.png)

[纯 Qwen 原生 RGBA PNG](../assets/experiments/qwen21/03001-frame-00000-direct-qwen-800.png)。2048×2048 / 40 步的 auto cache 首次任务曾卡在 CUDA 同步，随后服务在没有重启的情况下恢复。CPU cache 重试完成，但用户否定纯 Qwen 原生 2K 的画面并要求停止，后续不再测试此路线。后续 SeedVR → Qwen 静帧作业使用 CPU prefix cache，保持默认无损精度；该路线的动画一致性也未通过。

第二、第三次输入参考的 Alpha 全为 255，即完全不透明 RGB；原游戏遮罩没有进入这两次生成图。模型实际输出 Alpha 范围为 0～255，轮廓与旧 Alpha 不同。采样使用 seed 42、Euler/simple、CFG 1，原版 2.1 INT8 ConvRot、Qwen3-VL 8B INT8 ConvRot、配套 BF16 VAE，ComfyUI 0.43.0 / RTX 4090。

![人物对比：最后一列是未裁切 SeedVR RGB 经 Qwen 生成的 RGBA](screenshots/qwen21-character-comparison.png)

![同一原生 RGBA 叠加黑、白、棋盘和游戏背景；游戏背景一栏为合成检查，不是运行截图](screenshots/qwen21-alpha-backgrounds.png)

原生 Alpha 仍有 1～3/255 等极低透明度残留。它们在一张预览里不显眼，多层叠加时可能累积；本次为保留原始输出证据，没有清理或裁掉这些像素。人物动画的连续性、脚底锚点和全量图格尚未验收。因此**没有把试验图自动替换进完整运行素材**。部分查看器会显示完全透明像素中保留的紫色 RGB，透明效果应以 Alpha 和合成结果判断，而不是只看隐藏 RGB。

![光效失败样本：新图改动了原光晕形状](screenshots/qwen21-effect-rejected.png)

## 复现实验

模型安装位置与官方文件：

| ComfyUI 目录 / 文件 | 官方来源 |
| --- | --- |
| `models/diffusion_models/qwen_image_2.1_int8_convrot.safetensors` | [Comfy-Org](https://huggingface.co/Comfy-Org/Qwen-Image-2.1/blob/main/diffusion_models/qwen_image_2.1_int8_convrot.safetensors) |
| `models/text_encoders/qwen3vl_8b_int8_convrot.safetensors` | [Comfy-Org](https://huggingface.co/Comfy-Org/Qwen-Image-2.1/blob/main/text_encoders/qwen3vl_8b_int8_convrot.safetensors) |
| `models/vae/qwen_image_2.1_vae_bf16.safetensors` | [Comfy-Org](https://huggingface.co/Comfy-Org/Qwen-Image-2.1/blob/main/vae/qwen_image_2.1_vae_bf16.safetensors) |

实际下载修订、文件大小及 SHA-256 均保存于 [实测记录](../h1-mission-pc/evidence/qwen21-native-rgba.json)。已有 ComfyUI 节点支持此模型，无需为本次试验改包或重启共享服务。

[GUI 工作流](../workflows/mission-qwen21-native-rgba.json) 和 [API 工作流](../workflows/mission-qwen21-native-rgba.api.json) 默认展示第二条人物路径。把试验目录中的未裁切 RGB 上传到 LoadImage。JoinImageWithAlpha 只位于参考图输入侧；PNG 的输出侧直接连接解码器。

```powershell
python h1-mission-pc/tools/try_qwen21.py `
  --out "D:/H1-Qwen21/character" --comfy-input "E:/ComfyUI/input" `
  --id 3001 --frame 0 --width 800 --height 800 --steps 40 `
  --reference-file assets/experiments/qwen21/03001-uncut-seedvr-rgb.png `
  --prompt assets/experiments/qwen21/character-prompt.txt
```

不传 `--reference-file` 则使用原始图格。`--frame` 从 0 开始；脚本保存原始图格、实际参考图、原生 PNG、prompt ID、完整 API 图及 Alpha 统计。输出尺寸需为 32 的倍数，独立于游戏逻辑图格尺寸；800×800 人物纹理可映射回原 150×150 逻辑图格，在配置为 2560×1440 的画布上采样。

检查透明效果：

```powershell
python h1-mission-pc/tools/inspect_transparency.py `
  --image "D:/H1-Qwen21/character/03001-00000-qwen21.png" `
  --source "D:/H1-Qwen21/character/03001-00000-source.png" `
  --background docs/screenshots/display-city.png `
  --out "D:/H1-Qwen21/inspection"
```

检查器产生全画布的黑/白/棋盘/游戏背景合成图，以及单独裁剪的细节对比；不会改动原始 RGBA PNG。棋盘只用于展示，不在原生素材里。

## 验证边界

两项离线测试验证图的输出路径直接解码 RGBA，拒绝 RGB、完全不透明假透明图及错误尺寸。它们不证明画面好看。另将两张实际生成 PNG 逐格写成 H1TX，确认 BGRA 像素与 Alpha 校验和逐字节保持，验证的是单格格式往返，不是完整游戏替换。原生 C、手柄和打包器逻辑未改，复用对应既有检查。

可编辑原生样本和未裁切输入保存在 [assets/experiments/qwen21](../assets/experiments/qwen21/README.md)。其中光效明确标记为失败样本。正式整套素材仍使用原始资源；旧 SeedVR/RealESRGAN 流程仅保留作对照及不透明图片试验。
