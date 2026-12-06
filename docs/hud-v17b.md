# 左上角HUD的V17B原生RGBA超分

用户指定从原始低清HUD重做金色卷饰和透明细节。原图6／37在头像外逐字节相同，因此原图6只运行一次整图V17B，男女主共用新的边框；随后将已确认的高清头像合成到各自开口中。

模型输入只做洋红透明键色还原、预乘RGBA尺寸适配和透明留白。使用固定的V17B ground step100检查点、强度1、种子2026、官方最后一个Turbo sigma上的guided单步；输入512×1088，输出裁回448×1022。保留模型生成的RGB和Alpha，没有接BiRefNet／SAM、没有贴回原遮罩、没有颜色匹配。头像开口内只合成此前确认的人物图，开口外RGBA与新模型输出完全一致。

HUD逻辑尺寸仍为84×193，状态条、快捷框和锚点不变。原版面板70%混合和头像单独实绘沿用现有程序。本次不修改游戏代码、技能图标或其他HUD资源。

![同一雪原小镇场景的实际渲染对比](screenshots/hud-v17b-comparison-20261206.jpg)

![棋盘背景透明度对比](screenshots/hud-v17b-alpha-20261206.jpg)

母版、输入、原生模型输出、检查点指纹、提示词及组合结果位于 `assets/mission-hd-scene/hud-lora-v17b-20261206/`。`previous-resources.json`保留上一版选择器，旧PNG和原始素材保留。普通回包读取完整 `profile.json` 中接受的PNG，使用既有UI无损压缩，无需GPU。

重新推理使用训练工程的固定DiffSynth环境，在其`.work/pydeps`及固定DiffSynth源码目录已加入`PYTHONPATH`后运行：

```powershell
python h1-mission-pc/tools/restore_hud_lora.py --out build/hud-v17b-new
```

验收使用与上轮修复相同的Windows x86_64程序，在独立雪原小镇存档中检查旧男主HUD、新男主HUD和新女主HUD。两张新头像的三个人脸内部采样点与母版RGB误差均为0。两张成品贴图经原生解码检查，RGB和Alpha均无损；玩家存档与配置未改。女主场景仅验证合法性别字段选择HUD，不代表女主剧情全流程验收。详细版本和证据见[验收记录](hud-v17b-verification.json)。

已安装到本地2K版，旧纹理已备份。此提交的[跨平台检查](https://github.com/HelloClyde/BBKH1-Mission-PC/actions/runs/47602233766)已通过Linux x64、macOS x86_64／arm64及Android ARM64模拟器。
