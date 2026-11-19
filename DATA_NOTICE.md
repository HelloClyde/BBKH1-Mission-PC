# 来源、资源与许可范围

本仓库仅先行保存为私有开发仓库。建立私有仓库不等于取得原游戏及素材的开源或公开再分发授权。

| 内容 | 来源与权利说明 |
| --- | --- |
| `h1-mission-pc/native/app/`、`native/platform/`、`legacy/src/`、原创工具与测试 | 本移植项目编写的平台兼容、翻译和验证代码，MIT 范围见 LICENSE |
| `h1-sdl-runtime/` | 本项目编写的 SDL2 平台层及原创示例，MIT 范围见 LICENSE |
| `native/game/`、`native/runtime/`、`native/compat/`、`tools/recovery-overrides/`、`legacy/generated/` | 由本地 H1《使命》程序恢复的 C、初始化数据常量，以及旧版机械翻译代码；不声明为独立原创游戏源码，不套用 MIT |
| `assets/mission/` 的 PNG、WAV、原图片编码备份、脚本、地图、记录、字库及默认配置 | 按用户指令从本地原游戏资源解包，收录于当前私有仓库，供后续素材编辑与高清化；原权利方所有，不适用 MIT，公开再分发授权尚未明确 |
| 原版 BDA、独立可执行镜像、完整固件与 NAND | 未在仓库收录；游戏资源整包 DataLib 也不重复提交，由已收录素材重建 |
| `docs/screenshots/` | 本项目实际运行采集；画面内的原游戏美术和文字权利仍归原权利方，不属于平台源码的 MIT 许可 |
| SDL2 | SDL 团队维护；zlib 许可正文见 `third_party/licenses/SDL2-LICENSE.txt` |
| H1 SDK 文档 | 研究参考，不链接 SDK，不复制整个 SDK 工作区，不将其许可套用于原游戏 |

没有将原 BDA、完整固件、NAND、工具链、原应用程序转储或个人存档提交到 Git。已按用户要求收录解包后的游戏素材和运行字库；这不改变其来源和权利归属。旧版 `legacy/generated/mission.bin` 从原 BDA 提取，被 Git 排除。默认原生后端不使用它；所需初始数据已作为原程序派生 C 常量保存，仍不适用 MIT。

已验证的本地输入指纹：

- H1《使命》BDA：SHA-256 `7729907a10511caa54c3e286dde91b9d3f18940c6f51034d1088350261aed8c4`，入口 `0x83C00020`，负载 496,500 字节。
- V1.41 `Y100knl.bin`（仅字体提取）：SHA-256 `5446a98e8498488ff5e61dbbb882542f558e125d175bfe3b98b2f19c119e16d9`。
- `LyxzConfigInf.txt` 原始配置：SHA-256 `70041fb8a69e90e026b9a4bd0d0be8cd2d18f727cdc43a5837fa8c86f3e20bf4`。

`prepare_assets.py` 从本地原始资源复制 DataLib 与原始配置，提取 H1 ASCII 和 16 像素中文字模。工具不从互联网下载或宣称授权这些资源。使用者应自行提供有权使用的输入；未明确的原资源许可不影响这里对代码来源的逐项记录。

资源往返校验：`DataLib.dat` SHA-256 为 `4e67278c6e5eed5e650e470e788d8bf0c7de9436f07815af2da7a35eefbc3de5`，`DataLibIndex.dat` 为 `7852c4199ea2b7a6d1990de540844ffda6a24d2930d6edf79c477146582a2f79`。素材未修改时，打包器已逐字节还原这两个文件。
