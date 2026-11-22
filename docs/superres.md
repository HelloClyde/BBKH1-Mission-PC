# ComfyUI 素材超分与 2K 运行

本页保留早期模型试验和通用流程；当前完整1,232项配置、913项SeedVR补齐与接受范围见 [遗漏素材补齐](asset-omission-completion.md)。

当前新任务默认：普通 RGB 用 SeedVR，树木按 [完整树种清单的 Tile 链路](tree-family.md)；透明边缘从新 RGB 提取，角色动画保留顺序帧 SeedVR。策略在 `workflows/mission-restoration-policy.json`。下文保留历次试验，旧 Qwen／旧 alpha 回套不是默认入口；已确认素材和用户明确保留的 17 张 HUD 不因此自动覆盖。

水面资源 407／图格 1 的旧 AI 结果被否定后，已补充 [GPT Image 连续水面与局部打包流程](../assets/materials/water/README.md)。它只替换 9 个同源水面槽，不将原图回退或局部预览算作全套高清完成。

当前质量评估：RealESRGAN 候选因涂抹感停止；SeedVR2 改善了 RGB，但旧 Alpha 放大后套回无法贴合新轮廓。[Qwen Image 2.1 原生 RGBA](native-rgba.md) 改善了部分静图，逐帧人物发型和软光效不通过。动画现已接入 [视频 SeedVR 与 BiRefNet 新遮罩试验](temporal-assets.md)，按运行时角色与朝向组织共享动作上下文。**目前不是全量高清素材交付**。下方 SeedVR2 数据保留为历史对照。

这套配置将 1,233 张原始 PNG 中的 22,375 个压缩图格槽适配到 **2560×1440** 的实际绘图画布。原始 `assets/mission/` 保留不变，高清成品使用独立的逐格 PNG 和 `profile.json`。窗口大小与绘图分辨率分别配置，示例见 [mission-2k.ini](../h1-mission-pc/config/mission-2k.ini)。

## SeedVR2 7B 试验

使用 [ComfyUI 官方 SeedVR2 7B 图片工作流](https://github.com/Comfy-Org/workflow_templates/blob/main/templates/utility_seedvr2_7b_int8_upscale_image.json) 的原生节点和现有本地模型，适配到游戏图格尺寸。仓库提供 [GUI 工作流](../workflows/mission-2k-seedvr2.json)、[API 工作流](../workflows/mission-2k-seedvr2.api.json) 和 [实图试验脚本](../h1-mission-pc/tools/try_seedvr.py)。GUI 用于 RGB 单图预览，透明素材使用脚本以保证原 Alpha 单独恢复。

固定参数：7B INT8 ConvRot、配套 FP16 VAE、seed 42、Euler / simple、steps 1、CFG 1、denoise 1；VAE 分块 512，重叠 128，输出按原图做 Lab 色彩匹配，无额外锐化。目标画布 2560×1440。使用 ComfyUI 0.43.0、RTX 4090、PyTorch 2.12.0+cu130。

| 实际文件 | SHA-256 |
| --- | --- |
| `seedvr2_7b_int8_convrot.safetensors` | `5aa0d25fc9d35e449b659d0c9a5dcb22e2a4fa04032101b95a39da42b32c1be6` |
| `seedvr2_ema_vae_fp16.safetensors` | `20678548f420d98d26f11442d3528f8b8c94e57ee046ef93dbb7633da8612ca1` |

已执行 6 个真实 ComfyUI 作业：标题、人物首格、透明特效；人物和特效分别对比最近颜色扩展与中性灰背景；补充标题选中按钮。中性背景减少了人物边缘的虚构碎片，但 SeedVR2 旧工具仍把原 Alpha 放大套回。六个结果的 Alpha 与原图 Lanczos 放大结果逐像素一致，**这只证明旧遮罩被照搬，不证明边缘与新 RGB 贴合**，不能作为透明重绘素材的边缘质量验收。**独立静图仍逐张推理；真正相关的角色序列已另建视频工作流，保留时间维度。**

标题单图含首次模型加载耗时 9.828 秒，人物中性背景 1.688 秒，透明特效中性背景 4.734 秒，菜单按钮 1.984 秒；这些是本机实测样本，不代表整套素材耗时。人物盔甲、武器和标题笔画更清楚，但模型也补出了原小图无法确认的脸部、纹理和装饰细节。动画连续性和全量画面尚未验收。

![人物等尺寸对比](screenshots/seedvr2-character-comparison.png)

```powershell
python h1-mission-pc/tools/try_seedvr.py --out "D:/H1-SeedVR2/samples" `
  --comfy-input "E:/ComfyUI/input"
```

默认测试资源 1、3001、65 的首格。可重复传 `--id` 选择资源，或用 `--alpha-background nearest` 对比旧的边缘扩展策略。保存源 PNG、实际输出和 `trials.json` 作业证据。这是试验工具，不会声称已生成完整 profile。

以下断点续跑入口用于复现实验及不透明素材，旧 Alpha 方案不作为透明重绘素材的正式生产入口：

```powershell
python h1-mission-pc/tools/upscale_comfy.py --engine seedvr2 `
  --out "D:/H1-SeedVR2/profile" --comfy-input "E:/ComfyUI/input" `
  --model-sha256 5aa0d25fc9d35e449b659d0c9a5dcb22e2a4fa04032101b95a39da42b32c1be6 `
  --vae-sha256 20678548f420d98d26f11442d3528f8b8c94e57ee046ef93dbb7633da8612ca1
```

SeedVR2 使用独立输出目录，模型、VAE、种子、处理流程和原素材指纹一起参与缓存身份检查。后续打包、编辑流程相同。当前仅将标题资源 1 和选中按钮资源 2 装入隔离预览，Windows/SDL 实际输出 2560×1440，运行失败数为 0，追踪确认两张高清纹理已加载。全量角色、场景和其他界面未替换。机器可读证据见 [seedvr2-trial.json](../h1-mission-pc/evidence/seedvr2-trial.json)。

![实际游戏中的 SeedVR2 标题预览，展示图缩至 1280×720](screenshots/seedvr2-game-title.png)

## RealESRGAN 候选工作流

- [可导入 ComfyUI 的界面工作流](../workflows/mission-2k-upscale.json)
- [相同节点的 API 工作流](../workflows/mission-2k-upscale.api.json)
- [批处理工具](../h1-mission-pc/tools/upscale_comfy.py)

采用 ComfyUI 原生节点：`UpscaleModelLoader → ImageUpscaleWithModel → ImageScale(lanczos) → SaveImage`，图片由 `LoadImage` 提供。模型为 `RealESRGAN_x4plus.safetensors`，先进行真实 4 倍模型推理，再用 Lanczos 调整到目标图格尺寸。尺寸分别取 `round(原图格宽×2560/480)` 与 `round(原图格高×1440/272)`；不同大小素材按其游戏占位适配，不会把每个小图都变成 2560×1440。

参考 [ComfyUI 官方 GAN 超分工作流](https://github.com/Comfy-Org/workflow_templates/blob/main/templates/utility-gan_upscaler.json) 和 [Real-ESRGAN 官方任意倍率处理](https://github.com/xinntao/Real-ESRGAN/blob/master/inference_realesrgan.py)。使用 [Comfy-Org 的 safetensors 权重](https://huggingface.co/Comfy-Org/Real-ESRGAN_repackaged/resolve/main/RealESRGAN_x4plus.safetensors)，本次权重 SHA-256：

```text
37f9a931c215f040aa6d50f711f2cb115f713c46df1d0d6469a8bd7bfe9a60bb
```

GUI 工作流适合预览单张 RGB 图片。完整素材处理应使用批处理工具，它额外负责以下步骤：

1. 根据原始资源元数据切分逻辑图格，保持顺序、列数和行数。
2. 透明区域的 RGB 用最近可见颜色扩展，避免原透明色污染模型边缘；Alpha 从原图单独放大恢复。
3. 相同 RGB 只推理一次；不同 Alpha 分别恢复。透明或纯色图格精确生成，不进行模型推理。
4. 使用 APNG 分批提交独立图片，保存 ComfyUI prompt ID、实际 API 图和输出记录。一次只提交本任务的一批，不中断共享队列。
5. 原子写入逐格 PNG，保留缓存和源文件指纹；失败后运行相同命令继续。已完成的 profile 会保留后续人工修改。

本次素材去重后需要 9,177 次非纯色 RGB 图格推理。这里的“图格”以原资源编码为准，不额外推测图内是否存在其他排布。GAN 结果可能改变细小笔画，需要人工精修时可按下面的单格编辑流程处理。运行时绘制的原点阵字库、声音和脚本没有进行图像超分。

## 生成与打包

在已有 ComfyUI 环境中安装或确认 [requirements-superres.txt](../requirements-superres.txt)。普通资源打包只需要 `requirements-assets.txt`，游戏运行不依赖 Python 或 ComfyUI。将上述模型放入 ComfyUI 的 `models/upscale_models/`，启动服务后执行：

```powershell
python h1-mission-pc/tools/upscale_comfy.py `
  --out "D:/H1-Mission-2K/profile" `
  --server http://127.0.0.1:8188 `
  --comfy-input "E:/ComfyUI/input" `
  --model-sha256 37f9a931c215f040aa6d50f711f2cb115f713c46df1d0d6469a8bd7bfe9a60bb
```

`--comfy-input` 是本机 ComfyUI 的真实 input 目录；远程服务省略它，通过 HTTP 上传。`--width/--height` 默认 2560/1440，可换其他画布尺寸并使用新的输出目录。`--model-sha256` 必须对应服务实际加载的权重。

完成后 `profile.json` 的 `complete` 才为 true；处理中查看 `progress.json`，真实推理记录为 `jobs.jsonl`。未完成的 profile 不能打包。保留 `profile.json`、`tiles/`、人工修改后的 `overrides/` 即可编辑和回包；缓存用于断点续跑。

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile "D:/H1-Mission-2K/profile/profile.json" `
  --out "D:/H1-Mission-2K/game/data"
Copy-Item h1-mission-pc/config/mission-2k.ini "D:/H1-Mission-2K/game/mission-pc.ini"
```

将构建出的 `h1_mission.exe` 和 `SDL2.dll` 放在 `game/` 即可运行。也可给 `build.py` 传 `--profile`，它会构建并打包，首次自动生成匹配 profile 的绘图配置；已有配置会保留。

本套 2K 运行纹理约 36 GB，需放在有足够空间的盘上。运行时按图格读取并使用最多 512 MiB 的 LRU 缓存。单图集最多 512,000,000 像素以保持 32 位文件偏移安全；逐格 PNG 流式打包，不在内存中展开巨型图集。传统整张替换 PNG 的打包上限仍为 256,000,000 像素。

## 单独精修一格

去重的 PNG 可能被多个资源或帧共用。先生成该位置的独立副本，再用图像编辑器修改工具打印的路径：

```powershell
python h1-mission-pc/tools/asset_tool.py edit-frame `
  --profile "D:/H1-Mission-2K/profile/profile.json" --id 3001 --frame 0
```

索引从 0 开始。工具将该格指向 `overrides/03001/00000.png`，避免修改其他共用帧。保持 PNG 尺寸和 Alpha，之后重新 `pack --profile` 并重启游戏。`--resize-images` 是旧格式降采样，不能与高清 profile 同时使用。

## 验证

预处理单测检查透明边缘、独立 Alpha、RGB 去重及原逻辑顺序；素材工具测试检查逐格流式打包、源文件漂移、路径越界和精修副本隔离。原生图形探针检查大图集按格读取和 RGBA 中不透明品红色。实际模型推理由 ComfyUI 作业记录证明，离线单测不代替模型执行。

```powershell
python -m unittest discover -s h1-mission-pc/tests -p test_comfy_assets.py
python -m unittest discover -s h1-mission-pc/tests -p test_asset_tools.py
python h1-mission-pc/tools/verify_native.py --build "D:/H1-Mission-2K/game" `
  --run-dir "D:/H1-Mission-2K/acceptance" --desktop
```

实际游戏验证会将全部高清纹理硬链接到隔离目录，检查标题、角色创建、保存、读档和设置。运行日志中的 `render=2560x1440`、纹理加载记录及完整分辨率截图共同确认实际使用了高清素材。验收目录必须全新，不复用个人存档。
