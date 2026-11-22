# 英雄与怪物动作插帧试做

当前 60 FPS 版本插值的是世界位置与镜头，动作姿势仍取原关键帧。这次使用 ComfyUI 官方原生 `FrameInterpolationModelLoader`、`FrameInterpolate`，分别试了 RIFE v4.25 Lite（22,506,384 字节）和 v4.26（22,674,688 字节）。模型来源及固定版本见 [Comfy-Org 官方模型](https://huggingface.co/Comfy-Org/Frame-Interpolation) 和试验目录的模型指纹。

输入是当前已接受的 SeedVR 高清 RGBA 姿势，没有再次超分或重画。男主 3001、女主 3100、双刀蛙怪 3311、长兵器怪物 3316 各选方向 6，分别处理行走和攻击：Lite 2×/4× 共 16 组，4.26 2× 共 8 组。共生成 316 张候选，其中 126 张原关键帧直接逐字节复制回来，190 张为新增帧。

## 结论

优先考虑 **RIFE 4.26 的 2×行走候选**。Lite 在蛙怪行走 0→1 的中间帧中会损失一条腿，4.26 保留轮廓明显更好；同一例的 alpha 面积相对于两端平均值约从 0.806 提升到 0.919。这只是轮廓面积诊断，不是动作准确度评分，4.26 的细边也仍会软化。

快速攻击不能直接整批套用。男主大幅挥剑、蛙怪抬刀等间隔中，两模型均出现过断腕、透明手部和武器残影。4×并不能修复同一个 0.5 时刻的错误，还会增加更多有问题的中间时刻。这里没有把这些攻击候选安装进游戏，也没有修改当前的高清 profile、原图、锚点、战斗时序或存档。

这次只验证四种角色的一个方向，不代表所有怪物、所有方向均已合格。建议按角色／方向／动作／间隔筛选；通过的行走帧可继续接入，跨度过大的攻击间隔保留原关键帧。该段为接入前的候选结论；后续原生中间姿势播放及批量接入见 [60 FPS 角色动作播放](actor-animation-runtime.md)。

## 帧序与速度

直接读取 type-4 实体描述符及 C 动作阶段，不把整张图集当视频。英雄每方向 21 格，行走为 3～10，普通攻击为 11～16；17/18 属于其他动作。8 格敌人行走为 0～3，攻击为 4～6，死亡格 7 不拼进去。

行走追加首帧计算闭环，再丢掉末尾重复帧；攻击不闭环。8 帧行走得到 16 或 32 帧；6 帧攻击得到 11 或 21 帧。对照视频以每原帧 80ms 为统一演示速度，新增帧在相同区间内细分，末关键帧保留原停留时间；三列动作总时长一致。实际接入游戏时必须取真实姿势相位，维持原来的移动、命中、冷却与动画周期，不能直接扩大原 21/8 格图集并沿用旧索引。

## 透明通道

官方节点输出 RGB，不直接保留 RGBA。本项目的可选 `MissionRIFEAlpha` 节点仍原样调用官方 `FrameInterpolate`，只捕获 RIFE 最终的双向光流及遮挡混合权重。原高清前景先预乘 alpha，再把 RGB 和 alpha 用同一光流变形、同一权重合成，最后还原直通 RGBA。没有重新抠图，没有单独预测 mask，也没有扩大原低清 alpha。

节点逐间隔把 RGBA 重合成灰底，与官方原生 RGB 输出对照；不一致或光流数量不匹配时直接拒绝输出。输入 APNG 解码对照最大一个色阶误差；导出工具会回填原 PNG，保证原关键帧字节不变。这个数值检查保证通道同步，不保证神经网络预测的姿势正确，攻击瑕疵已单独记录。

## 工作流与复现

- 推荐候选：[RIFE 4.26 界面工作流](../workflows/mission-rife426-rgba.json)、[API JSON](../workflows/mission-rife426-rgba.api.json)。
- Lite 对照：[界面工作流](../workflows/mission-rife-lite-rgba.json)、[API JSON](../workflows/mission-rife-lite-rgba.api.json)。
- 透明扩展：`h1-mission-pc/tools/comfy_nodes/mission_rife_rgba/`。
- 演示 APNG：`assets/experiments/rife-lite/input/hero-walk.png`。

把扩展目录复制到 `ComfyUI/custom_nodes/mission_rife_rgba`，把官方权重放到 `ComfyUI/models/frame_interpolation/`。将演示 APNG 复制到 `ComfyUI/input/mission-rife-demo-walk.png`，启动或重启 ComfyUI 后导入工作流。本轮已在隔离服务实际运行；原 8188 服务未重启，新增扩展需在其下次启动时加载。

使用 ComfyUI 的 Python 环境运行试做工具，输出目录必须与已接受素材分离：

```powershell
python h1-mission-pc/tools/try_actor_interpolation.py --out D:/trial/rife426 --server http://127.0.0.1:8188 --model rife_v4.26.safetensors --resources 3001 3100 3311 3316 --directions 6 --actions walk attack --multipliers 2
```

Lite 对照使用 `--model rife_v4.25_lite.safetensors --multipliers 2 4`。工具保存 prompt ID，支持读取已完成任务及验证过的输出，不会把状态不明的作业盲目重投。原姿势范围、锚点、输出帧序和输入指纹均写入 `result.json`。模型不在游戏运行时执行。

对照生成器需要 `imageio-ffmpeg`，默认输出原版／Lite 2×／Lite 4×，`--compare-with` 可改为原版／Lite 2×／4.26 2×。媒体与动作间隔截图见 [试验目录](../assets/experiments/rife-lite/README.md)，完整验证见 `h1-mission-pc/evidence/animation-interpolation/`。

后续 [SAM 3.1 视频抠图对照](sam31-video-matte.md) 验证了另一种透明通道方案：首帧引导或分别检测主体与武器后跟踪。它无法修复 RIFE RGB 中已经缺失的肢体和武器，暂未接入游戏。
