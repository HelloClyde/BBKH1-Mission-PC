# 主角动画、原款退出菜单与地表补齐

本页记录原 400 图集批次的验证。后续[全部 28 套城镇／剧情 NPC](npc-assets.md) 又补入完整身体和 18 套阴影，该阶段 profile 共446项；当前完整1,232项配置见 [遗漏素材补齐](asset-omission-completion.md)。NPC的独立检查与运行证据见该页。

后续[地表与界面精修](surface-ui-detail.md) 已将本页的 168 张保持帧地表纳入 450 张统一上下文处理，并更新 21 张 UI 和动态高清字体。以下保留初批方法与当时的验收边界。

此次沿用原图超分流程。此前临时尝试的代码重绘菜单和 imagegen 新路面材质改变了设计，已经排除在运行包、母版和本次提交之外。菜单保留原雕花、字体和四个选项；道路继续恢复原材质、配色与布局。此前用户单独要求制作的 GPT 水面仍保持原有版本。

## 已接入范围

| 项目 | 实际内容 |
| --- | --- |
| 角色 3001 / 3100 / 3181 | 24 个朝向动作表、400 个原姿势槽，包含 7 个原本为空的槽 |
| 主角走路 | 男女主角各 8 个方向、每方向完整原动作表，统一接入；没有混用单方向高清试验 |
| 退出菜单 28 / 29 | 采用已缓存的 SeedVR 原图结果；未改文字、图格、裁剪或点击区域 |
| 行走路线的地表 | 168 个去重帧，关联 7 张图集的 1,073 个资源槽，使用原图静态保持帧 SeedVR |
| 运行包 | 400 个 H1TX 文件，6,068,441,868 字节；实际画布 2560×1440 |

角色继续使用同一朝向内全动作表、每姿势 4 帧保持的视频 SeedVR，再由 BiRefNet 从新 RGB 生成 alpha。400 个槽检查了尺寸、空槽及轮廓；无丢失非空槽或虚构空槽。非空帧最低轮廓 IoU 约 0.708、面积比约 0.774～1.016。已抽查全方向的待机、行走、攻击外观，指标不等于逐帧美术质量保证。

男主姿势 15 的白色剑光在 RGB 中存在，但部分被通用抠图模型漏掉。此处使用新 RGB 的亮度从中性底恢复附加 alpha，并排除连接推理边界的白边伪影，再与 BiRefNet alpha 合并。没有放大套用原 mask。菜单仅去掉新 RGB 中与外边界相连的中性底色，保留封闭区域内的灰色金属和细雕花；选中按钮图原本不透明，直接使用 SeedVR RGB。

地表在同一 SeedVR 视频图中输入 5 个相同的原始图格，只取中间结果，不混入其他图格，也不添加新材质；固定菱形 alpha 来自地形几何。3×3 重复纹理上下文及提高采样分辨率的试验出现块状/网格，未采用。记录见 `ground-held-review.json` 和 `ground-held-jobs/`。

## 构建与复现

正常构建选择高清 profile：

```powershell
python h1-mission-pc/tools/build.py --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --build build/mission-2k `
  --sdl2-dir /path/to/32-bit-SDL2/lib/cmake/SDL2
```

已提供 PNG 母版，重新打包不需要 GPU 或 ComfyUI：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out /path/to/game/data
```

重新做模型恢复时，先用既有 `upscale_animations.py` 完成三套角色全部方向，再用 `prepare_hd_completion.py --base ... --out ... --temporal ...` 合并。`restore_faithful_surfaces.py --phase menu` 读取 SeedVR 缓存原菜单，`--phase ground --frames ... --comfy-input ...` 恢复指定的原 741 地表索引；本次索引可从实际 `TEXTURE_TILE 741` 日志提取。各工具支持独立输出目录，保留原素材及已提交作业 ID，恢复时不重复生成完成的结果。

运行验收需要 `data/lyxz1.lysav` 中的已知光明城测试存档。工具复制到新的独立目录，测试不会改动原存档：

```powershell
python h1-mission-pc/tools/verify_scene_visibility.py --game /path/to/game `
  --run-dir /path/to/new-check-directory --desktop
```

## 验证边界

Windows SDL 的标题、读档、移动、42.5 秒八方向路线、原款菜单及返回游戏共 6 项通过。`TEXTURE_TILE 3001` 确认所有 8 个方向都加载了走路帧，而非仅验证 PNG 存在；没有漏绘待定对象或正面积图格越界。400 个纹理头与文件长度均通过检查。图形与分辨率 C 检查 2/2、新增素材装配/透明细节检查 3/3 通过，未修改的排序等检查复用已有结果。

程序 SHA-256 为 `74b07e07c17a6cc3933485b95596412d32571d3017f33e711528dfb9ae40837c`。原 DataLib/index 与源档逐字节相同。完整证据见 [运行记录](../h1-mission-pc/evidence/hd-completion-validation.json) 和 [角色轮廓记录](../h1-mission-pc/evidence/hd-completion-actor-coverage.json)。第一轮运行包漏复制测试存档，检查正确地停在主菜单并报失败；显式补复制后以上 6 项通过，没有放宽断言。

此批次原先未包含的 28 套 NPC 已由后续批次补齐。当时未覆盖的74组敌人及其他遗漏素材现已由 [后续批次](asset-omission-completion.md) 补齐；全剧情逐场景验收仍不在本页范围内。

![原款退出菜单的实际游戏画面](screenshots/completion-menu.jpg)
![主角与地表的实际游戏画面](screenshots/completion-city.jpg)

下面为 PNG 母版的八方向走路预览，非实际游戏录像：

![男主八方向素材预览](screenshots/completion-walk-3001-eight-directions.gif)
