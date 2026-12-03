# 全地图 FLUX Tile 地表

2026-12-01 用户确认高重绘试做后，要求替换全地图地表、查看完整地图效果。12 月 3 日 30 张地图、2,020 张独立非空图块全部完成并安装试用后，用户认为不如 LoRA V17B，已撤回本轮 FLUX 地表。当前游戏和完整 `assets/mission-hd-scene/profile.json` 均恢复到 V17B，其他 1,202 项资源配方保持原样。本目录的母版与对比仍保留，技术检查通过不等于用户美术验收；`completion.json` 与 `acceptance.json` 已明确标记撤回。本次没有推送 Git 或重新发布安装包。

恢复记录为 `assets/mission-hd-scene/ground-lora-restored-20261203.json` 和工作区 `build/map-lora-restored-20261203/`：33 个原文件按安装前指纹恢复，移走 2 个 FLUX 新增元数据，设置／存档字节保持。30 个纹理与此前通过验证的 V17B 安装完全一致，程序与 SDL 未改变，因此复用旧解码和六组 Windows SDL 证据，没有重复运行未受影响的测试。FLUX 成品在游戏 `.update-backups/map-flux-rejected-20261203/` 另作保留；当前运行中的游戏需重启刷新纹理。下文记录已撤回试验的生成方式和历史检查。

## 输入与导出

使用已验收的 LoRA V17B 边缘修复版作为参考，保留原始 `assets/mission/`。从原地图实际摆放位置，按运行时菱形归属采样连续地面；把多张相邻中心一起推理，每张中心外围至少保留一圈真实邻居。空白与真实透明区域的输入 RGB 用周围有效地面拟合，不把洋红色键送入模型。

稀有图块按实际覆盖范围缩小上下文，最小逻辑范围 192×96，最大 512×256。按 6× 密度拼输入，以 12× 密度推理，再缩回 6×，按原世界位置裁出 384×192 的中心。逻辑尺寸仍是 64×32，图集行列、图格位置、地图坐标不变。

本轮只重绘地面 RGB，逐字节保留上一版已生成并验收的 6× Alpha，避免海岸、地形过渡和空白边缘拓扑改变。没有把原始低清 Alpha 放大套回。窄边 RGB 继续检查外来材质／键色，透明像素 RGBA 清零。旧边缘修复中的透明度清理不会改变本轮输出 Alpha；若其清零了仍应可见的 RGB，从本次原生上下文恢复。

## 工作流

- FLUX.2 Klein 9B FP8；`qwen_3_8b_fp8mixed` 文本编码器；`flux2-vae`。
- 官方空间 Tile 节点：1024×1024、128 重叠、种子 42、强度 1.0、4 步 Euler、参考潜变量。
- 提示词只约束输入已有材质、覆盖和尺度。初版把多种地面列进通用提示后产生了错误石板／木地板，已弃用；接受候选来自 `mission-map-flux-all-20261201-v2` 的严格材质提示。
- 雪地图 732／746／754／758／764／768／838 另外使用粉雪、冰晶和冰面提示，避免通用地面提示把白地变成铺石。已产生的通用雪地整幅候选归档在 D 盘 `rejected-neutral-snow/`。裸土和雪／冰分别取通用与雪地 FLUX 输出，按接受的 6× RGB 材质分布作柔和组合，保持原来的裸土区、道路和冰面覆盖；不是使用低清 Alpha 分割。已有通用推理直接复用，缺少的通用材质基底另作记录推理。`restore_snow_material_mix.py` 和 `snow-material-layout.json` 保留两路模型、任务 ID、原生指纹及组合策略；仅完整图块就绪后才进入这一阶段。
- 缩回 6× 后做局部 Lab 色度匹配，通常亮度校正限于 ±4。原参考中明亮、冷色／中性的地表另恢复其低频亮度，防止雪地被模型压成灰黑岩面；保留本次生成的细纹和 Alpha，不以旧 RGB 覆盖新细节。这一步有独立的逐图格前后指纹与断点日志。
- 前 15 块使用 PyTorch Attention；第 2 块曾验证独立空间样本 batch=2，随后恢复 batch=1。第 16 块起使用本机已有的 SageAttention。固定输入／模型／种子／步数／尺寸实测 106.361 秒 → 92.328 秒，RGB 平均绝对差约 2.00/255，实际画面已检查；这是单块计时，不保证全量同等提速。

## 母版与重现

`assets/mission-map-flux-all-20261201-v2/` 保留中心 PNG、输入来源指纹、地图与裁切计划、实际 API 工作流、任务 ID、原生输出指纹及 Alpha 验证。12 月 3 日恢复时，因 D 盘余量不足，将原生上下文与输入复制到工作区 `build/map-flux-contexts-20261203/` 后继续，D 盘保留暂停时的快照。实际位置记在 `inference-records.json`；游戏使用的可编辑中心 PNG 保留在仓库。

批处理脚本：`h1-mission-pc/tools/restore_map_flux_all.py`。已提交任务持久化后才轮询；恢复时复用原任务 ID／已校验中心，不盲目重提。对服务器的清理仅删除已经下载、验证并留存母版的本批输入／输出副本。

```powershell
& E:/conda-envs/comfyui/python.exe h1-mission-pc/tools/restore_map_flux_all.py `
  --out assets/mission-map-flux-all-20261201-v2 `
  --scratch '<工作区>/build/map-flux-contexts-20261203' `
  --comfy-input '<本地 ComfyUI input 目录>' `
  --comfy-output '<本地 ComfyUI output 目录>'
```

`verify_map_flux_all.py` 检查唯一中心、尺寸、Alpha、透明区清零与键色。完成后普通回包只读取接受 PNG，使用配套的连续地面图集渲染器和 `terrain/atlas-ground.h1at`，不需要 ComfyUI 或 GPU。

## 整图对比与验收

`docs/map-flux-all-comparison/index.html` 对比原始、已接受 LoRA、本次 FLUX，支持 30 张地图、同步缩放／拖动、原生图块与全图概览。生成期间未完成位置明确标注并暂用旧版；最终必须显示所有图格完成。对比母版不含建筑、人物或成品包有损压缩。

```powershell
& E:/conda-envs/comfyui/python.exe h1-mission-pc/tools/build_map_flux_all_comparison.py `
  --latest assets/mission-map-flux-all-20261201-v2 --out docs/map-flux-all-comparison
& E:/conda-envs/comfyui/python.exe h1-mission-pc/tools/serve_foreground_comparison.py `
  --port 8769 --gallery docs/map-flux-all-comparison --allow-pending-images
```

最终验收边界：全部唯一 PNG 的几何与 Alpha；30 张成品图集用原生解码器验证；Windows SDL 2560×1440 的砖道、透明过渡、水面、移动、300% 视野、熔岩和雪地七组场景；用户存档和设置保持不变。尚未执行的项目不能称为通过。原始素材、上一版母版及安装前资源保留，用于回滚。

12 月 3 日实际结果：2,020 张 PNG 尺寸和 Alpha 全部通过，保留键色及菱形外非零像素均为 0；30 张 H1IP 图集均通过原生解码，Alpha 无损。成品 RGB 沿用用户接受的质量 75 有损压缩，30 张纹理合计 312,861,235 字节；仓库 PNG 母版保留。七组 Windows SDL 场景均正常加载新图集，`failed=0`，没有待绘制／越界位图；已人工查看砖道、雪地、熔岩、300% 视野的实际游戏截图。此处仅验证 Windows 数据更新，不代表重新完成 macOS／Android 运行验证。

整图页 30 张地图均标记完成，4,192 个声明 URL 的本地 HTTP 检查全部通过。本轮本地浏览器控制不可用，未重做浏览器交互验收；缩放／拖动沿用此前已验证且未修改的前端。实际记录位于工作区 `build/map-flux-install-20261203/` 的 `build.json`、`textures/*.json`、`runtime.json`、`gallery-validation.json` 和 `installation.json`。本地更新替换 35 个文件、312,955,868 字节，四个设置／存档文件逐字节保留；旧游戏资源在游戏目录 `.update-backups/map-flux-20261201/`。

高重绘会改变细小石纹、草叶和石粒；真实邻接上下文改善局部连贯性，但同一图块在不同地图位置复用，仍可能有材质或明暗接缝。需要同时查看完整地图与原生细节，不能把局部连续生成等同于所有邻接无缝。
