# 使命 HD v0.1.0-beta.3：Android 高清版

修正此前 Android APK 只包含原版素材的问题。本版只发布 Android；Windows 与 Mac 继续使用 [beta.2](https://github.com/HelloClyde/BBKH1-Mission-PC/releases/tag/v0.1.0-beta.2)。

- `H1-Mission-HD-Android-ARM64-debug.apk` 直接包含完整 2K 压缩资源：1,232 项高清纹理、105 套 RIFE 插帧动画、V17B 地表、高清前景／头像及精修主菜单。无需手工导入数据，本次没有重新生成美术。
- 提供[触控设置](android-touch.md)，可选择点击操作或虚拟摇杆＋按键，调节大小和透明度，重启保留。
- 首次启动显示高清资源准备百分比。资源内容未变的代码更新复用既有数据；同签名覆盖安装保留存档、配置和触控选项，将旧出厂绘图设置升级到 2560×1440，并保留自定义设置。
- 普通代码检查继续使用明确标名的基础素材包，发布工作流默认生成内置高清 APK，防止两类安装包混淆。

Android 会同时保留 APK 与解出的压缩运行数据，安装空间约为下载体积的两倍。构建来源、数据摘要及离线回包方法见 [Android 高清打包](android-hd.md)；最终文件大小和 SHA256 见 [本版验收记录](releases/v0.1.0-beta.3.json)。

已在 Android 35 x86_64 模拟器中实测高清标题、创建角色、光明城地图及虚拟摇杆移动，并验证触控设置、多指输入、重启持久化和高清出厂配置；APK 同时包含 ARM64 与 x86_64 的本机库。Linux 核心回归通过，Windows／Mac 未变的运行时代码复用此前验证。

![Android 高清光明城与虚拟按键](screenshots/android-hd-world.jpg)

最低 Android 8／API 26，使用 CI 临时开发签名；不同构建签名可能不同，系统若拒绝覆盖安装，需先备份存档再卸载旧版。尚未进行 ARM64 手机的内存／帧率或完整剧情验收，本版保持预发布。
