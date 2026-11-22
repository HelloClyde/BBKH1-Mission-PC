# 角色动画：视频 SeedVR 与 BiRefNet 新遮罩

逐帧 SeedVR 把同一男主的头发补成了辫纹、网格和点状纹理，逐帧 Qwen 不能保证它们重新一致。此前静帧试验只看轮廓和落点，未充分检查动画身份，相关通过判断已撤回。动画现在使用真正的时间序列输入，原静帧结果留作比较。

最初试验为男主 3001、女主 3100、敌人 3181 各一个朝向，共 **50 张 RGBA 候选**。后续完成这三套角色的全部 24 个方向、400 个姿势槽，装入 [2K 补齐版](hd-completion.md)；再补入[全部 28 套城镇／剧情 NPC](npc-assets.md)。当前共 31 套身体、129 张朝向动作表、1,419 个姿势槽，剩余 74 套敌人尚未高清化。下图仍是最初单方向的原图、独立静帧 SeedVR、视频上下文与 BiRefNet 对比，不是游戏运行截图。

![发型对比](screenshots/temporal-male-hair.png)

![待机及走路预览：额外推理上下文不成为游戏帧](screenshots/temporal-male-animation.gif)

## 真实帧序与上下文

工具读取游戏实际使用的 type-4 角色视觉描述，按原帧宽、帧高、朝向和锚点切图，不把 PNG 的压缩图格直接当动画定义。当前数据包含 105 套角色、721 张朝向动作表、6,227 个身体姿势槽；阴影和特效另行处理。不同角色、朝向和无关静图不会混进同一视频。

男主每个朝向有 21 帧，0～2 是往返待机，3～10 是走路，后面还有攻击及其他姿势。一个朝向的完整动作表共同参与上下文，可减少待机和走路分别恢复时再次改变外观。它是模型上下文表，不宣称这些动作在游戏里按 0～20 连续播放。保留原姿势顺序，输出仍回到原索引。

仅将每个姿势放一帧送入视频模型仍会漂移。本轮增加了**每个姿势保持 4 帧**的上下文，并在两端保持端点，补至 `4n+1`。这样主角 21 个姿势输入 93 个上下文帧，敌人 8 个姿势输入 41 帧；只取各姿势保持区的中间帧。额外帧被丢弃，游戏帧数、动作延时及逻辑代码保持原样。低帧率素材的这种处理是本项目实测策略，不是模型保证身份一致的能力。

同一动作表使用统一的可见区域并集与安全边距，坐标映射固定。实际绘图密度默认为 2560×1440，可通过 `--width`、`--height` 修改；150×150 逻辑姿势得到 800×794 物理纹理，不会把人物拉成整屏。运行分辨率继续由 `mission-pc.ini` 独立配置。

SeedVR 前没有 `RebatchImages(batch_size=1)`，APNG 所有帧作为一个视频进入时空 VAE。APNG 使用完整 SOURCE 帧与 BACKGROUND disposal，避免 Pillow 合并重复保持帧。模型使用现有 7B INT8 ConvRot、FP16 VAE、seed 42、Euler/simple 一步、CFG 1、LAB 色彩校正。当前原生 SeedVR 节点没有文字 prompt 输入。

## 新 Alpha 与边缘

SeedVR 只接收中性灰 RGB，原 Alpha 不进入视频输出。BiRefNet 从恢复后的 RGB 预测新遮罩；按 ComfyUI 的遮罩约定反转后接 `JoinImageWithAlpha`。它只分割，不重新绘制发型和盔甲。随后脚本按已知灰底和新 Alpha 去除边缘混色，再放回固定画布；不套回原 mask，完全不透明区域的 RGB 保持精确。

这适合目前试过的角色、敌人及部分独立物体，不能推广到所有透明素材。实测资源 64 的界面边框有被抠掉的部分；光效 5541 丢失半透明外晕。文字、界面装饰、烟雾及发光素材需要分别复核；Qwen 也曾破坏该光效，当前保留原 RGBA 联合缩放作为明确记录的回退，不能计为模型质量通过。不透明图片继续使用独立 SeedVR。

BiRefNet 文件 SHA-256：`9ab37426bf4de0567af6b5d21b16151357149139362e6e8992021b8ce356a154`。SeedVR 两个模型的指纹见实际作业记录与原流程说明。未为本轮安装节点、改变共享环境或重启 ComfyUI。

## 运行工具

先生成全套运行时角色计划：

```powershell
python h1-mission-pc/tools/upscale_animations.py `
  --assets assets/mission --out "D:/H1-Temporal-2K" --phase plan
```

复现本轮三个朝向试验：

```powershell
python h1-mission-pc/tools/upscale_animations.py `
  --assets assets/mission --out "D:/H1-Temporal-2K" `
  --comfy-input "E:/ComfyUI/input" --phase run `
  --resources 3001 3100 3181 --directions 0 --hold 4 `
  --width 2560 --height 1440
```

不传 `--resources` 则选择全部 105 套，不传 `--directions` 则处理各自全部朝向。输出目录保存源指纹、几何映射、精确上下文序列、所选时间索引、完整 API 图、prompt ID、新 RGB、新 Alpha、RGBA 和灰白底对比。续跑复用已提交的作业 ID 和完成的候选；输入或参数变化需使用新的目录。候选默认 `visual-review-required`，工具不自动写出完整素材 profile 或覆盖原游戏文件。

[可导入 ComfyUI 的工作流](../workflows/mission-actor-video-birefnet.json) 和 [API 图](../workflows/mission-actor-video-birefnet.api.json) 使用仓库里的 [93 帧 APNG 输入](../assets/experiments/temporal-birefnet/input-male-direction0.png)。在 LoadImage 上传该 PNG；它内部是有序动画，不能用截图代替。GUI 保存全部上下文帧与原始抠图；脚本额外负责中间帧选取、灰底混色消除和原画布落点，因此原始 GUI 输出不直接用于打包。GUI 连线与核心节点 schema 已离线检查，合并 GUI 图未再次执行；真实模型验证来自脚本的分阶段作业。

## 验证范围与证据

本机 RTX 4090 的完整动作表作业如下，时间包含队列、模型装载、PNG 和客户端等待，不作为纯推理性能结论：

| 角色／朝向 | 原姿势／上下文帧 | SeedVR 秒 | BiRefNet 秒 |
| --- | ---: | ---: | ---: |
| 男主 3001／0 | 21／93 | 165.418 | 11.198 |
| 女主 3100／0 | 21／93 | 85.539 | 11.324 |
| 敌人 3181／0 | 8／41 | 25.227 | 5.055 |

[50 张 PNG 与目录](../assets/experiments/temporal-birefnet/catalog.json) 已保留用于编辑和复查；[机器可读试验记录](../h1-mission-pc/evidence/temporal-birefnet-trial.json) 保存实际图、源文件指纹、prompt ID 和输出哈希。

最初的 20 项相关离线测试通过，其中新增 7 项检查真实 APNG 重复帧往返、输出顺序、时空编码连线、低帧率上下文、运行时网格、固定锚点和新遮罩边缘混色。它们不代替视觉验收。当前三套角色的全方向接入、剑光透明度补正和 Windows 验收见 [补齐记录](hd-completion.md)；后续75组动画资源已完成 [遗漏批次的离线检查与原生显示验证](asset-omission-completion.md)；全剧情仍未逐场景实玩。

模型资料：[SeedVR 官方说明](https://github.com/ByteDance-Seed/SeedVR)、[BiRefNet 官方说明](https://github.com/ZhengPeng7/BiRefNet)。视频恢复有时间上下文，仍可能虚构低分辨率输入里没有的信息；需要按角色检查发型、服装、武器、轮廓与动作切换。
