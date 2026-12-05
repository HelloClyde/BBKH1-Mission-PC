# BBKH1-Mission-PC

H1《使命》的原生 C / SDL2 PC 移植。**默认构建已改为直接调用 C 函数**：没有 MIPS 指令执行器、寄存器数组、PC 调度循环，也不加载 `mission.bin`。此前保留 CPU 状态的静态翻译版移到了 `h1-mission-pc/legacy/`，默认不编译。

Windows 原生 32 位构建仍保留，并新增 [macOS Apple Silicon／Intel 和 Android ARM64 的完整原生构建](docs/platform-builds.md)。64 位版在构建时将四字节游戏数据 ABI 转为有边界的内存地址，生成 C 再由目标平台编译器编译；运行时使用本机机器码与 SDL，不分发字节码或解释器，保持原存档布局。游戏及数学运行库源码按玩法、界面、资源和脚本等职责划分为 59 个模块，维护的函数均使用职责名称并添加注释；SDL 平台另有独立模块。模块索引见 [源码结构](docs/source-layout.md)，来源见 [原生 C 说明](docs/native-c.md)。仓库保持私有，成品下载以仓库的 Release 为准。

## 快速开始

Android 下载 [使命 HD v0.1.0-beta.3](https://github.com/HelloClyde/BBKH1-Mission-PC/releases/tag/v0.1.0-beta.3)：APK 直接内置完整 2K 素材与插帧动画，并提供可选虚拟摇杆和按键，无需手工复制资源。首次启动显示资源准备进度，详见 [Android 高清版](docs/android-hd.md)与 [本版说明](docs/release-v0.1.0-beta.3.md)。

Windows 与 Mac 下载 [v0.1.0-beta.2](https://github.com/HelloClyde/BBKH1-Mission-PC/releases/tag/v0.1.0-beta.2)：Windows 64 位 2K 完整包约 1.10 GB，另有 Apple Silicon／Intel Mac 基础安装包。Windows 完整包中的 `data/` 也供 Mac 启用 2K 使用，详见 [beta.2 说明](docs/release-v0.1.0-beta.2.md)与 [附件校验](docs/releases/v0.1.0-beta.2.json)。beta.2 的 Android APK 只含原版素材，高清试玩应选择 beta.3。

已有本地原生运行目录时，双击 `启动使命.cmd` 或运行 `h1_mission.exe`。默认实际画布为 1280×720，可在运行目录 `mission-pc.ini` 中分别配置窗口和绘图分辨率。游戏沿用原布局坐标，已支持独立尺寸的替换 PNG；配置方法见 [显示与高清素材](docs/display.md)。

“游戏设置 → 显示设置”新增[地图视野](docs/map-view.md)，默认 100%，最高 300%，每次调整 25%；扩大地图可见范围，HUD 和菜单保持原尺寸。支持鼠标、方向键和手柄，确认后保存并立即生效。

地图默认以 [60 FPS 目标独立绘制](docs/rendering-60fps.md)，使用 GPU 合成和移动插值；原版 30ms 逻辑速度保留。同一 2K 城门行走场景实测平均窗口提交约 60 FPS，复杂场景和首次加载仍可能停顿。

新增[地图天气](docs/weather.md)：城镇降雨、冰原飘雪、沙漠热浪与风沙、岩浆火星和飘灰、林间落叶、河网薄雾，按地图环境自动选择。HUD 与小地图保持清晰，天气类型和强度可在配置文件中调整。

主菜单与应用加入[使命 HD 标志](docs/branding-hd.md)，更换男女主角 [HUD 头像](docs/hud-portraits.md)。[2K 内存优化](docs/memory-optimization.md)在四组短测中减少约 256 MiB 驻留内存，保留素材分辨率与插帧数量。

Android beta.3 新增[触控设置](docs/android-touch.md)：可选择点击操作或虚拟摇杆＋按键，调整大小和透明度，重启保留。beta.2 不包含这项新设置。

已修复[角色朝向计算中的零值浮点转换死循环](docs/windows-freeze-float-conversion.md)，它曾导致 Windows 窗口无响应而音乐继续播放；新增转换回归检查已在 x86 和 x64 构建通过。

角色动作现已接入 [RIFE 4 倍插帧 → SAM 3.1 视频抠图与原生播放](docs/actor-animation-runtime.md)，覆盖 105 套角色的 721 个方向。接受的动作 PNG 与回包清单位于 `assets/mission-animations/`；少量坏相位使用最近的合格姿势，整段不可用时保留原关键帧。游戏运行和普通回包不需要模型或 ComfyUI。此前 [RIFE 初步试做](docs/animation-interpolation.md) 保留为对照记录。

视野控件已按[原菜单画风](docs/map-view-skin.md)替换为 GPT 生成的金色雕花、石纹底板和宋体字样，独立素材及提示词随源码保存。

最新修正了城门门洞的灰色抠图残留，并优化 2K 位图绘制；原游戏计时和绘制像素保持不变，详见[城门、性能与砖道对照](docs/citygate-performance.md)。地图地表当前使用 [LoRA V17B](docs/map-neighbor-lora.md)，后续全地图 FLUX 试验经对比已撤回。

右上角新增[小地图](docs/minimap.md)，显示整张地图、人物位置和朝向、当前视野框；面板和折叠按钮均无文字。按 Tab、右摇杆向上推一次或点击顶部边框折叠。覆盖 30 张原地图，底图使用原地图和原画，不改现有游戏贴图。

[战斗目标选择](docs/combat-targeting.md)已修正前格占位挡住活怪、鼠标可见精灵与选中区域不符、接近后朝向不对的问题；保留原版攻击距离、冷却、命中率和伤害。

- 方向键移动和选择，Enter 确认或推进剧情，Esc 返回或打开菜单。
- 鼠标左键沿用原触屏操作，字母键映射见游戏“控制设置”。
- 手柄：左摇杆/十字键移动，A 确认，B 返回，Start 菜单；支持热插拔，完整映射见 [手柄操作](docs/controller.md)。
- 游戏内选择“保存退出”；重启后选择“载入存档”。存档为 `data/lyxz*.lysav`。

GitHub Actions 的 `Platform builds` 提供 Mac `.app` ZIP、Android 开发签名 APK，以及可选的完整 2K 数据包，下载和 64 位构建方法见 [平台说明](docs/platform-builds.md)。下面是既有 Windows x86 构建方法，需要支持 `-m32` 的 MinGW GCC、CMake 3.21+、Ninja、Python 3.10+ 和 **i686/32 位 SDL2** 开发包；不要与 64 位 SDL 库混用。

```powershell
git clone https://github.com/HelloClyde/BBKH1-Mission-PC.git
cd BBKH1-Mission-PC
python -m pip install -r requirements-assets.txt
python h1-mission-pc/tools/build.py --assets assets/mission --build build `
  --cc "C:/path/to/gcc.exe" --cmake "C:/path/to/cmake.exe" `
  --ninja "C:/path/to/ninja.exe" --sdl2-dir "C:/path/to/SDL2/i686-w64-mingw32/lib/cmake/SDL2"
cmake --build build --target h1_mission_graphics_probe h1_native_arithmetic h1_native_formatting h1_mission_resolution_probe h1_sdl_probe
ctest --test-dir build --output-on-failure
cd build
./h1_mission.exe
```

恢复后的 C、初始化常量和解包素材均已随源码保存，正常构建无需 BDA、固件、Ghidra、Capstone、Unicorn 或 SDK。`assets/mission/` 包含 1,233 张 PNG、266 个 WAV、脚本、地图、其他记录、字库和默认配置。构建脚本会自动重新打包 DataLib；可离线打开 `assets/mission/catalog.html` 浏览图片。编辑、回包和高清母版流程见 [素材工具说明](docs/assets.md)。仓库保留完整素材母版，成品提供 [无损及压缩选项](docs/runtime-compression.md)，安装后仍保持压缩、按需解码。当前 beta.2 的 2K 完整包下载 1,100,984,360 字节、安装 1,107,440,462 字节；V17B 地表与后续精修增加了体积，本版超过此前 1 GB 目标。全部分辨率和动画帧保留，UI 与透明通道无损。

界面数字 0～9 已改为 [原生 C 矢量绘制](docs/ui-digits.md)，保留白／金两套样式，按配置分辨率生成并缓存，不再使用 AI 数字贴图。

当前 [2K 完整素材配置](docs/asset-omission-completion.md) 已接入 1,232 项纹理，覆盖原 1,233 张图像中的全部资源，17 号数字由原生 C 绘制。本轮用真实 SeedVR 补齐 913 项遗漏或原重采样素材，保留此前已确认的 319 项；包括完整敌人动画、阴影、技能、物品和其他界面素材。退出菜单沿用原雕花和文字的 SeedVR 超分。后续 [地表与界面精修](docs/surface-ui-detail.md) 统一处理城镇地表的 450 张去重帧及 21 张原重采样 UI，并为动态文字加入按画布分辨率绘制的 C 字体。可编辑母版保存在 `assets/mission-hd-scene/`；排序下标导致人物和建筑消失的问题也已修复。后续 [连续地表修正](docs/terrain-surfaces.md) 按真实地图世界坐标融合相邻草地和细缝，并加入记录过的 SeedVR 草地亮度细节；四项 2K Windows 场景已验收，其他地图尚未逐一实玩。 用户随后指出的 HUD 与面板走样，已由 [17 张原图 SeedVR UI](docs/seedvr-ui.md) 替换旧 FLUX 母版，并保留准确字体。

“物品整理”HUD11 随后按[原字与原铭牌](docs/hud-item-panel.md)恢复，完整原图直接 SeedVR，不再重贴粗体字或改亮底板；其余 16 张 HUD／面板保持。

当前全部 30 张地图的地面采用[真实邻接上下文 → Qwen LoRA V17B → 提取中心与去键色边缘修复](docs/map-neighbor-lora.md)，覆盖 2,020 张独立图块，逻辑尺寸与锚点保持原样。默认回包使用显式地面图集选择器；已完成 30 张图集原生解码和六组 Windows SDL 2K 场景检查，部分材质／明暗接缝仍可能存在。完整地图可用[三版对比页](docs/map-flux-all-comparison/index.html)查看；[全量 FLUX 试验](docs/map-flux-all.md)母版保留作对比，用户更满意 V17B，游戏已恢复为 V17B。此前 [SeedVR 世界地面](docs/world-ground.md)保留为历史母版。

主菜单背景沿用用户确认的 [FLUX Tile 局部精修](docs/menu-flux-tile.md)，增加左侧藤蔓、骑士与远处城堡细节；标题和按钮保留原像素。

[选中按钮接缝修复](docs/ui-atlas-seams.md)限制源区域采样，并修正四张按钮图集的分隔线晕边和声音开关底色；保留现有原字和按钮布局。

树木与木本素材现按 [FLUX.2 Klein Tile、BiRefNet 与 Color Match 流程](docs/tree-family.md)补齐 32 项，覆盖阔叶、花树、秋叶、雪树、枯枝和棕榈，原先认可的 1007、1036 保留。同一素材的所有地图实例共用替换结果；其他新 RGB 超分任务默认 SeedVR。原地图绘制及离线变体的检查范围见说明。

ComfyUI 超分、逐格精修及 2560×1440 运行配置见 [2K 素材工作流](docs/superres.md)。[视频 SeedVR 与 BiRefNet 新遮罩流程](docs/temporal-assets.md) 已完成 31 套身体图集的 129 张朝向动作表、1,419 个原始姿势槽并接入游戏；NPC 完整性检查覆盖全部 28 套，男主八方向走路已在 Windows 中实际验证。后续 [遗漏素材补齐](docs/asset-omission-completion.md) 又完成 75 组动画资源的 4,811 个姿势，其中包括 74 组敌人和一组无独立原描述符的三姿势备用图；94 个实际 SDL 显示用例覆盖 74 组，备用图只做离线检查。当前打包使用完整 profile 和可编辑 PNG，无需 ComfyUI 或模型；全剧情和战斗仍未逐一验收。此前 [SeedVR → Qwen 静帧试验](docs/hybrid-assets.md) 保留作对照，不能当作动画一致性通过。

如需从另一份本地原始输入重新准备资源，可选执行：

```powershell
python h1-mission-pc/tools/prepare_assets.py --game-data "C:/path/to/LYXZ" `
  --font "C:/path/to/HZK_LIB.BIN" --kernel "C:/path/to/Y100knl.bin" --out local-data
```

此时可将构建命令改为 `--data local-data`，或用 `asset_tool.py unpack` 导入新的素材目录。固件仅用于这条可选路径提取字模，运行程序不加载固件。资源来源和指纹见 [DATA_NOTICE.md](DATA_NOTICE.md)。

## 截图

以下为 Windows/SDL2 实际运行截图；标题为本次 2K 版本，其余为既有原生构建截图。

![使命 HD 标题菜单](docs/screenshots/title-hd.jpg)
![光明城与地名提示](docs/screenshots/city.png)
![角色创建](docs/screenshots/character.png)

## 依赖

| 项目 | 用途 |
| --- | --- |
| Windows x64 | 已验证的系统；运行的是原生 x86 程序 |
| SDL2 32 位 | 窗口、输入、计时、声音；已验证 2.32.10，最低 2.0.18 |
| MinGW GCC / CMake / Ninja | C11 构建，需支持 32 位指针和大地址模式 |
| Python 3.10+ / Pillow 12.3.0 | 构建与素材解包/打包；Pillow 仅用于 PNG 工具，运行游戏不需要 |
| `assets/mission/` | 随私有仓库保存的解包素材和字库；构建时生成运行资源包 |
| `h1-sdl-runtime/` | 本仓库内固定的平台源码 |
| stb_truetype 1.26 / Noto Sans CJK SC 2.004 | 随仓库固定的 C 字体光栅化和高清中文字形；字库按 OFL-1.1 提供，版本与 SHA 见 `assets/fonts/source-identity.json` |

本项目不链接 H1 或 9588 BDA SDK。接口研究参考 [H1 BDA SDK](https://github.com/MrDefinition1999/bbk-h1-bda-sdk) 的 `77da3fc964831e373ab98a46644f2766b6c867b1`，不是构建依赖。

## 代码与验证

`h1-mission-pc/native/` 是默认后端：`app/main.c` 直接进入 `game_entry()`；`game/` 按业务模块提供带注释的 C 函数，`runtime/` 提供数学与文本算法，`platform/` 负责 SDL，`compat/` 保留原数据布局。模块头文件声明跨模块接口，私有函数使用 `static`。`tools/` 是构建和离线恢复工具，`legacy/` 保存旧版作为行为对照。

默认后端验证包含标题、角色创建、开场、光明城移动、保存退出、重启读档、游戏设置、地名与姓名颜色、SDL 平台、双参数文本格式化以及 612 组单/双精度算术。具体候选指纹和结果见 [原生 C 验证记录](docs/native-c.md)。素材工具另有 16 项测试、整包逐字节还原和 PNG 替换后的实际游戏验证，见 [素材工具说明](docs/assets.md)；ComfyUI 预处理和 SeedVR2 配置另有 3 项离线测试及真实模型作业记录。全部剧情、战斗、物品和地图尚未逐项验收；CC2500 联机未移植，Linux/macOS 未验收。旧版的指令差分结果仅属于 `legacy/`。

## 许可与感谢

原创平台代码、工具和文档适用 [LICENSE](LICENSE) 中限定的 MIT 范围。原程序派生的恢复 C、初始化常量、游戏数据、美术、声音和字库不在 MIT 范围；原资源及派生程序的公开再分发许可尚未明确，详见 [DATA_NOTICE.md](DATA_NOTICE.md)。

感谢《使命》原游戏及步步高 H1 软件团队、[SDL 项目](https://www.libsdl.org/)、H1 BDA SDK 的接口研究，以及提供本地程序、资源和问题反馈的使用者。
