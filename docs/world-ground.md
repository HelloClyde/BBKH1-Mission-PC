# 按实际地图拼接后做 SeedVR

光明城此前的地面并不是完整 RGB 直接 SeedVR。450 张复用的小块保留旧结构恢复版本，运行时再平滑草地底色、叠加一张 SeedVR 草纹的亮度细节。这能减轻色块，但也会压掉草地颗粒；同一张小块出现在不同邻居间时，仍可能暴露原接缝。

本版按实际地图 742 的邻接位置处理地面图集 741：先拼原地图，在真实菱形交界的窄带内过渡底色并保留原颗粒，再运行既有 SeedVR2 7B INT8。56 个 640×384 原坐标上下文分别恢复为 3840×2304；沿用单步 Euler、CFG 1、Lab 校色和 512/128 的分块 VAE。没有使用 imagegen、FLUX 或 Qwen。

相邻上下文有 128 个逻辑像素的共同区域，预测在全局像素中心做归一化融合，之后才拆成 56 张按世界位置编号的 PNG 母版。相同的原小块在不同地点不再强制复用同一套 RGB。原地图布局、碰撞、剧情、建筑、人物、UI 和原 446 张 H1TX 保留。已确认的水面槽 12 及原空白格由地图几何排除，继续走旧绘制；没有放大旧透明 mask，也没有用抠图模型猜地面边界。

下图为实际游戏同一位置，左侧旧版，右侧新版：

![光明城草地对比](screenshots/world-ground-grass-comparison.jpg)

![光明城石路对比](screenshots/world-ground-road-comparison.jpg)

## 素材与回包

`assets/mission-hd-scene/world-ground/manifest.json` 保存地图指纹、坐标、模型作业、输入及 PNG 指纹；`jobs/` 保存实际送入 SeedVR 的上下文和工作流记录，`chunks/` 是已经融合、可编辑的接受母版。模型原始 RGB 缓存在生成时指定的独立 `--cache` 目录，普通回包只需要接受母版。水面和其他已确认素材不重做。

不运行模型、不依赖 NumPy/OpenCV 的离线回包命令：

```powershell
python h1-mission-pc/tools/pack_world_ground.py `
  --source assets/mission-hd-scene/world-ground --out build/scene-data/terrain
```

使用既有高清 profile 执行 `asset_tool.py pack` 也会自动包含世界地表；Windows 打包会保留 `data/textures` 和 `data/terrain`。回包校验 PNG 指纹及整张地图的完整覆盖，不接受漏块、重复块或尺寸错误。编辑 PNG 后需同步更新清单中该母版的 SHA256。

重新推理可运行 `restore_world_ground.py --assets assets/mission --base assets/mission-hd-scene --out <独立候选目录> --cache <独立缓存目录> --comfy-input E:/ComfyUI/input --pack <回包目录>`。作业 ID 在等待前落盘；重启脚本会检查原输入像素和已完成 RGB 指纹，不重复推理，也不覆盖其他素材目录。

## 原生读取与边界

`world-00741.h1wg` 为 945,709,100 字节的可寻址 BGRA 文件，采用 6 倍密度。原生程序只读取当前附近的小矩形，不把约 946 MB 文件整体加载进内存。资源号、原地图尺寸和全部图格的低 15 位指纹均须匹配；剧情改变地图格时自动退回现有地表路径，避免画出过期地图。文件缺失、截断或不匹配也安全回退。

运行期缓存仍是原来的 128×64 逻辑分块，带相邻保护像素，LRU 像素上限 64 MiB。100%～300% 视野按原规则选择密度；采样使用整数全局相位，邻块重叠像素在五档密度中逐字节相同。原图集和临时读取缓冲不计入这项 LRU 像素上限。

16 项原生检查通过，最后更新的地表集成探针再次验证了实际 RGB 替换，以及原地图格改变后回退。新增 5 项离线检查和既有 20 项素材回包检查通过。无模型 CLI 重包与接受文件 SHA256 相同。

Windows SDL 有四项旧版基线及六项新版验收：草地、石路、模型上下文交界、水岸、四方向行走和 300% 视野。新版日志确认实际使用世界地表；行走记录 103 个不同相机位置，最大 LRU 像素缓存 66,922,240 字节，小于 64 MiB。同位置水面内部的 42,789 个可见像素逐字节不变。完整证据见 `h1-mission-pc/evidence/world-ground-validation.json`。

这次完成的是光明城整张地面。另 29 张原地表地图只核对资源覆盖与尺寸，未按本链路生成或逐张实玩，详见 `assets/mission-hd-scene/world-ground-coverage.json`。保留原设计中的材质差异，不声称所有地图已经无缝或所有任务已经验证。已打开的旧游戏需保存退出后重启。
