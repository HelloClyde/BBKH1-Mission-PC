# 手柄操作

原生 C 版通过 SDL2 GameController 接入标准手柄。启动前连接和游戏中热插拔均可；键盘、鼠标与手柄可同时使用。支持 SDL2 已识别的 Xbox、PlayStation 等标准映射设备，USB/蓝牙连接取决于系统驱动和 SDL 是否识别该设备。

| 手柄输入（SDL / Xbox 布局） | 对应键盘 | 默认游戏操作 |
| --- | --- | --- |
| 十字键、左摇杆 | 方向键 | 移动、选择；摇杆支持对角方向 |
| A / PlayStation ×（下方键） | Enter | 确认、交互、推进剧情 |
| B / PlayStation ○（右方键） | Esc | 返回、取消、场景中打开系统菜单 |
| Start / Options | Esc | 系统菜单、返回 |
| X / PlayStation □（左方键） | J | 普通攻击 |
| Y / PlayStation △（上方键） | K | 施放当前技能 |
| Back / Share | P | 背包 |
| 左摇杆按下 | I | 角色属性 |
| 右摇杆按下 | Y | 技能 |
| 右摇杆向上推一次 | Tab | 收起／展开小地图；回中后可再次切换 |
| 右摇杆向下推一次 | Z | 打开右下角物品整理列表；回中后再次下推返回 |
| LB / RB | PageUp / PageDown | 切换武器 |
| LT / RT | Q / E | 使用快捷生命/法力物品 |

地图移动支持 WASD 和方向键；菜单选择仍用方向键。默认 J 普攻、K 技能、Q/E 快捷药品，L 任务，R/T/F/G/C/V 为六个技能快捷键。一级角色无需升级即可移动和普攻；技能需先学习，安全区仍遵循原版的攻击限制。

仅完整的原版默认表会自动迁移，自定义绑定不覆盖。如果自定义表仍占用 W/A/S/D，保留方向键移动，避免一个键同时触发动作和移动。手柄 X/Y、LT/RT 和 Android 虚拟攻击/技能键跟随当前动作绑定，修改后也不会遗留旧键的按住状态。

姓名输入框可以用 A 确认、B 取消；录入文字仍使用键盘或系统输入法，退格支持按住连删。操作系统原生消息框遵循系统输入方式。

摇杆触发阈值为 11000，回中释放阈值为 8000（SDL 轴满幅约 32767）。回差避免摇杆在边缘漂移时反复触发；持续向上／下推不会反复切换。扳机使用相同阈值。右摇杆水平方向和 Guide/Home 键不分配游戏动作。

右下角物品整理列表打开后，十字键／左摇杆上下选择，A／× 拾取当前物品，X／□ 丢弃当前物品，B／○ 返回，LB／RB 向上／下滚动列表。丢弃仍执行原版剧情物品保护。Back／Share 打开的是背包。按钮对齐和操作检查见[物品整理修正](loot-panel-controls.md)。

窗口失焦时清除按住状态，失焦期间忽略手柄操作；回到游戏后重新按下按钮或推动摇杆。拔出手柄会释放它持有的键，但不会释放键盘或另一只手柄仍按住的同一个键。同一手柄的十字键和摇杆也独立合并，最多接入四只手柄控制当前单人游戏。

## 未识别的设备

可将 SDL2 格式的 `gamecontrollerdb.txt` 放在 `h1_mission.exe` 旁，然后重启游戏。平台层在打开设备前加载这个可选文件，也保留 SDL 的 `SDL_GAMECONTROLLERCONFIG` 映射环境变量。它负责设备物理布局，不修改游戏内的快捷键设置。映射格式参考 [SDL2 官方 GameController 文档](https://wiki.libsdl.org/SDL2/SDL_GameControllerAddMapping)。

## 代码与验证

- `h1-sdl-runtime/src/controller.c`：设备生命周期、标准映射、摇杆死区和扳机。
- `h1-sdl-runtime/src/input.c`：键盘与多个手柄合并，输出 H1 的按下/松开事件和持续状态。
- `h1-mission-pc/native/platform/graphics.c`：姓名输入框共享输入转换入口。

```powershell
cmake --build build --target h1_controller_probe h1_mission_controller_probe h1_sdl_probe
ctest --test-dir build -R "h1_controller_input|mission_controller|h1_sdl_runtime" --output-on-failure
```

测试使用 SDL 官方虚拟手柄 API，通过真实设备注册、映射和事件队列进入游戏接口，不直接写入成功状态。覆盖启动前连接、热插拔、14 个按钮映射、扳机、摇杆回差/反向/对角线、混用键盘、多个设备、拔出释放、失焦清理和姓名框 A/B 操作。平台测试为 dummy 驱动；另有 Windows/SDL 实际游戏回归。具体结果和限制见 [controller-validation.json](../h1-mission-pc/evidence/controller-validation.json)。本轮未操作实体手柄进行实测。

小地图收起键额外覆盖右摇杆上推、回差、持续持有、反向、键盘 Tab 同时持有，以及完整 SDL → 原生事件 240 → 实际小地图折叠／展开像素路径，见 [战斗与手柄修正](combat-targeting.md)。

WASD/J/K 默认方案另有 Windows 32/64 位一级新角色实测、旧键位迁移、自定义绑定保护及手柄/触屏回归，见 [验证记录](keyboard-controls-verification.json)。
