# 雪原小镇城门 V17B RGBA 超分

雪原小镇地图 732 的城门描述符 8205 使用图像 8202。旧版抠图把门洞填成不透明灰块；本次按用户要求，从原始 188×232 RGBA 重新用 V17B ground step100 超分，保留模型生成的透明通道。另一朝向的 8203 与其他 1,231 项配方不改。

沿用已验证流程：LoRA 强度 1、种子 2026、最后一个官方 Turbo sigma 上的 guided 单步 Euler；原图只还原洋红键色并做预乘尺寸适配。在 1024×1312 条件画布上推理两个 1024×1024 竖向裁片，重叠区只混合新生成的预乘 RGBA，裁回接受的 1003×1228。未接 BiRefNet／SAM，未贴回原 Alpha，未做背景拟合或颜色匹配。逻辑图格、锚点与地图摆放保留。

原生裁片、输入、完整提示和结果在 `assets/mission-hd-scene/snowgate-lora-v17b-20261206/`。旧 PNG 和 `profile-before-snowgate-v17b-20261206.json` 保留。成品使用无损 H1IP，约 1.27 MB；原生解码逐字节等于新 PNG 对应的 BGRA，包含全部 Alpha。

![原版抠图后的灰色门洞](screenshots/snowgate-before-20261206.jpg)
![V17B 生成透明通道后的门洞](screenshots/snowgate-after-20261206.jpg)

两张图来自相同程序、配置及静态雪城场景的 2560×1440 实际渲染，分别加载旧纹理和新纹理；门洞已能透出后方地面。此检查仅验收素材及合成，不验证剧情进度，未修改玩家存档。详细来源及检查见[验收记录](snowgate-lora-verification.json)。

素材提交 `1ba13602` 的[自动构建](https://github.com/HelloClyde/BBKH1-Mission-PC/actions/runs/47561782948)已通过 Linux x64、macOS x86_64／arm64 和 Android ARM64 检查。完整 2K 发行包任务按工作流规则跳过；本地 2K 纹理已安装，程序文件不变。

复现需使用训练工程的环境与固定依赖路径：

```powershell
$env:PYTHONPATH='E:/qwen-image2.1_超分/.work/pydeps;E:/qwen-image2.1_超分/.work/source/DiffSynth-Studio-c6c916e42429bc278f952c93966a48e75db87e10'
$env:HF_HUB_OFFLINE='1'
& E:/conda-envs/comfyui/python.exe h1-mission-pc/tools/restore_snowgate_lora.py --resource 8202 --out build/snowgate-v17b-new
```

正常回包只读取接受的 PNG，不需要模型或 GPU。
