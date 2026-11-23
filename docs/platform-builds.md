# 平台构建

`Platform builds` 工作流对主干、平台适配分支和 PR 执行检查，也支持手动运行。编译使用固定 SDL 2.32.10；模型、ComfyUI 和 Windows 本地绝对路径不属于构建依赖。

## 当前范围

| 项目 | 构建范围 | 产物／限制 |
| --- | --- | --- |
| Windows x86 | 既有原生构建和本地回归 | 仍使用原游戏 32 位数据 ABI |
| Android ARMv7 | 完整原生 C 游戏、SDL Java 入口、原版资源准备 | 可侧载的开发 APK；只适用于支持 32 位 ARM 应用的设备 |
| macOS Apple Silicon／Intel | SDL 平台和便携 GBK 编码检查 | 当前不输出完整游戏 App，游戏 64 位数据 ABI 仍需移植 |
| 2K 资源 | 手动选择 `quality=2k`，从接受的 PNG 普通回包 | 独立 `H1-Mission-2K-runtime-data` artifact，包含高清纹理、连续地面和 RIFE 动作 |

原生核心 `h1-mission-pc/native/CMakeLists.txt` 强制要求 32 位编译器。恢复的数据中包含紧邻的四字节指针字段，玩法代码也在四字节整数中传递堆／栈地址。删除尺寸检查或仅替换 Windows API 不构成 macOS／Android ARM64 支持；需要先分离数据地址与宿主指针并验证原档、动作和战斗行为。macOS 的 SDL 检查通过也不能称为完整游戏已经通过。

## Android

工作流生成 `H1-Mission-Android-ARMv7-debug`。APK 包含原版游戏资源和必要字体，首次启动在应用自己的可写目录准备资源并显示等待文字，后续按构建版本复用。更新资源时保留 `mission-pc.ini`、`data/LyxzConfigInf.txt` 和玩家存档。当前使用开发签名，未接入正式发行密钥，不发布 Google Play。

SDL 支持触摸映射鼠标和现有手柄输入；手柄映射沿用 [现有说明](controller.md)。APK 构建与 lint、ELF ABI／资源完整性检查不等同于安卓真机或全流程试玩通过。

资源目录为应用外部私有目录的 `game/`，通常是 `/sdcard/Android/data/org.bbkh1.mission/files/game/`；外部私有目录不可用时使用应用内部目录。不申请全盘存储权限。运行时通过 `--data-root` 进入该目录，资源、配置和存档使用同一个根。

手动编译需要 JDK 17、Gradle 8.11.1、Android SDK 35、NDK 27.2.12479018、CMake 3.22.1，以及 SDL `release-2.32.10` 源码。先运行：

```sh
python -m pip install -r requirements-assets.txt
python h1-mission-pc/tools/prepare_ci_data.py --quality original --out build/ci-data-original
cd platforms/android
gradle :app:assembleDebug -PsdlSource=/absolute/path/to/SDL -PgameDataDirectory=/absolute/path/to/ci-data-original -PdataRevision=local-1
```

2K 动画单独就有数 GB，完整高清资源不塞入基础 APK。手动运行工作流生成独立资源 artifact 后，停止游戏，将其 `data/` 内容放入上述 `game/data/`，按需修改现有 `mission-pc.ini` 的实际绘图分辨率和缓存；不要覆盖玩家存档或用户配置。尚未对安卓设备的 2K 显存／内存占用做实测，基础 APK 默认使用原版资源。

## 依据

- [SDL2 Android 原生接入](https://wiki.libsdl.org/SDL2/README-android)
- [Android Gradle Plugin 8.9 的 Gradle／JDK 兼容表](https://developer.android.com/build/releases/agp-8-9-0-release-notes)
- [GitHub 托管 runner 的架构和标签](https://docs.github.com/en/actions/how-tos/write-workflows/choose-where-workflows-run/choose-the-runner-for-a-job)
