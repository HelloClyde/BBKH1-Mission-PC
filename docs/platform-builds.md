# macOS 与 Android 原生构建

`Platform builds` 在主干、平台适配分支和 PR 上编译完整游戏，手动运行也可生成独立 2K 数据。Mac 与 Android 使用固定 SDL 2.32.10；普通构建不需要模型、ComfyUI 或原始固件。

## 产物

| 下载项 | 内容 | 保存位置 |
| --- | --- | --- |
| `H1-Mission-macOS-arm64` | Apple Silicon 原生 `.app` ZIP，最低 macOS 11 | 手动勾选 `upload_installers` 后的 Actions Artifact，保留 1 天 |
| `H1-Mission-macOS-x86_64` | Intel 原生 `.app` ZIP，最低 macOS 11 | 同上 |
| `H1-Mission-Android-Original-debug` | 内置原版素材的 ARM64／x86_64 通用 APK，Android 8／API 26 起 | 同上，仅日常代码回归 |
| `H1-Mission-HD-Android-ARM64-debug.apk` | 直接内置完整 2K 素材与 RIFE 动画的 ARM64／x86_64 通用 APK | 指定 Release 的高清发布流程 |
| 完整 2K 运行数据 | 高清纹理、连续地表和全部 RIFE 动作；`quality=2k` 无损，`2k-compact` 压缩 RGB | 手动任务生成的 Release 草稿 |

普通 push、PR 和默认手动运行只编译验证，不保存安装包；成功运行的结果保留在 job 日志中。需要安装包时，在 **Actions → Platform builds → Run workflow** 勾选 `upload_installers`，随后从该运行的 **Artifacts** 下载。失败诊断只在失败时上传，保留 1 天，诊断上传失败不会掩盖原来的构建／测试结果。

完整 2K 数据在手动选择 `quality=2k` 或 `2k-compact` 时构建，写入 **Releases → `runtime-data-运行编号` 草稿**，不再重复占用 Actions Artifact 空间。超过单附件限制的 ZIP 自动分成每片最多 1.9 GB 的 `.zip.001` 等文件；下载全部分片、`download-manifest.json` 和 `join_release_archive.py` 后运行：

```sh
python join_release_archive.py download-manifest.json --out H1-Mission-2K-runtime-data.zip
```

合并时逐片及整体核对 SHA256，已有文件和损坏下载都不会被覆盖。脚本只创建或继续当前运行的草稿，拒绝修改已经发布的 Release。生成 C 核心仍通过独立构建缓存传给 Mac／Android；该缓存不与 Artifact 共用额度。

Mac 应用是临时签名，尚无 Apple Developer ID 公证；APK 使用开发签名，未发布商店。Mac 与日常 Android 检查内置原版资源和字体。Android 高清发布包直接内置 2K 资源，普通代码检查继续使用小型原版数据，详见 [Android 高清打包](android-hd.md)。

正式提供下载时先建立指定源码提交的 Release 草稿，再手动运行 `Upload checked installers to Release` 并填写版本标签。`android_quality` 默认 `2k`；可选 `original` 只生成明确命名的基础包。该流程复用普通 CI 的完整 Linux、Mac 和 Android 检查，也可只构建受影响的平台；安装包通过后才直接附加到该草稿，不经过 Actions Artifact。普通检查只拿只读 token；只有手动发布入口授予写权限。脚本核对草稿绑定的源码提交，拒绝修改已发布版本。维护者收齐并检查附件后发布草稿。

## 64 位数据 ABI

维护的游戏代码使用四字节数据地址，并在紧密排列的原记录和存档中保存这些值。直接把宿主指针改成八字节会破坏布局。本次将数据地址与 SDL 宿主指针分离：

1. 构建时，固定 WASI SDK 34 将命名、分模块的游戏 C 按四字节 ABI 编译。
2. 固定 WABT 1.0.42 将中间表示转换为 C；仅将原常量区的地址访问映射到明确的 backing 区，所有访问保持边界检查。没有扫描并猜测哪些整数是指针。
3. Clang／NDK 将生成的 C 编译为本机 ARM64／x86_64 机器码，与原生 SDL 平台模块链接。36 个类型明确的服务适配器传递数据地址和数值，宿主窗口、文件、画布、音频句柄留在 64 位平台中。

运行时不包含 `.wasm` 文件、JIT、字节码解释器或 MIPS 执行器。WABT 的小型 C 支持库仅提供内存、函数表和边界异常辅助。地址空间初始提交 32 MiB、上限 1 GiB，采用不搬动的映射；原始常量和 VERSION-2.0 存档格式保持兼容。原 Windows x86 的直接 C 后端继续保留。

生成器：`h1-mission-pc/tools/build_portable_core.py`。CI 的 Linux 任务生成共享 C 产物，Mac 与 Android 只使用本平台编译器编译它；可查看 `core-build.json` 的源码指纹、工具构建日志和检查证据。中间 C 文件通过本次运行与提交专属的 Actions cache 传递，不依赖下载产物存储额度，也不使用其他提交的备用缓存。诊断截图上传失败不会阻断下游构建；正式安装包上传失败仍会令对应任务失败。构建工具的下载校验值固定在工作流中，许可证随产物保存。

```sh
python h1-mission-pc/tools/build_portable_core.py \
  --wasi-sdk /absolute/path/to/wasi-sdk-34 \
  --wabt /absolute/path/to/wabt-1.0.42 --out build/portable-core
python -m pip install -r requirements-assets.txt
python h1-mission-pc/tools/prepare_ci_data.py --quality original --out build/ci-data-original
```

## macOS

Mac ZIP 解压后包含完整 `.app`，SDL 静态链接，不依赖本地 Homebrew。应用内的资源保持只读，首次启动将默认设置复制到：

`~/Library/Application Support/BBKH1/Mission/`

其中 `mission-pc.ini` 是显示配置，`data/` 中保存 `LyxzConfigInf.txt` 和 `lyxz*.lysav`。再次启动保留这些文件。终端的 `--data-root /absolute/path/to/runtime` 则使用指定的完整资源、配置和存档目录，便于加载原有 2K 运行目录。

源码编译需先安装本机架构 SDL 2.32.10，并完成上述 C 核心生成：

```sh
cmake -S h1-mission-pc -B build/macos -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_DEPLOYMENT_TARGET=11.0 -DCMAKE_PREFIX_PATH=/path/to/SDL-prefix \
  -DH1_PORTABLE_CORE_DIR="$PWD/build/portable-core" -DH1_WABT_ROOT=/path/to/wabt-1.0.42 \
  -DH1_TEST_DATA_DIR="$PWD/build/ci-data-original"
cmake --build build/macos --parallel 3
ctest --test-dir build/macos --output-on-failure
```

将准备的资源目录内容放入 `build/macos/native/h1_mission.app/Contents/Resources/`。完整打包、签名、只读资源测试步骤见工作流。

## Android

需要 JDK 17、Gradle 8.11.1、SDK 35、NDK 27.2.12479018、CMake 3.22.1 和 SDL `release-2.32.10` 源码。完成 C 核心和原版数据生成后：

```sh
cd platforms/android
gradle :app:assembleDebug :app:lintDebug \
  -PsdlSource=/absolute/path/to/SDL \
  -PportableCore=/absolute/path/to/portable-core \
  -PwabtRoot=/absolute/path/to/wabt-1.0.42 \
  -PgameDataDirectory=/absolute/path/to/ci-data-original -PdataRevision=local-1
```

以上命令准备的是原版素材测试包。内置高清版本使用完整高清数据目录，并添加 `-PdataQuality=2k`，来源与校验见 [Android 高清打包](android-hd.md)。首次启动在应用自己的目录异步解压并显示准备百分比；高清数据按资源内容指纹复用，代码更新不重复解包。升级保留配置和存档，只将旧版出厂绘图设置迁移为高清默认值。不申请全盘存储权限。目录通常是 `/sdcard/Android/data/org.bbkh1.mission/files/game/`，外部私有目录不可用时退回内部目录。画面上方的 [触控设置](android-touch.md)可选择原点击操作或虚拟摇杆＋按键，并保存按键大小及透明显示强度；外接手柄沿用 [现有映射](controller.md)。

开启 NDK 的 16 KB 页支持，并检查 APK 内两个架构的 ELF 类型、加载段对齐、实际游戏与 SDL 库、必要资源和不含玩家存档。SDL 2.32.10 的旧 USB 广播注册在构建时补上 Android 13 及以上需要的 receiver flags；lint 仅对有上游权限检查的 SDL 蓝牙／音频类作范围明确的兼容处理，应用代码检查保持开启。

## 2K 数据

高清母版已在主干。手动运行工作流选择 `quality=2k`，沿用已确认的 SeedVR、树木 Tile 和 RIFE／视频抠图结果，不重新调用 AI 模型。成品默认使用 H1CZ v2 图像预测／无损 WebP／Zstd 分块压缩；同套 2K 数据的安装占用从约 37.7 GiB 降到 3.37 GiB，比第一版 5.6 GiB 再减少约 40%，解压 ZIP 后仍保持压缩，游戏按需解码。CI 按图集压缩后逐项写入 ZIP，避免同时保留全部未压缩图集，旁边的 JSON 记录纹理、动画数量和包大小。普通目录回包也默认压缩；工具参数及兼容边界见 [运行资源压缩](runtime-compression.md)。

Mac 从 beta.5.1 起直接安装 `H1-Mission-HD-macOS-arm64.zip`（Apple Silicon）或 `H1-Mission-HD-macOS-x86_64.zip`（Intel），解压后启动 `.app`，已经内置完整 2K 纹理和 105 套 RIFE 动画，无需 Windows 数据包。旧版出厂画布和缓存会迁移到高清默认值，保留窗口尺寸、地图视野、天气及自定义画布设置；迁移前配置备份为 `mission-pc.ini.before-hd`，存档仍在 `~/Library/Application Support/BBKH1/Mission/data/`。

Mac beta.4 及更早的基础 `.app` 仍可用 `h1_mission.app/Contents/MacOS/h1_mission --data-root /path/to/2k-runtime` 导入数据。发布工作流的 `macos_quality` 默认是 `2k`，日常代码 CI 继续使用基础数据以减少下载；两类产物按文件名区分。Android 推荐安装 beta.3 起的内置高清 APK，不再需要手工合并数据。Android 会同时保留安装包与解出的压缩运行数据，所需空间高于 Windows 便携目录；2K 内存占用和设备帧率仍需真机试玩。

## 验证边界

工作流包含 64 位数据区／堆增长／边界拒绝、612 项浮点算术、GBK 中文、SDL 输入与手柄、同进程两次完整启动，以及真实标题、创建角色、保存退出、重启读档、设置菜单和非静音 PCM 检查。Mac 分别在 Intel 与 Apple Silicon runner 上运行，并额外测试只读 App 资源与用户目录存档。Android 构建两个真实 64 位 ELF，运行 lint，再在 x86_64 Android 35 模拟器上安装、准备资源、截图、输入确认键和切回应用。

这些自动检查不等同于 ARM64 安卓真机、完整剧情、全部战斗或全地图验收。Windows 64 位已额外验证既有存档、2560×1440 地图、175% 视野和实际 RIFE 资源加载，压缩版同场景也已运行；Windows 32 位 24 项、64 位 7 项回归通过。平台运行的截图、日志和 JSON 随对应 evidence artifact 保存。

参考：[SDL2 App 资源路径](https://wiki.libsdl.org/SDL2/SDL_GetBasePath)、[Wasm2C 原生编译说明](https://github.com/WebAssembly/wabt/blob/1.0.42/wasm2c/README.md)、[SDL Android 接入](https://wiki.libsdl.org/SDL2/README-android)。
