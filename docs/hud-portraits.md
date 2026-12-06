# HUD 人物头像

当前HUD6／37已在保留这两张人物头像的基础上，将金框和透明细节换为[原图V17B超分版本](hud-v17b.md)。下述2026-12-04组合方法保留作历史复现，不用于覆盖当前边框。

男女主角左上角头像分别以原 HUD6／37 为身份和朝向参考，使用内置 image_gen 重绘。男主保留红色上扬发型、瘦长脸和深色盔甲；女主保留金色侧分刘海、蓝眼睛和绿色衣装。完整提示词、参考裁图、生成原图和贴回后的 HUD 均在 `assets/mission-hd-scene/portraits-20261204/`。

重绘图缩至原有头像开口，并避开右侧向内延伸的金色卷饰。HUD 逻辑尺寸仍为 84×193，物理尺寸仍为 448×1022；原透明度逐字节保留，头像矩形以外的 RGBA 不变，其他资源配方不变。原 SeedVR PNG 和替换前 profile 均保留，可回滚。生产压缩继续使用既有 UI 无损路径。

原绘制代码对整个 HUD 使用 70% 混合，树叶和建筑会透过脸部。`game/ui/character.c` 现在在原混合绘制后，单独以不透明方式绘制逻辑坐标 `(4,4,40,47)` 的头像区域；其他面板继续沿用原透明效果。仅替换 PNG 无法修复这一点，因此需要配套新版程序。

仅复现2026-12-04旧版头像组合时无需模型：

```powershell
python h1-mission-pc/tools/rebuild_hud_portraits.py --root assets/mission-hd-scene --assets assets/mission --out build/hud-portrait-textures
```

生成模式与完整提示词见 `generation.json`；组合、透明度及原生纹理检查见 `completion.json`。运行时截图与验证见 `h1-mission-pc/evidence/ui/hud-portraits-20261204.json`。

Windows x86／x64 构建和 64 位数据窗口探针通过。实际 Windows SDL 2560×1440 对照检查了旧版男主、新版男主及女主 HUD；两张新头像的三个人脸内部采样点与不透明母版 RGB 完全一致，HUD 下方框体对照逐像素相同。女主检查使用私有存档的合法性别字段，仅验证女主 HUD 选择与绘制，不代表女主剧情全流程验收。

![新版男主头像的游戏截图](screenshots/hud-portrait-hero.png)
![新版女主头像的游戏截图](screenshots/hud-portrait-heroine.png)
