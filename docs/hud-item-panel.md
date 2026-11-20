# 物品整理面板按原图恢复

右侧物品 HUD 为资源 11，原逻辑尺寸 83×97，2K 纹理尺寸 443×514。上一轮将原字去掉后贴了 Noto 粗体，金底铭牌也更亮、更突出，改变了原版的细字与雕花观感。

当前保留完整原图与原字，合成白底并加 16 个原像素的上下文留白，直接执行已有 SeedVR 单步链路。没有去字、替换字体或额外配色处理；所有完全不透明像素与实际模型 RGB 相同。新透明度从整张带留白的模型 RGB 外部白色连通区及边缘覆盖率推理，再裁回原图格，保留黑色内底与内部白色点状分隔线。旧方法先裁边再寻找腐蚀后的原透明区种子，漏掉了细小透明边角；新方法不依赖这些旧 mask 种子。

只修改此资源。其余 16 张 HUD／面板、原字直接 SeedVR 的传送书、32 张树木及其他纹理保持。C 绘制逻辑、透明度参数、点击区域、逻辑尺寸和程序没有修改。

工具默认只处理策略文件中的资源 11，输出到独立候选：

```powershell
python h1-mission-pc/tools/restore_seedvr_ui.py --assets assets/mission `
  --base assets/mission-hd-scene --out build/hud-original-review `
  --comfy-input E:/ComfyUI/input
```

接受的原图、完整原字输入、实际 RGB、带留白 RGBA、工作流在 `assets/mission-hd-scene/hud-item-direct-jobs/00011/`，记录见 `hud-item-completion.json`。其他 16 张的先前作业保留为历史。正常 PNG 回包不需要模型或 GPU。

3 项定向检查通过，覆盖原输入文字像素、黑底与内部白点保留、单像素透明边角。默认 CLI 使用同一已记录模型作业复现，PNG 和 profile 逐字节一致。Windows SDL 执行五个用例：原素材参考、旧 HD 对照、新 HUD、打开背包、关闭返回。候选三幅视图已检查，退出码与失败数均为 0，无待绘制资源或越界；私有存档未变化。原素材参考由当前 C 移植程序禁用 H1TX11 后直接读取原 DataLib 绘制。完整证据为 `h1-mission-pc/evidence/hud-item-validation.json`。

下图均为实际 2560×1440 游戏帧的同位置裁剪，左为原素材参考，中为修复前，右为修复后：

![物品 HUD 原图与前后对照](screenshots/item-hud-comparison.jpg)

现有 2K 包仅替换一个 H1TX，存档、配置、程序与其余 445 个纹理保持。已打开的游戏需保存退出后重新启动，以清除旧 HUD 缓存。
