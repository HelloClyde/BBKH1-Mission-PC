# 解包、编辑与打包素材

`assets/mission/` 已收录原游戏资源的可编辑版本。克隆当前私有仓库后，不需要另找 DataLib 或字库；构建脚本会从素材目录生成运行资源包。未提交原 BDA、完整固件、个人存档或重复的整包 DataLib。

在仓库根目录安装已验证的图片处理依赖：

```powershell
python -m pip install -r requirements-assets.txt
```

工具分为 `asset_tool.py` 命令行入口、`mission_assets/archive.py` 索引与文件打包、`mission_assets/images.py` 图集/RLE 编解码。正常 C 游戏运行不依赖 Python 或 Pillow。

## 浏览和编辑

直接在浏览器打开 `assets/mission/catalog.html`，按资源 ID 筛选，点击预览打开完整 PNG。编号与游戏调用的资源 ID 相同；例如 `images/00001.png` 是标题菜单背景。

图片是完整图集，不要重新排序图块。`manifest.json` 记录逻辑宽高、单格宽高、图块数量、24/32 位原格式和校验值。24 位图片用洋红色作为透明色键，PNG 已将其呈现为二值 alpha；32 位图片保留 alpha，并同时处理色键。24 位原格式不接受新增半透明像素，原尺寸旧格式回包会明确报错；独立尺寸纹理使用完整 RGBA。

音频可直接编辑 `audio/ID.wav`，保持单声道、16 位有符号 PCM、11025 Hz；这是游戏初始化实际使用的采样率。脚本、地图和其他记录已按资源 ID 分离，仍保留原二进制格式，不能把它们当作已完整还原的可编辑场景工程。

## 重新打包

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission --out build/data
```

输出 `DataLib.dat`、`DataLibIndex.dat`、字库、默认配置与 `asset-build.json`。报告列出实际变化的资源 ID。已有个人存档和输出目录中的用户配置会保留。

未修改图片复用原编码；PNG 重新保存但像素未变时也复用原编码。修改过的原尺寸 PNG 会重新编码为 H1 分块 RLE；尺寸不同的 PNG 默认导出为独立原生分辨率纹理，原 DataLib 图像作为回退。原始图片编码备份使用 `.h1img.z`，使未修改的整个资源包能逐字节还原。不要删除这些备份，也不要只替换预览图。

构建游戏时，`build.py` 默认打包仓库的 `assets/mission/`。也可显式指定 `--assets 路径`，或用 `--data 路径` 复用已准备的资源。编译器和 SDL 参数见仓库 README。

## 不同分辨率与高清母版

默认打包已支持直接使用不同像素尺寸的 PNG。保留原图格数量和排列，新宽高能分别被原图格列数、行数整除即可；各素材可以使用不同密度。打包器将尺寸变化的图片导出为 `textures/ID.h1tx`，运行时保留原逻辑坐标，在实际画布上采样完整细节。正常流程不需要 `--resize-images`。

`mission-pc.ini` 中的 `render_width/render_height` 决定实际画布尺寸，`window_width/window_height` 决定初始窗口。配置、纹理格式与输入映射见 [显示与高清素材](display.md)。

如需兼容旧版运行时，仍可以显式降采样：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission --out build/data --resize-images
```

这个选项逐格缩回原尺寸并保留 PNG 母版；它不是默认高清替换路径。

## 从其他原始资源重新解包

```powershell
python h1-mission-pc/tools/asset_tool.py unpack --data local-data --out extracted-assets
```

`local-data` 需要包含 DataLib、索引、三份运行字库和默认配置。输出目录必须为空，避免覆盖已编辑素材。原始文件准备工具 `prepare_assets.py` 仍保留，正常克隆构建不需要运行它。

## 验证

```powershell
python -m unittest discover -s h1-mission-pc/tests -p test_asset_tools.py -v
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission --out build/assets-roundtrip
python h1-mission-pc/tools/asset_tool.py verify --assets assets/mission --data build/assets-roundtrip
```

`verify` 检查未修改素材生成的两个包与原始 SHA-256 一致；原尺寸素材有意修改后，校验不同是预期结果。独立尺寸纹理存在时兼容包仍可逐字节相同，`verify` 会明确列出替换纹理 ID；应同时查看 `asset-build.json` 并做游戏检查。

素材工具现有 12 项测试，覆盖原包还原、PNG/WAV 导入、独立尺寸图格及生成文件清理。首次素材交付验证包括 11 项工具测试、全部 2,344 条资源的逐字节回包，以及实际 PNG 修改后重新打包运行：标题图中的 64 个测试像素在 Windows/SDL 游戏截图中准确出现，随后源素材已恢复。证据见 `h1-mission-pc/evidence/assets-validation.json`。原 C 代码和原版资源未变化的游戏场景复用已有验收结果。

可配置画布与真实 2×/4× 显示的当前验证见 [显示说明](display.md) 和 `h1-mission-pc/evidence/display-validation.json`。
