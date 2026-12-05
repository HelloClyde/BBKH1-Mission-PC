# Windows 源码构建

本页保留 Windows x86 直接 C 后端的构建方法。macOS／Android 的 64 位构建、固定工具链与 CI 入口见[平台构建说明](platform-builds.md)。源码职责划分见[模块索引](source-layout.md)。

需要支持 `-m32` 的 MinGW GCC、CMake 3.21+、Ninja、Python 3.10+，以及 i686／32 位 SDL2 开发包；SDL2 已验证 2.32.10。将示例路径改为本机实际安装位置，不与 64 位 SDL 混用。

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

默认使用原版素材。高清资源的打包、profile 与压缩参数见[素材工具](assets.md)、[2K 工作流](superres.md)及[资源压缩](runtime-compression.md)；只想游玩时直接使用 [Release 成品](https://github.com/HelloClyde/BBKH1-Mission-PC/releases)。

恢复后的 C、初始化常量和解包素材已随源码保存，正常构建不需要原 BDA、固件、反编译工具或 H1 SDK。`h1-mission-pc/legacy/` 仅保留旧后端对照，默认不参与构建。实际游戏场景验收方式与已有证据见[原生 C 说明](native-c.md)，不要在个人存档目录中执行会创建角色或保存的验证脚本。

如需从另一份本地输入重新准备原始素材，可选运行：

```powershell
python h1-mission-pc/tools/prepare_assets.py --game-data "C:/path/to/LYXZ" `
  --font "C:/path/to/HZK_LIB.BIN" --kernel "C:/path/to/Y100knl.bin" --out local-data
```

此后可用 `build.py --data local-data`，也可按[素材工具说明](assets.md)导入与回包。固件仅用于这条可选提取流程，运行程序不加载固件。资源来源及许可边界见 [DATA_NOTICE](../DATA_NOTICE.md)。
