# 使命 HD v0.1.0-beta.5.1：Mac 内置高清修正版

修正 beta.4 的 Mac 应用只内置基础素材、需要手动导入高清数据的问题。本版专门更新 macOS；Windows 与 Android 继续使用 [beta.4](https://github.com/HelloClyde/BBKH1-Mission-PC/releases/tag/v0.1.0-beta.4)。

- Apple Silicon 下载 `H1-Mission-HD-macOS-arm64.zip`，Intel 下载 `H1-Mission-HD-macOS-x86_64.zip`。解压后直接启动 `.app`，包含 1,232 项高清纹理、105 套 RIFE 动画和同版地图／HUD，无需另下 Windows 数据。
- 默认 2560×1440 画布、256 MiB CPU 贴图缓存。旧出厂画布、采样和缓存按项升级；已有自定义画布、窗口尺寸、视野和天气保留。升级前备份 `mission-pc.ini.before-hd`。
- 存档继续使用 `~/Library/Application Support/BBKH1/Mission/data/`；完整资源留在只读 `.app` 内，不复制一整份到存档目录。
- 发布入口默认选择高清，基础素材构建只用于日常代码检查，并采用不同的文件名。

高清数据固定复用 beta.4 的已验证压缩资源，本轮没有重新生成图片。发布流程检查实际 Cocoa 窗口中的高清标题、新建角色、地图、保存／重启读档和设置，另外检查旧出厂配置升级、自定义配置及存档保留；最终结果、文件大小、SHA256 和截图随 Release 的验收附件提供。

macOS 11 起，应用使用临时签名、未公证。本版仍为预发布，CI 的游戏流程检查不代表全部剧情或所有 Mac 的性能验收。

高清自动输入按实际处理节奏重放，避免较慢 Intel 云端绘制把按下和松开挤到同一批事件。此选项仅用于命令行自动验收，不改变正常键鼠／手柄输入。

[该标签的发布检查](https://github.com/HelloClyde/BBKH1-Mission-PC/actions/runs/47663874950) 已通过 Linux 和两种 Mac 架构的检查。两份 `.app` 中的数据、默认配置及身份清单共 1,383 项与已验证高清共享包逐项一致；版本、架构、图标、CRC 和 SHA256 均已回读核对。[最终发布验收](releases/v0.1.0-beta.5.1.json)。

![Apple Silicon Mac 的实际 2K 游戏画布（CI）](screenshots/macos-hd-world.png)
