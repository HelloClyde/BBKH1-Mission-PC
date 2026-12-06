# Android 内置高清素材

beta.2 的 Android 基础 APK 只内置原版素材。beta.3 新增独立的 `H1-Mission-HD-Android-ARM64-debug.apk`，直接包含已经确认的完整 2K 运行资源，无需手工复制 Windows 数据：1,232 项高清纹理、105 套 RIFE 动画、V17B 地表、高清前景与头像、精修主菜单和原版文字的高清 UI。原始素材及可编辑母版继续保留在仓库，本次没有重新生成美术。

首次启动显示高清资源准备百分比。资源在应用目录解包后仍是压缩格式，游戏按需解码；beta.4 APK 为 1,106,133,543 字节（约 1.11 GB），它与可写运行数据合计约 2.21 GB，另需为系统安装预留空间。代码更新复用相同资源指纹，不重复准备整套数据。

同签名覆盖安装保留存档、游戏配置和[触控选项](android-touch.md)。旧版的出厂绘图分辨率会升级为 2560×1440、线性采样，出厂贴图缓存从 64 MiB 升至 256 MiB；用户自行修改的分辨率、缓存和其他选项保留。高清素材尺寸与绘图分辨率独立，低性能手机可降低绘图分辨率或地图视野。

## 构建与来源

在 **Actions → Upload checked installers to Release** 选择 `platforms=android`、`android_quality=2k`，填写绑定当前源码的已有 Release 草稿标签。发布入口默认选择高清；日常 `Platform builds` 使用小型原版数据进行代码回归，明确标为「使命（基础素材）」，不能当作高清成品分发。

高清构建复用当前发布中已验证的共享运行数据 ZIP，避免再次下载和展开全部 PNG 母版。beta.4 已同步新版 HUD、雪原城门及拾取按钮素材：

- 来源：`v0.1.0-beta.4/H1-Mission-HD-Windows-2K-v0.1.0-beta.4.zip`。
- ZIP SHA256：`19a50e7f1347588ca0509139015caa896cd56ea0a1b000f8300c3603d8eba55a`。
- 接受的 profile SHA256：`01d64666ac0769a8c30046718a9625db53415b18594da70150c187ea3e70df04`。

`prepare_android_hd.py` 校验 ZIP、内部资源与当前仓库 profile，只提取跨平台数据及默认配置，不包含 Windows 程序或 DLL。运行时没有 GitHub 凭据，也不联网下载资源。上述 ZIP 是当前构建流程固定的输入，清理旧发行附件时应保留；变更素材后需先生成并验证新共享包，再更新固定来源与摘要。也可以使用 `prepare_ci_data.py --quality 2k` 从仓库母版离线回包。beta.3 的历史来源及验收仍保留在 [beta.3 记录](releases/v0.1.0-beta.3.json)。

本地先准备完整数据目录，再按[平台构建说明](platform-builds.md)运行 Gradle，传入 `-PgameDataDirectory=/absolute/path/to/hd-data -PdataQuality=2k`。APK 校验工具以有边界的文件视图检查内部资源 ZIP，避免将约 1 GB 的包完整读进内存。

## 验收边界

CI 检查两个 64 位架构的本机库、16 KB 页对齐、完整高清资源数量和默认配置；Android 35 x86_64 模拟器已通过实际资源准备、触控设置及持久化、高清标题和角色界面、光明城地图绘制及虚拟摇杆移动。beta.4 APK 的全部数据、配置和身份清单与同版共享包逐项大小及 SHA256 相同；记录见 [发布验收文件](releases/v0.1.0-beta.4.json)。

![Android 实际高清标题画面](screenshots/android-hd-title.jpg)

APK 使用 CI 临时开发签名，最低 Android 8／API 26。不同 CI 构建的签名可能不同；若 Android 拒绝覆盖安装，需要先备份存档再卸载旧版，不能把应用内的配置迁移检查当作跨签名升级验证。模拟器验收不能代替 ARM64 手机的内存、帧率和握持体验测试；全部剧情和地图尚未逐项实玩。
