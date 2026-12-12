# 使命 HD

H1《使命》的原生 C / SDL2 移植，支持 Windows、macOS 和 Android。保留原版玩法与存档格式，加入高清素材、插帧动画、天气和现代输入方式。

![使命 HD 高清主菜单 · Windows 实际运行](docs/screenshots/title-hd.jpg)

## 下载

[beta.6 预发布版](https://github.com/HelloClyde/BBKH1-Mission-PC/releases/tag/v0.1.0-beta.6) · [更新说明与存档升级](docs/release-v0.1.0-beta.6.md)

| 平台 | 下载 | 安装 |
| --- | --- | --- |
| Windows 64 位 | [2K 完整包](https://github.com/HelloClyde/BBKH1-Mission-PC/releases/download/v0.1.0-beta.6/H1-Mission-HD-Windows-2K-v0.1.0-beta.6.zip) | 完整解压后运行「启动使命.cmd」 |
| macOS 11+ | [Apple Silicon](https://github.com/HelloClyde/BBKH1-Mission-PC/releases/download/v0.1.0-beta.6/H1-Mission-HD-macOS-arm64.zip) / [Intel](https://github.com/HelloClyde/BBKH1-Mission-PC/releases/download/v0.1.0-beta.6/H1-Mission-HD-macOS-x86_64.zip) | 解压后启动内置 2K 素材的应用 |
| Android 8+ | [高清 APK](https://github.com/HelloClyde/BBKH1-Mission-PC/releases/download/v0.1.0-beta.6/H1-Mission-HD-Android-ARM64-debug.apk) | ARM64 / x86_64，首次启动准备资源，安装后约占 2.2 GB |

**Android 从 beta.4 升级前请先备份存档。** 两版签名不同，无法直接覆盖安装。[存档位置与升级步骤](docs/release-v0.1.0-beta.6.md)

## 特性

- **高清画面**：2K 地图、角色、UI 与头像，原始素材和可编辑母版保留在仓库。
- **流畅动作**：105 套角色插帧动画、60 FPS 绘制目标，实际帧率取决于设备与场景。
- **地图探索**：小地图、100%～300% 可调视野，以及雨雪、风沙、热浪、火星、落叶和薄雾。
- **多种操作**：键鼠、外接手柄；Android 可选点击操作或虚拟摇杆＋按键，并调节大小与透明度。

## 实际画面

以下为 Android 高清版模拟器实测，点击图片查看原尺寸。

| 高清光明城与虚拟按键 | 触控设置 |
| --- | --- |
| [![Android 高清地图](docs/screenshots/android-hd-world.jpg)](docs/screenshots/android-hd-world.jpg) | [![Android 触控设置](docs/screenshots/android-touch-settings.png)](docs/screenshots/android-touch-settings.png) |

## 操作

| 操作 | 键鼠 | 手柄 |
| --- | --- | --- |
| 移动 | WASD／方向键，或点击地图 | 左摇杆／十字键 |
| 普通攻击／技能 | J／K | X／Y |
| 快捷生命／法力物品 | Q／E | LT／RT |
| 确认 | Enter | A |
| 返回／菜单 | Esc | B／Start |
| 收起小地图 | Tab，或点击顶部边框 | 右摇杆上推一次 |

游戏内选择「保存退出」，下次从「载入存档」继续。[完整手柄映射](docs/controller.md) · [Android 触控设置](docs/android-touch.md)

旧版未修改的默认键位会自动更新；自定义绑定保留。若自定义绑定占用 WASD，仍用方向键移动。菜单选择使用方向键。

另有[独立存档修改器](docs/save-editor.md)，支持一键 99 级、修改金币、基础属性和背包物品，覆盖保存时自动备份原档。

## 开发与文档

[Windows 构建](docs/building.md) · [macOS / Android 构建](docs/platform-builds.md) · [源码结构](docs/source-layout.md) · [素材解包与回包](docs/assets.md) · [全部文档](docs/README.md)

运行使用本机 C 与 SDL2；原版素材、高清母版及回包工具随仓库保存。高清生成与性能验证的详细记录见文档导航。

## 许可与感谢

原创平台代码、工具和文档适用 [LICENSE](LICENSE) 中限定的 MIT 范围。原游戏派生代码、美术、音频及字库的来源与授权边界见 [DATA_NOTICE](DATA_NOTICE.md)。

感谢《使命》原游戏团队、步步高 H1 软件团队、SDL 项目及提供测试反馈的玩家。
