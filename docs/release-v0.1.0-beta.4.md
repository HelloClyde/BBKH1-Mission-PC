# 使命 HD v0.1.0-beta.4

本版集中改善大量怪物时的卡顿，并收录 beta.3 之后的战斗、剧情、地图和界面修复。Windows 提供完整 2K 压缩包；Android APK 内置同版高清素材；macOS 提供 Intel／Apple Silicon 原生应用，使用 Windows ZIP 中共享的 `data/` 启用高清画面。

- **密集怪物性能**：GPU 缓存命中后跳过 CPU 解码，复用纹理分配，无损压缩 CPU 缓存中的透明外围；Windows 优先 Direct3D 11。本机 2K、175% 视野、1 GiB GPU 缓存的 30 怪压力测试约从 9.5 提升到 58 FPS，50 怪极限压力约从 3.2 提升到 48 FPS，未声称锁定 60 FPS。[测试条件与限制](lava-performance.md)。
- **战斗与移动**：统一八方向地面移动速度，修复过高属性导致零伤害；独立存档修改器支持 99 级并提供战斗数值修复。
- **剧情与传送**：缺少剧情物品时跳过无效背包索引，避免与大法师对话退出；修复域外雪原传送阵返回入口、未打开目的地列表的问题。
- **地图与界面**：小地图标记传送阵和 Boss 活动范围，修正地点提示框尺寸、拾取／丢弃／返回按钮对齐，补充拾取列表手柄操作。
- **透明素材**：雪原小镇城门、男女主角 HUD 从原版 RGBA 使用 LoRA V17B 重新处理，保留已确认头像。其余高清素材和全部 105 套 RIFE 动画沿用已验证成品。

## 安装与升级

Windows 解压后运行「启动使命.cmd」。升级保留原 `mission-pc.ini`、`data/` 下存档和 `LyxzConfigInf.txt`。桌面 GPU 缓存默认 512 MiB；显存充足且怪物很多时，可在 `[assets]` 增加 `gpu_cache_mb=1024`。本机的压力测试采用后者；Android 默认 256 MiB。

macOS 选择对应架构的 ZIP，基础 `.app` 自带原版资源；高清数据用法见 [平台说明](platform-builds.md#2k-数据)。Android 直接安装本版 `H1-Mission-HD-Android-ARM64-debug.apk`，首次启动显示资源准备进度；应用与展开后的压缩数据均占安装空间。同签名更新保留存档，若早期开发签名不同，请先导出存档再卸载旧版。

拾取列表：右摇杆向下推打开，方向键选择，A 拾取、X 丢弃、B 返回，LB／RB 翻页。小地图仍以 Tab 或右摇杆上推收起。

保持预发布：Mac 使用临时签名、未公证；Android 使用开发签名。具体平台构建、模拟器检查、包体积和 SHA256 以 Release 附件 `release-verification.json` 为准；模拟器结果不代替 ARM64 手机或完整剧情验收。

[该 tag 的发布工作流](https://github.com/HelloClyde/BBKH1-Mission-PC/actions/runs/47622019776) 全部通过，Windows／Mac／Android 附件已核对 SHA256、版本与架构，Android 高清数据与同版共享包逐项一致。[最终附件清单](releases/v0.1.0-beta.4.json)。
