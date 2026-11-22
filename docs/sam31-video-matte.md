# SAM 3.1 角色序列抠图试做

使用 ComfyUI 0.43.0 自带的 `SAM3_VideoTrack` 和 `SAM3_TrackToMask`，不是将每帧单独送入图片分割。模型为官方 `sam3.1_multiplex_fp16.safetensors`，1,745,546,848 字节；本机 SHA256 与 Comfy-Org Hugging Face LFS 一致：`9ba99c92703c2e8b4f47de2d34a539bb8e18923049e238b780d70dbe6368eb03`。固定模型版本见证据 `model.json`。

参考：[ComfyUI 官方教程](https://docs.comfy.org/tutorials/utility/video-segment-sam3)、[官方权重](https://huggingface.co/Comfy-Org/sam3.1)。官方支持文字、点、框和蒙版提示；本次实际比较了首帧蒙版和文字视频跟踪。

## 实测结论

共执行 13 个实际 ComfyUI prompt，输出 102 张 mask 和 102 张 RGBA，全部非空；没有复用缓存的跟踪节点结果。输入尺寸、帧数、RGB 保持、alpha 极性检查全部通过。这是执行与通道检查，不等于所有候选通过美术验收。

- **首帧完整蒙版引导最稳。** 只在第 0 帧使用现有高清 alpha（包括脚和武器），其后完全由 SAM 视频记忆传播；没有逐帧套用旧 alpha，也没有放大低清 mask。青蛙行走、长兵器行走／攻击、英雄行走均能保持主体轮廓。与已修好的 BiRefNet 版本相比，优势并不明显，部分边缘更硬。
- **单一文字目标有误删风险。** `frog holding a sword` 会排除刀，并在刀穿过身体的区域切掉部分肢体；`armored person holding a sword` 也会丢失剑和部分腿部。任务成功、蒙版非空都不能排除这种局部破损。
- **文字分开列目标并合并有改善。** `frog, sword` / `person, sword`，`max_objects=4`，`object_indices=""` 合并所有跟踪对象，能保住这些样本里的刀和肢体，无需 BiRefNet 首帧蒙版。但英雄头部一帧仍有局部破边，不能当成已通过的全量替换。
- **SAM 无法修复插帧 RGB 中已经缺失的内容。** Lite 蛙怪 0→1 中间帧缺腿，英雄大幅挥剑的断剑／断腕，以及蛙怪攻击时的手部与武器残影，在抠图前的 RGB 就存在。SAM 有时会让错误残影更实，不能把它解释为恢复了正确姿势。

本次只测男主 3001 和怪物 3311、3316 的方向 6，包含行走和攻击；未覆盖女主、其他方向与全部怪物。未把候选安装到游戏，未修改游戏源码、现行高清 profile、存档或设置。C 原生回归不受此次离线工具影响，未重复运行。

## 输入与对照

8 组首帧蒙版试验共 59 帧：RIFE 4.26 男主行走／攻击、蛙怪行走／攻击，Lite 蛙怪行走，未抠图的 SeedVR 蛙怪行走及长兵器怪物行走／攻击。后 3 组直接使用原 SeedVR RGB（深蓝对比背景），不是把已经抠好的图重新当作原始图，因而可以检查真正的分割边界。

3 组单文字目标共 23 帧，2 组多目标文字合并共 20 帧。数值记录只计算与上一版 alpha 的一致性，**上一版不是人工真值**。例如原 SeedVR 蛙怪后续帧的 IoU：首帧蒙版引导 0.986、单目标文字 0.890、多目标合并 0.974；这些值不能作为 SAM 准确率或跨模型质量排名。

对照图三列依次为：抠图前 RGB、上一版 alpha、SAM 视频 alpha。每列采用同一帧、同一联合裁剪、同一缩放和锚点。GIF 每帧 120ms，供放慢检查，不表示实际游戏帧率。对照入口见 [实验素材](../assets/experiments/sam31-video/README.md)。

## 可复用工作流

- 推荐首帧引导：[界面 JSON](../workflows/mission-sam31-video-mask.json)、[API JSON](../workflows/mission-sam31-video-mask.api.json)。
- 纯文字多目标合并：[界面 JSON](../workflows/mission-sam31-video-text-union.json)、[API JSON](../workflows/mission-sam31-video-text-union.api.json)。

不需要新增自定义节点。把官方权重放入 `ComfyUI/models/checkpoints/`。把 `assets/experiments/sam31-video/input/frog-walk-rgb.png` 复制到 `ComfyUI/input/mission-sam31-frog-rgb.png`；首帧引导版本还需把 `frog-walk-first-mask.png` 复制为 `ComfyUI/input/mission-sam31-first-mask.png`。前者是 4 帧 RGB APNG，后者是同画布的高清灰度 alpha。导入界面 JSON 后运行。界面 JSON 的插槽和必需输入已按本机节点 schema 离线验证；实际推理使用对应 API 图完成。

图中 `TrackToMask` 的 1 表示前景，但 `JoinImageWithAlpha` 的 mask 输入使用相反含义，必须经 `InvertMask` 再连接。官方输出是分割轮廓，不能当作物理准确的半透明材质 alpha；本轮未做背景色去污染或细边 matting。

## 命令与证据

```powershell
python h1-mission-pc/tools/try_sam31_video_matte.py --case D:/trial/inputs/frog.json --out D:/trial/candidates
python h1-mission-pc/tools/review_sam31_video_matte.py --inputs D:/trial/inputs --candidates D:/trial/candidates --out D:/trial/review
```

case JSON 包含 `name`、`source_kind`、`rgb_files`（有序 PNG 绝对路径数组），以及互斥的 `seed_mask`（首帧高清蒙版）或 `text_prompt`。文字合并额外设置 `max_objects: 4`、`object_indices: ""`；评估工具另需 `reference_rgba`。同一角色的不同方向、行走／攻击／死亡应分别运行，保持全画布和原锚点。模型只在素材预处理时执行。

工具记录 prompt ID，断开后按已有任务恢复，不盲目重投。完成缓存核对 RGB、蒙版输入与输出哈希；checkpoint 文件名保持固定版本，不能用不同权重覆盖同名文件后复用旧目录。更换模型或参数时新建候选目录。`--case` 可限定评估生成器要处理的样例，保留已有报告。

完整运行索引、模型指纹、13 份真实历史、输入路径／哈希、逐帧输出哈希及评估记录位于 `h1-mission-pc/evidence/sam31-video-matte/`。完整候选留在本机 D 盘 `.../local-deliverables/sam31-video-matte-20261122/`，索引记录了绝对路径。没有再次运行 RIFE 或 SeedVR。
