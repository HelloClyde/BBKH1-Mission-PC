# 原图漏项补全

本轮已完成并安装。原始共1,233张图像；17号数字由原生C绘制，其余1,232项全部接入高清profile。本轮用真实SeedVR补齐913项，包括新增786项及重做已有127项；此前确认的319项保留。可编辑PNG、模型作业和接受记录在 `assets/mission-hd-scene/completion/`，原始 `assets/mission/` 不改。

保留已确认的角色、Tile 树木、光明城世界地表、水面和 UI 母版。17 号白／金数字继续由原生 C 生成，不送模型；最终位图 profile 应覆盖其余 1,232 张资源。

## 处理方式

- 彩色角色按真实 type4 描述提取方向与动作，沿用顺序帧 SeedVR、每姿势四帧上下文及新 BiRefNet alpha。上下文帧不增加游戏帧数。
- 纯轮廓阴影使用带白色留白的 SeedVR 光学图集；轮廓 IoU 小于 0.90 或面积比超出 0.90～1.10 时回退原顺序帧 SeedVR。已完成的序列结果不被图集覆盖。
- 透明光效和文字贴图分别在黑、白底上运行 SeedVR，再从两张新 RGB 求透明度与前景色。原 alpha 仅用于模型输入、放置和质量检查，不放大贴回输出。原有文字不另贴新字体。
- 静态人物头像使用一次中灰底 SeedVR RGB 加新 BiRefNet alpha，保留清晰的单个前景，避免把两个不同背景下生成的面部细节平均。彩色动作素材仍用上述顺序帧流程。
- 不透明图直接 SeedVR。大于九百万输出像素的静态图分有上下文重叠的区域处理，按预乘 RGBA 融合。
- 边界异常单独退回：例如 8114 号阴影曾生成画布边缘细线，增加 16 个逻辑像素的白色外部上下文后重做，画布和锚点不变。
- 倒地帧的红色血迹有时会被语义抠图遗漏。`actor_mattes.py` 从 SeedVR 新 RGB 的红色前景和局部光学边缘补全这部分透明度，保留原始模型 RGB、BiRefNet 结果及旧候选；不读取原 alpha。
- 青蛙 3301、3306、3311、3316 使用深蓝底 `(16,24,64)`；蛙人首领 3321 的黑色链锤改用白底。对照试验发现洋红底会给刀刃和盔甲染色，因此未采用。白底首领仍有三个姿势被语义抠图漏掉脚或细链，`repair_contrast_actor_mattes.py` 仅从新 RGB 的高对比前景和局部光学边缘补全，不套回原透明通道。

`omission_edges.py` 用原图边缘仅作检查，区分新增细线与原来就有的细杆，不修改输出蒙版。透明静态图检测到异常后补充 16 个逻辑像素的外部背景上下文，重新运行 SeedVR；`repair_missing_asset_edges.py` 可以保留旧候选并重建已发现的异常。像素及模型记录改变后须重新看对应检查页，不复用旧图的验收。

所有新 RGB 使用 `seedvr2_7b_int8_convrot.safetensors` 与 `seedvr2_ema_vae_fp16.safetensors`，一步 Euler、CFG1、Lab 校色及 tiled VAE。实际图、作业 ID 与输出校验值写入每资源记录，不以文件尺寸或插值算法名称冒充模型完成。

## 可中断生成和候选回包

以下保留本轮生成时的命令。当前完整版本普通回包只读PNG，不需重跑模型。若要复现生成起点，在独立素材工作副本中将 `profile-before-omissions.json`、`sources-before-omissions.json` 还原为 `profile.json`、`sources.json`；`completion/plan.json` 保留当时的913项计划。以下路径可以替换：

```powershell
python h1-mission-pc/tools/complete_missing_assets.py --assets assets/mission --base assets/mission-hd-scene --out E:/H1-completion/work --phase all --shadow-route atlas --comfy-input E:/ComfyUI/input
```

每次提交先保存 ComfyUI 作业 ID。中断后使用原命令续跑，已完成方向复用记录。不要清除 ComfyUI 内存历史后直接重提尚未下载的作业。

另一个终端可以只处理已写完的整组资源：

```powershell
python h1-mission-pc/tools/watch_missing_assets.py --assets assets/mission --base assets/mission-hd-scene --work E:/H1-completion/work --candidate E:/H1-completion/candidates --pack-out D:/H1-completion/textures
```

这一步输出可编辑 PNG、模型记录、轮廓检查及原生 H1TX 候选，不自动接受素材，也不安装到游戏。原压缩图格与动作图格不同时，工具先按全图的整数边界重组，再恢复原压缩图格；ID、帧数、逻辑尺寸和锚点均保留。

新动画完成整组候选后，可以跟随处理上述血迹蒙版漏项：

```powershell
python h1-mission-pc/tools/repair_missing_actor_mattes.py --assets assets/mission --work E:/H1-completion/work --candidate E:/H1-completion/candidates --pack D:/H1-completion/textures --watch
```

这一步只更改本轮新动画候选，不覆盖已确认的旧角色。所有生成及修正结束后，再完整执行 `pack_missing_assets.py`，刷新候选索引。修正后必须重新查看哈希改变的动作检查图。

`guard_missing_actor_padding.py` 可先预览极少数动作在远处空白区新增的杂点。全部动画生产者结束后才允许 `--apply`：它使用宽松的原包围矩形外加 8 个逻辑像素，仅清理遥远留白，不按旧轮廓裁切新透明通道。随后重建对应候选并更新修正记录。再完整执行 `assemble_missing_assets.py` 和 `pack_missing_assets.py`，同步完整索引。

`review_missing_assets.py` 输出对齐的原图／新图灰底／新图白底检查页。阴影可用 `--sampling resource` 查看每资源首帧与最差轮廓，所有姿势仍有数值检查；彩色角色使用默认的逐方向动作采样检查，并传 `--candidate` 加入装配记录中每方向最差轮廓。`--exclude-reviewed` 只复用校验值不变且已标记检查过的页面。

`audit_actor_local_contours.py` 进一步检查局部分区和独立部件，防止整体轮廓分数掩盖缺脚或断武器。`review_frog_feet.py` 放大每一个存活姿势的脚部；脚部检查不能替代全身和倒地姿势检查。背景试验工具 `compare_frog_backgrounds.py` 支持显式资源、方向和背景色，`restore_frog_backgrounds.py` 负责完成已选资源的所有方向。它们使用独立修订目录，不让运行中的总批次改写已审查帧。

局部检查记录每个扫描姿势的 SHA。`audit_actor_review_coverage.py` 只核对当前完整候选的动作采样是否出现在已查看、校验值未变的全身检查页中；修改过的帧必须补看。它不把“已查看”自动当成“已接受”，局部缺件及原生显示仍需分别处理。

`promote_actor_backgrounds.py` 只在全部 75 组生产者结束后接受已审查的背景修订，保留旧候选、原生纹理和 producer 状态，并更新哈希链。局部修订可以先在独立回包及原生验证通过后安装；完整 profile 仍等待总批次冻结。

`apply_missing_assets.py` 要求完整候选清单和与每张资源 receipt 哈希相符的验收记录，缺一张即拒绝生成“完整” profile。它先核对全部原图覆盖与新增 PNG，再复制新母版，最后原子更新 profile。不要仅因模型任务结束就手工填入通过结论。

`install_missing_assets.py` 将已接受 receipt 与原生纹理头、尺寸及冻结的生产记录绑定，默认只审计，使用 `--apply` 才安装。替换前按旧文件 SHA 保留版本，优先硬链接暂存后逐文件原子替换；存档、配置、程序和未选择的纹理受保护。部分安装必须显式指定资源，不能以此标记全量完成。

## 已接受母版的离线回包

完成本轮合并后，普通回包只读取仓库 PNG，不需要 ComfyUI、模型或 GPU：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission --profile assets/mission-hd-scene/profile.json --out build/data-2k
```

如只需重包本轮候选，可使用 `pack_missing_assets.py`；部分候选必须显式传 `--resources`，避免被当成完整交付。正式版本以完整 profile、接受记录和实际安装的纹理为准。

原生纹理按图格流式读取；完整表格可能超过一 GB。保持 2K 包现有 `cache_mb=512`，不要把整个动态图集预先拼成一张 GPU 纹理。个别旧压缩格式将整张阴影表当作一格，其新增最大单格内存会记录在验收报告中。

## 当前阶段

170张阴影／遮罩、668张静态素材、75组动画均已检查并安装，当前游戏有1,232个原生纹理文件，完整profile已切换。阴影检查覆盖 4,781 个姿势；静态检查修正了 19 张头像和 27 张其他贴图的边缘。四张稀疏粒子光效的硬阈值 IoU 较低，已对照原图检查其内容和位置。

Windows SDL 已验证城市阴影、男主八方向走路、300% 视野，以及九类合法物品输入的背包图标和选择操作。其他图标、头像和特效完成离线逐张对照，不表示所有剧情和技能已在游戏中触发。原生 C 及 SDL runtime 未修改。

5 组青蛙的 320 个姿势均完成局部轮廓扫描，280 个存活姿势完成脚部放大检查；另有全方向全身、倒地姿势对照。隔离存档通过原版定义和合法姿势输入，在未改动的 Windows SDL 程序中实测 7 个姿势，截图见 `h1-mission-pc/evidence/omissions/frogs/`。该测试验证显示和透明边缘，不代表剧情或战斗流程验收。

另外 3 组怪物完成 192 姿势局部轮廓检查、168 个存活姿势脚部检查及 5 个原生显示用例。浅色斧刃的特定方向保留完整的灰底 SeedVR 序列；白底和深蓝底试验不合格版本均归档。3262 是无独立 type5 定义的配色变体，原生检查采用兼容原怪物的属性及合法外观描述，不作为该变体剧情触发的证据。

75组动画的4,811个姿势全部完成当前PNG哈希绑定的局部检查，2,692个全身采样已逐页对照。94个实际Windows SDL显示用例覆盖74组角色：29个先前用例核对相同原生纹理、程序和追踪后复用，另有65个新用例；3021为无独立原描述符的三姿势备用图，仅完成PNG、图格及原生头的离线检查。完整接受、当前纹理头、安装和实际截图证据在 `h1-mission-pc/evidence/omissions/final/`。

3465 的第七方向细刀由白底顺序帧 SeedVR 恢复，其他七个方向复用已核对字节的结果；原本缺省的七个倒地姿势保持全透明。额外一个 SDL 外观用例确认实际加载指定姿势并显示完整刀刃。

3486 的第零、第四方向改用白底恢复深色靴尖，其他六个方向保持原结果，49 个姿势的 PNG 校验值不变。64 姿势局部检查无缺件标记，14 个存活脚部放大对照及两个实际 SDL 姿势显示已通过；无独立怪物定义的配色变体采用兼容原属性作外观验证。

3590 的第零、第二、第六方向改用深蓝底，修复浅色斧刃。第六方向一个姿势的深色脚部仍被语义抠图遗漏，按已记录背景从同一份新 RGB 补回光学前景，阈值为 40；其他五个方向保留，87 个姿势 PNG 不变。136 姿势局部检查、48 个脚部放大对照及 5 个实际 SDL 显示用例通过，包含 1.38 GB 动画文件的第 134 格及倒地姿势。七个原本缺省的倒地槽保持全透明。旧白底及浅色边缘阈值试验保留在工作缓存，未采用。

有明确背景的局部透明度补正可用 `repair_contrast_actor_mattes.py --revisions <修订目录> --resources 3590 --directions 0 2 6 --background-rgb 16 24 64 --minimum-contrast 40` 重放。必须先冻结完整修订组；普通回包仍只读取已接受 PNG。

3741 白虎的第零、第三、第六、第七方向改用深蓝底，其他四个方向及其32个PNG保持不变。第六方向另有两个姿势从同一份新RGB按24对比阈值补回深色前爪，未套回旧alpha。64姿势局部检查无缺件标记，28个脚部对照与7个修正脚部对照、四个实际SDL方向用例通过；显示验证稍向左放置白虎，使前爪避开HUD。

3795、3801 的灰色武器／白色刀光及 3811 的灰色尾甲在同一份 SeedVR RGB 中完整，语义抠图遗漏后直接补回新 RGB 的光学前景，不重生成 RGB。中性灰背景阈值为40，先保留已有V3彩色前景，再以原物体包围矩形外扩8逻辑像素清除远处画布噪点；不使用旧轮廓。192姿势局部检查无缺件，112个当前全身样本及八方向刀光已检查，五个SDL显示用例通过。证据见 `h1-mission-pc/evidence/omissions/neutral-weapon/`。

最终清理保留原包围矩形内的新透明轮廓。3213一帧远处杂点、3401两个原本空的倒地槽已处理；3765两个倒地帧分别使用6和3逻辑像素的宽松留白，清除背景小点；3851一帧长枪以8逻辑像素、向内像素取整保留边界。`guard_missing_actor_padding.py` 的 `--pose-padding 资源:方向:姿势:留白`、`--round-inward`、`--revision-name` 可重放精确位置清理，旧候选和原生版本保留。

本轮14项素材回归与10项角色透明通道测试通过；原生C/SDL源码及程序未变，复用16项原生C及20项普通回包检查。完整配置验证原图指纹、13,860张唯一PNG的尺寸和1,232个原生纹理头；913项安装文件均通过与冻结生产文件的同一文件关系确认，无需重复读取35.6GB纹理。程序、存档、配置及未选择纹理受安装器保护。光明城以外的29张地表地图仍未全部做邻接重建或逐场景剧情验收。
