# 枯树与仙人掌 V17B RGBA 修复

2026-12-04，按用户截图替换绿洲地图（788）中的枯树 8274 和球形仙人掌 8315。旧枯树枝条间残留灰色不透明块，旧仙人掌边缘也有抠图残留。

输入来自原始 `assets/mission/images/08274.png`（400×287）和 `08315.png`（81×67），仅将游戏洋红键色转换为透明 RGBA。使用 Qwen-Image-2.1 Turbo V17B ground step100，强度 1、种子 2026、官方最后一个 Turbo sigma 上的 guided 单步 Euler。未接其他抠图模型、未贴回原 Alpha、未混入旧高清结果或做颜色匹配。

枯树保持原运行尺寸 2133×1519，采用已验证的 1024 像素空间块及至少 256 像素重叠，共六块；仙人掌保持 432×355，含透明留白的一块。模型输入由原始 RGBA 以预乘方式适配尺寸，透明 RGB 保持零。重叠区域只混合新生成的预乘 RGB 和 Alpha，最后去除留白。成图是空间块拼接，不能称为整幅原生单次生成。逻辑图格、锚点和地图摆放记录保持原样。

母版、原始 RGBA、模型分块和提示记录在 `assets/mission-hd-scene/desert-props-lora-v17b-20261204/`。复现工具为 `h1-mission-pc/tools/restore_desert_props_lora.py`；使用训练工程现有 Python 环境及 `.work/pydeps`、固定 DiffSynth 源码路径，设置离线模式和 `PYTHONDONTWRITEBYTECODE=1`。新任务使用新的输出目录，完成回包不依赖 GPU。

Windows SDL 2K、175% 视野，在地图 788 同一合法位置使用私有存档完成前后截图。两张原生 H1TX 的 RGBA 与新 PNG 逐字节一致，确认游戏实际加载两组纹理、枝条空隙能透出沙地、HUD 保持一致。只更新两组共享资源，所有引用它们的地图会使用新版；未逐张地图重新游玩，也未更改角色、地面、天气或程序。

验证索引：`h1-mission-pc/evidence/foreground/desert-props-20261204.json`。原始低清素材与旧高清 PNG 保留，更新前 profile 在 `profile-before-desert-props-lora-v17b-20261204.json`。
