# 2K 场景试玩与对象消失修复

> 本页记录第一批 397 张静态场景的候选和排序修复，下面的程序指纹、截图及“角色沿用原版”均属于当时的范围。后续主角动画、原款菜单和地表补齐见 [当前补齐版](hd-completion.md)。

此前启动目录仅接入水面和代码数字，不能当作完整 2K 美术包。本次独立包接入 [397 张菜单、地图和静态场景图集](../assets/mission-hd-scene/README.md)，包含标题背景、菜单及城镇地表和建筑；人物动画继续使用原素材。逻辑坐标、纹理像素尺寸和输出画布保持分离，实际帧缓冲为 2560×1440，窗口初始为 1280×720。

`native/game/world/render_order.c` 中的 `g_render_sorted_objects` 已是 `short *`，旧代码再次将下标乘 2，导致遍历跳项、移动时删除错误条目。原素材和 480×272 输出同样会复现。初始城镇有 237 个对象和 33 条依赖，旧代码每帧留下 122 个未绘制对象；离线检查确认依赖图无环。本次修复基础序列的访问和移除，未改动遮挡关系或碰撞规则。

`native_render_order.c` 直接调用生产排序实现，验证 237 个对象只遍历一次、反向依赖、100 次实际移动重排和数组边界守卫，共 24,174 次对象访问。同一探针对旧源码返回失败，对修复源码通过。游戏还保留有上限的 `RENDER_PENDING` 和正面积裁剪越界诊断，便于继续定位其他地图问题。

打包与运行：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out /path/to/game/data
```

将当前构建的 `h1_mission.exe`、32 位 `SDL2.dll` 放到该游戏目录，并使用：

```ini
[display]
window_width=1280
window_height=720
render_width=2560
render_height=1440
filter=linear
[assets]
texture_directory=data/textures
cache_mb=512
```

从已完成 SeedVR 阶段的缓存重新生成静态场景 profile，可用以下命令。已有合格输出直接复用，不重复提交 GPU 作业；输出目录必须和缓存分开。原素材始终独立保存。

```powershell
python h1-mission-pc/tools/prepare_scene_profile.py --cache /path/to/seedvr-cache `
  --out /path/to/scene-profile --comfy-input /path/to/ComfyUI/input
```

定向 C 检查及实际游戏验收：

```powershell
cmake --build build --target h1_mission_render_order_probe h1_mission_ui_digits_probe `
  h1_mission_resolution_probe h1_mission_graphics_probe
ctest --test-dir build -R 'mission_render_order|mission_ui_digits|mission_resolution|mission_graphics_colors' `
  --no-tests=error --output-on-failure
python h1-mission-pc/tools/verify_scene_visibility.py --game /path/to/game `
  --run-dir /path/to/new-private-check --desktop
```

游戏验收器使用私有存档副本，保留原存档；不可变资源使用同卷硬链接。依次检查菜单、读档、向东移动及 42.5 秒往返路线，保存配置分辨率的截图、纹理加载记录和排序诊断。完整流程与所有地图、战斗、剧情的验收是不同范围。

本次结果：四项 C 检查全部通过，旧排序源码在新回归探针下明确失败；Windows SDL 四项实际游戏检查全部通过，未出现 `RENDER_PENDING` 或正面积 `BITMAP_OUTSIDE`。2K 程序 SHA-256 为 `ba1912de4baf53d81f545af842fadaf54db3a10910e3ab0c562076644e5355cc`。所有 397 个纹理文件头和长度校验通过，原 DataLib/index 字节保持一致。关键输入指纹、实际加载 ID 和截图范围见 [机器记录](../h1-mission-pc/evidence/scene-visibility-validation.json) 及 [C 检查日志](../h1-mission-pc/evidence/scene-native-checks.txt)。

以下为该候选的实际游戏画布缩图，原始验收图为 2560×1440；角色和头像仍使用原美术。

![2K 标题菜单](screenshots/scene-2k-title.jpg)
![2K 光明城地表与建筑](screenshots/scene-2k-city.jpg)
