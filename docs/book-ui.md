# 两页传送书修正

用户指出书页 45/46 的纸面效果差、标题笔画崩坏。此前这两张采用 RealESRGAN → FLUX.2，标题来自低清原字的距离场重建，**没有使用 SeedVR**。纸面白底提取还留下了未连到外边缘的白色碎片。上一轮只做离线对照就接受这两页，未充分检查实际游戏中的可读性。

这次两页都从原始 240×219 素材重做，物理尺寸保持 1280×1159，位置、列表横线、点击区域和页次不变：

1. 去掉完整的标题和页脚文字区域；先向透明区延展纸面颜色，再修补文字，防止透明零 RGB 在页脚形成黑块。
2. 使用既有 SeedVR2 7B INT8 工作流，固定种子 42、Euler 单步、CFG 1、512/128 分块 VAE、Lab 校色。实际工作流、输入和 RGB 存于 `assets/mission-hd-scene/book-jobs/`。没有在此步骤运行 FLUX、Qwen 或 imagegen。
3. 从新的灰底 RGB 分离纸面，包含封闭的灰色破口；删除孤立残点和不属于纸面的洋红色键残留。根据新 RGB 的前景颜色估计抗锯齿覆盖率并去灰污染，不放大覆盖原遮罩。
4. 用固定 Noto Sans CJK SC 字库重新排“光明草原”“高原飞雪”“大漠黄沙”“末日熔岩”“上一页”“下一页”。字体保持相同区域和原内容；不再沿用损坏的低清书法轮廓。城市名继续由现有 C 高清文字绘制。

在这份灰底纸面样本上，BiRefNet 大量误删了纸面，轮廓 IoU 约 0.544，已拒绝其透明通道。最终使用新 RGB 底色分离，轮廓 IoU 约 0.998；该数值仅检查几何范围，清晰度另通过实际截图检查。拒绝原因见 `book-rejected-trials.json`，模型指纹复用固定安装的 `source-identity.json` 并摘录到 `book-model-identity.json`。通用旧客户端作业身份里的 `steps=40` 不参与 SeedVR 采样，以保存的实际图中 `KSampler.steps=1` 为准。

复现两页候选：

```powershell
python h1-mission-pc/tools/restore_book_ui.py --assets assets/mission `
  --base assets/mission-hd-scene --out build/book-review --comfy-input E:/ComfyUI/input
```

该工具只导出两页的独立 profile 和母版，不覆盖基础目录。使用当前完整母版重新打包，仍运行 `asset_tool.py pack --assets assets/mission --profile assets/mission-hd-scene/profile.json --out build/scene-data`。正常回包不需要模型或 GPU。

相关 Python 检查共 12 项通过：书页 5 项与共享 UI 7 项。另验证两个实际 RGB 的离线重放与接受母版逐像素相同。生产 C 程序和字体未修改，原生检查复用上一版的相同指纹。

真实 Windows SDL 使用未改动的游戏程序及原地图传送点：场景 100 的入口 10 原样执行操作码 0x32 打开传送书。仅在私有存档副本中调整角色和镜头坐标，不改原地图、脚本、剧情进度或用户存档。Enter 打开第一页，PageDown 翻第二页，PageUp 翻回第一页，三项均为 2560×1440、退出码 0、失败数 0，无待加载或越界位图。三张实际截图已检查，不能以这三项代表其他界面全部通过。

运行包只安装 45/46 两张通过验收的原生纹理，程序、字体、其他素材、用户存档、配置和原始资源保持原样。详细候选、作业 ID、截图、测试和安装记录见 `h1-mission-pc/evidence/book-ui-validation.json`。

![第一页实景](screenshots/book-first.jpg)
![第二页实景](screenshots/book-second.jpg)
