# 文档导航

返回[项目首页](../README.md)。各专题记录对应开发阶段；当前安装包与验证边界以发行说明为准。

## 下载与操作

- [Android 高清版与安装说明](android-hd.md) · [触控设置](android-touch.md)
- [macOS／Android 构建与数据目录](platform-builds.md)
- [手柄操作](controller.md) · [小地图](minimap.md) · [地图视野](map-view.md)
- [独立存档修改器](save-editor.md)
- [分辨率与素材配置](display.md) · [天气系统](weather.md)

## 开发与验证

- [Windows 源码构建](building.md)
- [源码模块与命名](source-layout.md) · [原生 C 后端](native-c.md)
- [60 FPS 绘制](rendering-60fps.md) · [内存优化](memory-optimization.md)
- [战斗目标选择](combat-targeting.md) · [Windows 卡死修复](windows-freeze-float-conversion.md)
- [八方向移动速度](movement-speed.md)
- [城门、性能与砖道](citygate-performance.md) · [UI 图集接缝](ui-atlas-seams.md)

Windows、Linux、Mac 与 Android 的检查范围及证据随对应版本记录。Android ARM64 真机帧率、完整剧情和全地图尚未逐项验收，无线联机未移植。

## 素材与高清流程

- [解包、编辑与回包工具](assets.md) · [成品资源压缩](runtime-compression.md)
- [2K 工作流](superres.md) · [全量素材补齐](asset-omission-completion.md)
- [V17B 邻接地图超分](map-neighbor-lora.md) · [完整地图对比](map-flux-all-comparison/index.html)
- [前景树木 Tile](tree-family.md) · [主菜单细节](menu-flux-tile.md)
- [角色插帧与视频抠图](actor-animation-runtime.md) · [视频 SeedVR](temporal-assets.md)
- [原图 SeedVR UI](seedvr-ui.md) · [传送书](book-ui.md) · [物品整理面板](hud-item-panel.md)
- [高清头像](hud-portraits.md) · [HD 标志与图标](branding-hd.md) · [原生数字](ui-digits.md)

## 发行记录

| 版本 | 内容 | 验收清单 |
| --- | --- | --- |
| [beta.3](release-v0.1.0-beta.3.md) | Android 内置 2K 与可选虚拟按键 | [JSON](releases/v0.1.0-beta.3.json) |
| [beta.2](release-v0.1.0-beta.2.md) | Windows 2K、Mac／Android 基础安装包，天气与内存优化 | [JSON](releases/v0.1.0-beta.2.json) |

资源来源与再分发边界见 [DATA_NOTICE](../DATA_NOTICE.md)，原创代码许可见 [LICENSE](../LICENSE)。
