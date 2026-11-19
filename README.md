# BBKH1-Mission-PC

H1 V1.41《使命》的 MIPS32 → C11 静态翻译与 SDL2 PC 运行时。游戏逻辑编译为 Windows x64 原生代码，保留原地址、32 位寄存器和内存布局；运行时不解释 MIPS 指令，也不启动 H1 固件或模拟器。这不是原作者手写 C 工程或符号名的恢复。

当前为私有开发快照，尚未创建版本标签或 Release。仓库收录生成的 C、平台层、工具和必要验证摘要；原版 BDA、初始化镜像、游戏数据、字库、固件和个人存档由使用者在本地提供，不进入 Git。

## 快速开始

运行环境为 Windows x64。已有本地 PC 运行包时，在包目录双击 `启动使命.cmd`，或直接运行 `h1_mission.exe`。窗口以 480×272 的逻辑分辨率显示，可调整窗口大小。

- 方向键：菜单选择和角色移动。
- Enter：确认、推进剧情；Esc：返回或打开游戏菜单。
- 鼠标左键：按原触屏坐标点击。
- 字母键沿用 H1 键位，可在游戏的“控制设置”查看。
- 在游戏中选择“保存退出”；再启动选择“载入存档”。存档在 `data/lyxz*.lysav`，关闭窗口以最近一次游戏内保存为准。

目前没有线上安装包下载链接；请按下面命令从源码构建。依赖固定的本地原游戏版本及自己有权使用的资源，具体来源和指纹见 [DATA_NOTICE.md](DATA_NOTICE.md)。

### 开发者构建

推荐 MSYS2 UCRT64，进入其终端后安装 CMake、Ninja、GCC、Python 和 SDL2。已验证版本为 GCC 16.1.0、SDL 2.32.10；CMake 最低 3.21，SDL2 最低 2.0.18。工具必须在 PATH 中，也可用参数指定路径。

```sh
git clone https://github.com/HelloClyde/BBKH1-Mission-PC.git
cd BBKH1-Mission-PC

# 重建未跟踪的初始化镜像；同时可复现生成 C。
python h1-mission-pc/tools/translate.py "/path/to/使命.bda"

# data 是已有 PC 包中准备好的资源目录，不包含在仓库中。
python h1-mission-pc/tools/build.py --data "/path/to/H1-Mission-PC/data" --build build --cc gcc
cmake --build build --target h1_mission_graphics_probe
ctest --test-dir build -R '^mission_graphics_colors$' --output-on-failure

cd build
./h1_mission.exe
```

原始资源尚未准备时，可从本地 H1 安装文件提取字体：

```sh
python h1-mission-pc/tools/prepare_assets.py \
  --game-data "/path/to/LYXZ" \
  --font "/path/to/HZK_LIB.BIN" \
  --kernel "/path/to/Y100knl.bin" \
  --out local-data
```

再将构建命令的 `--data` 指向 `local-data`。固件只用于构建时提取字模。生产构建不需要 Ghidra 或 Capstone，Python 脚本仅依赖标准库。Windows 上可通过 `--cc`、`--cmake`、`--sdl2-dir`、`--build` 指定已安装的工具和输出目录。

## 截图

以下均为本项目 Windows 原生 C/SDL2 程序实际运行截图，使用游戏帧缓冲导出，非效果图、非 H1 真机截图。

![标题菜单](docs/screenshots/title.png)
![光明城与已修正的地名提示](docs/screenshots/city.png)
![角色创建](docs/screenshots/character.png)

## 依赖

| 项目 | 用途和版本 |
| --- | --- |
| Windows x64 | 已验证的成品运行环境 |
| SDL2 | 窗口、输入、计时、文件和音频；已验证 2.32.10，最低 2.0.18 |
| `h1-sdl-runtime/` | 本仓库内的 C 平台源码，随同当前提交固定 |
| C11 / CMake / Ninja | 编译工具；已验证 GCC 16.1.0，CMake 最低 3.21 |
| Python 3.10+ | 翻译、资源准备和打包；生产构建仅用标准库 |
| Unicorn | 可选的指令差分检查依赖，不是成品运行依赖 |
| H1 原游戏和字库资源 | 本地运行所需，指纹及未明确的资源许可见 DATA_NOTICE |

本项目是 PC/SDL 构建，不链接 H1 或 9588 BDA SDK，因此不添加 `sdk/` 子模块。接口研究参考 [H1 BDA SDK](https://github.com/MrDefinition1999/bbk-h1-bda-sdk) 的 `77da3fc964831e373ab98a46644f2766b6c867b1` 对照版本；该参考不是构建依赖。

## 源码结构和验证

`h1-mission-pc/generated/` 是静态生成 C；`src/` 实现内存、SDL 图形、多画布、原版 RLE 解码、字库、8 路 PCM 混音、事件及文件服务；`tools/` 提供翻译、资源准备和验证入口。`h1-sdl-runtime/` 提供基础 SDL2 静态库。

已在 Windows 原生窗口及 WASAPI 下验证标题、角色创建、开场剧情、光明城移动、保存退出及重启读档；指令翻译器有 4,544 组 Unicorn 对照结果。已修正截图透明度以及文字前景/背景色互换，地名提示和姓名字段有定向回归。详见 [验证记录](h1-mission-pc/evidence/verification.md)。

历史验证摘要中的可执行文件指纹对应本地验收候选；仓库整理后的干净检出构建另外记录于 [仓库构建验证](docs/repository-validation.md)。没有把本地编译称作 GitHub Actions 或 H1 真机验收。全部剧情、战斗、物品和地图未逐项验证，CC2500 联机未移植，Linux/macOS 未实际验收。

## 许可与感谢

自有平台实现和工具按 [LICENSE](LICENSE) 中限定的 MIT 范围提供；原程序派生的生成 C、游戏数据、美术、声音和字库不在这一许可范围。原资源的独立再分发授权尚未明确，具体缺项和保留的原权利说明见 [DATA_NOTICE.md](DATA_NOTICE.md)。

感谢《使命》原游戏及步步高 H1 软件团队、[SDL 项目](https://www.libsdl.org/)、H1 BDA SDK 的接口研究，以及使用者提供的本地程序、资源和显示问题反馈。本项目不将其他游戏或模拟器的作者署名、社群信息套用到这里。
