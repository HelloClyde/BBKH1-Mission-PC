# 传送台 V17B RGBA 超分

八角形传送台 8342 和配套阴影 8344 的旧版中央镂空处残留灰色不透明区域。两套原始图均为 146×113，每套三个状态的像素相同，因此各生成一次后复用。

按用户指定，原始低清图只将游戏洋红键色还原为透明 RGBA，再直接交给训练工程 `qwen_rgba_sr.py infer`，采用 V17B ground step100、强度 1、种子 2026、`--guided --redraw --native-alpha --long-edge 779`。不做额外背景拟合、不接 BiRefNet／SAM、不重贴原 Alpha。官方尺寸入口在一次 RGBA 推理中输出 779×603；成品按既有游戏显示比例适配为 779×598，逻辑图格和锚点不变。阴影只将 RGB 归零，新模型 Alpha 保留。

模型、输入指纹和完整命令在 `assets/mission-hd-scene/portal-lora-v17b-20261204/*-inference.json`，原始 RGBA、原生模型输出及运行 PNG 均保留。复现工具为 `h1-mission-pc/tools/restore_portal_lora.py`，分别选择 `--resource 8342` 和 `--resource 8344`。原 PNG 和 `profile-before-portal-lora-v17b-20261204.json` 用于回滚，其他资源配方保持一致。

两套原生 H1TX 的六个图格与运行 PNG 逐字节核对。实际 Windows SDL 2K 检查使用私有光明城存档：原传送 NPC 坐标保持不变，仅将未激活的 1126 描述符换为合法的激活外观 8343，让原引擎同时绘制传送台和阴影。前后截图确认地面可通过镂空看到，未修改或声称验证传送交互及剧情流程。游戏程序未改动，验证见 `h1-mission-pc/evidence/portal/lora-v17b-20261204.json`。

![旧传送台灰色镂空残留](screenshots/portal-before-20261204.jpg)
![V17B 原生透明通道传送台](screenshots/portal-after-20261204.jpg)
