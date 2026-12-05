# 使命 HD 标志与应用图标

2026-12-05 按用户要求，在主菜单原有「使命」标志旁增加 HD，并为应用加入同风格的图标。新增字样和图标由内置 `image_gen` 生成，完整提示、原始输出和参考图保存在 [`assets/branding/mission-hd/`](../assets/branding/mission-hd/generation.json)。没有调用 CLI 或额外图片 API。

主菜单使用已验收的 FLUX 局部细节背景，只在 2560×1440 图像的右上标志区域合成透明 HD 字样。插入位置为 (2320, 325)，尺寸 220×79；实际变化范围为 [2324, 325, 2540, 404]，范围外像素与原图完全一致。原始标题、英文副标题及背景均保留。接受的资源 1 指向 `assets/mission-hd-scene/title-hd-20261205/main-menu.png`；更新前的完整 profile 和母版保留。

![Windows 2K 主菜单实测](screenshots/title-hd.jpg)

Windows 程序嵌入七档 ICO 图像，资源组 ID 为 101，同时提供 SDL 大小窗口图标。构建使用二进制 RES 转 COFF，避免空格路径经过资源预处理器时失败。macOS bundle 接入 ICNS；Android 接入五档密度的常规图标和自适应图标。窗口标题为 `H1 Mission HD`，macOS／Android 显示名为「使命 HD」，包标识保持原值。

重建导出物时，在仓库目录运行：

```powershell
python h1-mission-pc/tools/rebuild_branding.py --menu-source assets/mission-hd-scene/title-flux-regions-20261201/82038dac6e4e2720f0cfdbd094142de7623936172f728c8562752ce727f4c9e5.png --out build/branding-export
```

脚本读取保存的生成素材，以预乘透明度缩放并导出平台图标及菜单，不重新调用模型。普通构建直接使用已保存的图标。主菜单仍使用 UI 无损压缩，原透明度逐字节保持。

本轮验证：

- Windows x86、x64 构建通过；两种 PE 的图标组、七个尺寸及每个 PNG 载荷与 ICO 原稿逐字节一致。
- 真实 Windows 2K 主菜单前后各运行 6 秒，均正常退出；截图变化恰好限于新增 HD 的范围。窗口大小图标与标题检查通过，原生 H1IP 解码与母版像素完全一致。
- Android 就绪检查 7 项通过；五档 PNG 尺寸、自适应 XML、macOS plist／ICNS 做了离线检查。未在本轮构建或运行 macOS／Android 成品。
- 本地安装只替换 EXE 和资源 1 的纹理，用户配置和存档校验一致。备份在安装目录 `.update-backups/branding-hd-20261205/`。

验收索引：[`branding-hd-20261205.json`](../h1-mission-pc/evidence/ui/branding-hd-20261205.json)。运行日志和完整截图保存在工作目录 `build/branding-hd-20261205/`。后续仅修改文档或复制截图时复用本轮验证，不重复启动测试。
