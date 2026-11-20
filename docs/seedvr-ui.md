# UI 原图 SeedVR 修正

本页记录最初 17 张的处理。物品 HUD11 后续发现重贴字体与铭牌不符原图，现已改为完整原图直接 SeedVR，见 [物品 HUD 修正](hud-item-panel.md)；其他 16 张保持。工具当前默认仅生成资源 11，历史其他 ID 需显式指定。

用户指出光明城实景中的界面雕花、边框和面板有涂抹、细节走样。核对 `sources.json` 后确认：这 17 张 UI 原来采用 RealESRGAN＋FLUX 精修，确实不是 SeedVR。此前已经确认的退出菜单 28/29 和两页传送书 45/46 才是各自的 SeedVR 链路，不能把它们的方法泛指为全部 UI。

现将 6、9、10、11、12、14、18、20、22、26、37、38、40、42、52、59、62 从原始解包 RGBA 重做：

1. 按记录的原文字区域完整去字；向透明区延展前景颜色，防止透明零 RGB 污染修补。黑字金底单独从原字底采样金色背景，避免整块去字时把金底修成黑块。
2. 原图合成白底并加上下文留白，直接走既有 SeedVR2 7B INT8、Euler 单步、CFG 1、Lab 校色流程；输出后按记录的裁剪框去掉留白。没有在这一步运行 FLUX、Qwen 或 imagegen。
3. 透明区由新的白底 RGB 连通域和边缘覆盖率提取。原透明区只用于内部开口的连通域种子与轮廓比较，不把旧 alpha 放大套回新图。金色和其他前景分别按原图配色校正。
4. 固定文字用原内容、原区域和真实字体重新排字；动态文字仍由 C 按配置分辨率绘制，0～9 继续由原生代码绘制。模型不负责识别和生成文字。

原逻辑尺寸、图格、物理尺寸和点击区域均保留。角色动画、地表材质、树木、水面、菜单和书页母版未因本轮 UI 修正而改变。结尾文字 57 和物品框 61 保留已有的字体／代码方案，不伪称为模型超分。

17 份接受的原图、去字图、白底输入、实际 RGB、裁剪 RGB 和工作流保存在 `assets/mission-hd-scene/seedvr-ui-jobs/`；方法、作业 ID、轮廓测量、裁剪框和输出 SHA 见 `seedvr-ui-completion.json`，模型身份见 `seedvr-ui-model-identity.json`。`ui-art-jobs/` 的旧 FLUX 图保留为历史，当前生效方法以 `sources.json` 和新记录为准。

初版去字使 11/12 的金底过暗，实际游戏检查发现后拒绝；仅重做这两张，其他 15 张真实作业直接复用。拒绝记录在 `seedvr-ui-rejected-trials.json`，没有把这两份旧结果计入最终母版。

## 复现

使用当前接受的 PNG 正常回包，不需要模型或 GPU：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out build/scene-data
```

从原图重新生成独立候选，需要已有 ComfyUI 和 `requirements-superres.txt` 的客户端依赖：

```powershell
python h1-mission-pc/tools/restore_seedvr_ui.py --assets assets/mission `
  --base assets/mission-hd-scene --out build/seedvr-ui-review `
  --comfy-input E:/ComfyUI/input
```

可重复传 `--resource 11 --resource 12` 仅处理指定项。作业 ID 在等待前落盘；相同输入与参数会复用原作业，变更输入必须使用新的候选目录。工具只生成独立 override profile，不直接覆盖基础母版或玩家目录。

## 验收范围

4 项去字前处理检查通过，包含透明黑色污染、完整去字、保留金底、原图不变和空素材拒绝。17 张均进行了原图布局、真实 RGB 与透明轮廓离线对照，轮廓 IoU 约 0.927～0.994；这一数值只衡量几何范围，不能替代美术检查。

最终实际 Windows SDL 验收覆盖 HUD、背包、属性、技能、任务、系统菜单、关闭背包继续行走、书页叠加，共八项；均为 2560×1440，退出码 0、失败数 0，无待加载或越界位图。其他交易、储物及女主专用面板仅做离线原图对照，没有在剧情中逐一打开。程序、字体及地表算法与 `36a9dbb` 相同，复用该版本通过的 12 项原生检查，不为 PNG 替换重复测试同一源码。

运行目录仅替换上述 17 张 H1TX，玩家存档、配置和原始资源校验保持一致。详细指纹、截图、日志、安装记录见 `h1-mission-pc/evidence/seedvr-ui-validation.json`。

![实际 HUD](screenshots/seedvr-ui-city.jpg)
![实际背包](screenshots/seedvr-ui-inventory.jpg)
![实际属性](screenshots/seedvr-ui-attributes.jpg)
