# 主菜单背景 FLUX Tile

当前版本为文末的三处高强度局部增强；0.625 为保留的上一版。

2026-12-01 根据用户要求，为模糊的主菜单风景增加细节。资源 1 原来是 2560×1440 SeedVR 结果，逻辑尺寸 480×272；它同时包含标题、四个菜单按钮与底部英文，不能将整图文字一起生成。

复用已经验证的 FLUX.2 Klein 9B FP8 空间 Tile 链路：1024×1024 图块、128 像素重叠、8 步 Euler、种子 42，原图潜变量初始化，ReferenceLatent 条件。输入为接受的 2K SeedVR 背景，不额外使用 RealESRGAN。分别生成 0.5、0.75、0.625 三个强度：0.5 变化很小，0.75 改动骑士和部分景物，最终采用 0.625。生成细节是模型推断，不能称为恢复了低清原图中不存在的真实信息。

最终结果用相同坐标的局部 Lab 低频配色校正，保留细节高频。标题、按钮及英文核心区域共 1,064,681 个像素与旧底图逐字节相同，边界只向风景侧羽化；没有重写文字或更换字体。马具、衣褶及部分岩壁纹理比旧版清楚，远景和云雾保留原有的柔和效果。完整尺寸、逻辑尺寸、锚点和其他 1,231 个资源未改变。

母版及三个候选在 `assets/mission-menu-flux-tile-20261201/`，包括原图、提示、实际工作流、ComfyUI 任务 ID、原始合并 RGB、配色结果、保护图和最终 PNG。默认完整 profile 指向 `assets/mission-hd-scene/title-flux-tile-20261201/` 中的接受 PNG，原图和旧 profile 保留。回包继续使用已有工具，不需要运行模型。

独立原生解码器对新的 H1IP UI 成品执行 exact 比较，通过 RGB、Alpha 和几何完整性检查；成品仍按 UI 无损压缩。Windows SDL 的 2560×1440 主菜单实际运行通过，`failed=0`，无资源越界或未完成绘制。证据位于 `h1-mission-pc/evidence/menu-flux/validation.json`，实机图和局部对比在 `docs/screenshots/menu-flux-title.jpg`、`menu-flux-detail-comparison.jpg`。

已更新原 D 盘游戏目录与工作区完整压缩运行目录。只替换主菜单纹理及清单，用户存档、设置、程序和地图保持原样；D 盘旧文件在 `.update-backups/menu-flux-tile-20261201/`。此前已经生成的 ZIP 没有重新打包或发布。

本次 ComfyUI 使用仅本机端口 8188、关闭自定义节点和联网 API，输入／输出／用户目录都在工作区。首次启动时 Numba 缓存尝试写入只读安装目录而空转；已通过进程调用栈确认，并为该次服务设置工作区 `NUMBA_CACHE_DIR`、`TEMP`、`TMP` 和 CUDA 缓存目录后恢复。未修改 E 盘 ComfyUI 程序或模型。完成后已释放推理模型显存。

## 藤蔓、骑士与城堡的更强版本

用户反馈 0.625 对三处细节恢复不足，随后按区域分别增强。三个原画坐标为：藤蔓 `[0,0,512,1280)`、骑士和马匹 `[448,256,1088,960)`、城堡 `[1088,520,1856,1312)`。各自从第一版前的 SeedVR 底图取输入，避免对已经生成的细节反复叠加。区域按 2 倍尺寸运行同款 FLUX Tile，源潜变量去噪强度 0.875，分别约束叶脉／藤条、衣褶／皮革／马具、石材／窗拱／屋瓦。原生结果下采样至原区域大小，再用 48 像素带融合到此前 0.625 背景。

配色改为局部 Lab 色度校正，亮度校正限定在 ±4，以保留新材质的明暗和细纹。高强度会重建局部叶形、马具和建筑细部，不宣称这些是低清原图中可验证的真实细节；大构图、原图位置和屏幕几何继续保持。标题、四按钮和英文核心区域仍逐像素相同，三个区域之外的像素也与上一版一致。

母版在 `assets/mission-menu-flux-regions-20261201/`，工具为 `h1-mission-pc/tools/restore_menu_flux_regions.py`。每区保留原始裁图、完整工作流、任务 ID、原生 2 倍合并结果及配色后 PNG；完整 profile 指向 `mission-hd-scene/title-flux-regions-20261201/`。0.625 母版和 `profile-before-title-flux-regions-20261201.json` 保留供回滚。

此版再次通过独立原生解码器的 UI exact 检查及 Windows SDL 2560×1440 主菜单运行，`failed=0`、无绘制越界或未完成绘制。其他 1,231 个资源、程序、存档和设置未改变。证据在 `h1-mission-pc/evidence/menu-flux-regions/validation.json`；实机图及上版／本版局部对比分别为 `docs/screenshots/menu-flux-regions-title.jpg`、`menu-flux-regions-comparison.jpg`。已更新 D 盘安装目录和工作区压缩运行目录，ZIP 未重新发布，旧安装纹理在 `.update-backups/menu-flux-regions-20261201/`。
