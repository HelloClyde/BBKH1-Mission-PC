# 城门透明度、2K 绘制性能与砖道候选

2026-11-22，基线为 `655da5207db500be2f14f1a12604d4a37a94f8ab`。

城门资源 8028 的 SeedVR RGB 正常，但 BiRefNet 把门洞中的中性背景保留成半透明灰块。现在从同一次 SeedVR 输出的 RGB 中识别指定连通背景及光学边缘，修正门洞透明度。没有重画城门，也没有放大原图 alpha。原灰块母版保留，新母版通过 profile 单独引用。此资源同时用于地图 742、774、796；Windows 实景验证覆盖光明城 742，另两张地图未实玩。

![实际游戏城门修正](screenshots/citygate-matte-comparison.jpg)

门洞复现工具及原模型 RGB、配准、参数、母版指纹见 `assets/mission-hd-scene/gate-repair/08028/repair.json`。在仓库根目录运行其 `reproducible_command` 可离线复现完全相同的 PNG。3 项透明度测试与实际 CLI 重放通过；指定矩形外的每个 RGBA 字节不变。

## 绘制性能

本节保留的是当时软件合成和约 33 帧上限的历史对照。后续已加入 [60 FPS 独立显示与 GPU 合成](rendering-60fps.md)，原版 30ms 逻辑步长仍保留。

高精度计时定位到位图光栅化：原来在每个像素重复计算横向采样，并遍历透明图格的空白区域。现在每次绘制复用横向采样，只跳过新纹理中已确定 alpha 全零的行区间；不透明绘制仍保留原有 RGB 行为。行区间也计入纹理 LRU 字节预算。`H1_PROFILE_FRAMES=<CSV路径>` 可显式启用诊断；正常运行不读取这些诊断时钟。

固定同一合法城门存档、2K 画布、175% 视野及输入，在 SDL dummy 后端测得：

| 场景 | 修改前平均间隔 | 修改后平均间隔 | 修改前/后 P95 | 修改前/后逻辑帧率 |
|---|---:|---:|---:|---:|
| 静止 | 34.45 ms | 30.48 ms | 38.86 / 31.42 ms | 29.02 / 32.81 |
| 四方向行走 | 42.14 ms | 30.47 ms | 51.65 / 31.36 ms | 23.73 / 32.82 |

行走时位图工作段平均从 27.55 ms 降到 10.99 ms。两版均没有纹理 LRU 淘汰，故这次未扩大缓存。以上是完整 2K 软件合成的 CPU/I/O 对照，不是屏幕实际呈现 FPS；同一墙钟输入下两版交付的逻辑帧数不同，行走终点也不同。原游戏 30 ms 逻辑计时保持不变，上限约 33.3 帧，未加快游戏速度。

18 张冻结的整帧像素指纹覆盖原图与高清纹理、三档视野、三种分辨率、半透明、负坐标裁剪及不透明绘制，优化前后完全一致。16 项 CTest 检查通过。随后真实 Windows SDL 检查了 100%/175%/300% 城门场景、行走和系统菜单；均无渲染故障，原生地表缓存保持在 64 MiB 内，测试存档不变。受影响行为的记录见 `h1-mission-pc/evidence/citygate-performance/`。已有剧情和全素材验收作为历史结果保留，未声称重新通关。

## 砖道试做已放弃

已核对实际加载 `world-00741.h1wg`；这段砖道采用原地图邻接拼接后直接 SeedVR2 7B INT8，模糊存在于接受母版本身。独立复测从原地图直接 SeedVR、现有结果再过一次 SeedVR，都没有解决模糊，后者还破坏了泥地纹理，均未安装。

用户同意后，另用已验证的 FLUX.2 Klein 9B、1024/128 空间 Tile、4 步配置，在现有 SeedVR 母版 latent 上分别试了 0.5 和 0.75 重绘强度，并做逐位置低频 Lab 配色匹配。0.75 的砖面颗粒和砖缝更清楚，但局部砖块边缘及泥地交界有重构；0.5 变化更小，清晰度改善也有限。用户随后明确放弃此方案，砖道继续保留当前 SeedVR。没有覆盖接受的世界地面或已安装地图。只试做城门附近一个区域，未处理其他砖道。

![SeedVR 与 Tile 砖道候选](screenshots/road-tile-trial-comparison.jpg)

未接受的完整 RGB 保留在本地独立试验目录；仓库只保留实际作业、指纹与对照，见 `assets/mission-hd-scene/road-trials/citygate-20261122/`。保留的 CLI 仅供以后明确需要时复现：

```powershell
python h1-mission-pc/tools/trial_road_tile.py --surface assets/mission-hd-scene/world-ground --template assets/mission-hd-scene/tree-jobs/01007/workflow.api.json --out build/road-trial --comfy-input E:/ComfyUI/input --box 1816 1360 2264 1696 --denoise 0.75
```

CLI 只生成独立候选，不安装；核对区域涉及的接受 PNG 指纹及覆盖，拒绝水面和空白区域。对现有作业进行缓存重放，工作流与配色输出逐字节一致，不重复模型推理。
