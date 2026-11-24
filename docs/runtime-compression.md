# 运行资源压缩

仓库的原版 PNG、高清 PNG、透明通道、RIFE 动画帧和工作流保持原样。压缩只发生在生成成品的阶段；不覆盖 `assets/`，不重新生成图像，不减少动画帧。

## 可选的 1 GB 成品

Windows 2K 成品实测：ZIP **993,611,970 字节**，安装文件合计 **999,803,400 字节**，均小于十亿字节。完整 1,371 个资源已通过原生解码对照，923 个 UI／图标资源像素无损，所有图片和动作帧 alpha 相同。完整记录见 [压缩版验证](runtime-compact-validation.json)。

`--compact` 生成 H1IP v1 图片容器：人物 RGB 为 WebP Q80，普通场景 Q75，UI、数字和全部 alpha 无损。保留原来的 2K 像素尺寸、图集网格、锚点、动作目录和所有插帧。编码器逐图核对 alpha；原生解码器也校验 alpha CRC。该选项不会调用任何 AI 工作流。原有 H1CZ v2 无损构建仍然保留为默认选项。

H1IP 按真实图片而非任意字节块编码，纹理按 tile 定位，动画按帧定位。H1AN 的元数据和透明／非透明游程保持原样，仅非透明 RGB 有损。大地表分成带 16 像素重叠的 512 像素块，以全局坐标混合重叠区，避免存储分块产生新接缝；同时保留原 alpha。独立地块额外保留轮廓采样边缘的原 RGB。完全相同的图片可以共用物理 payload，帧目录和播放时序不变。

基础 DataLib 使用 16 MiB Zstd 块无损保存，通过相同的逻辑 seek/read 访问；写存档仍使用普通文件操作。字体仅移除完整 GBK 映射及 ASCII 无法访问的字形，保留缺字符号、字形轮廓、提示及字宽；生成时逐字验证几何和度量。运行时无需展开整套图片，地表解码缓存最多 16 块。RGB 解码到 GPU 后仍是 BGRA，磁盘压缩不会直接减少纹理显存。

```sh
python -m pip install -r requirements-assets.txt
python h1-mission-pc/tools/prepare_ci_data.py --quality 2k --compact \
  --out build/compact-2k --archive build/H1-Mission-2K-compact-data.zip
python h1-mission-pc/tools/verify_runtime_package.py build/H1-Mission-2K-compact-data.zip --max-bytes 1000000000
```

Windows 成品使用 `tools/package_compact.py`，指定 `--runtime`、`--binaries`、全新的 `--out` 和 `--archive`；可用 `--strip` 移除可执行文件中不参与运行的符号。打包只带运行输入、许可证和简要构建身份；详细构建清单留在生成目录。该工具同时限制安装文件总和及 ZIP 均不得超过 **1,000,000,000 字节**。GitHub Actions 的手动选项 `2k-compact` 使用相同编码链路，检查数据包预算并保存到 Release 草稿；无损大包自动分片，避免占用 Actions Artifact 额度。

已有无损生成目录可以通过 `tools/compact_runtime_data.py SOURCE DESTINATION --decoder NATIVE_ASSET_PROBE` 转换。原生 probe 以流式方式一次导出一个资源，不需要同时保存约 40 GB 原始布局；它只用于构建，不随游戏运行。压缩版需要配套的新程序，不能只把数据复制给旧版可执行文件。

## 成品大小与读取

同一套完整 2K 运行数据，未压缩布局约 **37.7 GiB**，第一版通用分块 Zstd 为 **5.6 GiB**，现在的 H1CZ v2 为 **3.37 GiB**，比第一版再减少约 **40%**，比未压缩布局减少约 **91%**。其中包含 1,232 个普通纹理资源、105 个插帧动作包及地表、小地图、额外 UI，共 1,371 个压缩资源。这里比较的是实际安装数据，外层 ZIP 解开后仍保持压缩。

H1TX、H1AN、H1WG、H1TD、H1MM 的每个逻辑字节完整保留，外层使用 H1CZ v2 容器。每块独立选择普通 Zstd、可逆像素预测后 Zstd，或精确无损 WebP 后 Zstd；所有路径都有 Zstd 校验和，完全相同的块共用存储。普通图集默认 256 KiB 一块，动作包 64 KiB，连续地表 4 KiB；较小的地表块适合按行随机读取。旧 DataLib 与存档布局保持兼容。

像素预测先可逆分离绿通道、相邻像素差值和字节平面，不做量化。WebP 使用 `lossless=True, exact=True`，包括完全透明像素的 RGB 也保留，运行时拒绝有损 WebP。动画采用速度较快的可逆预测，保留每一帧及原目录；相邻帧差分的试验没有带来更好的结果，未引入跨帧解码依赖。压缩等级为 Zstd 19，构建时最多并行 8 个编码任务；这些离线工作不发生在游戏帧循环中。

宿主资源读取层根据索引定位所需块，只缓存一个解码块，继续使用现有纹理缓存。命中纹理缓存时无需重新解码。不在启动时展开整套素材，也不生成庞大的解压目录。纹理解码后仍是 BGRA，**此次节省磁盘空间，不降低同等画面下的显存占用**。新程序可读旧的未压缩资源和 H1CZ v1；旧程序不能读 v2，更新数据时应一起更新程序。

## 构建

安装 `requirements-assets.txt`，其中固定 Pillow 12.3.0 与 `zstandard==0.25.0`。编码器先在主线程加载图像插件，再并行处理独立块，并在完整写入后原子发布，失败时保留已有输出。运行时静态链接随源码保存的 Zstd 1.5.7 和 WebP 1.6.0 C 解码器，无需安装 Python、Zstd 或 WebP。来源与校验和见 `third_party/zstd/UPSTREAM.md`、`third_party/libwebp/UPSTREAM.md`，许可证随成品保存。

```sh
python -m pip install -r requirements-assets.txt
python h1-mission-pc/tools/prepare_ci_data.py --quality 2k --out build/compressed-2k
```

CI 和完整 ZIP 打包使用相同的默认压缩路径：

```sh
python h1-mission-pc/tools/prepare_ci_data.py --quality 2k \
  --out build/ci-data-2k --archive build/H1-Mission-2K-runtime-data.zip
python h1-mission-pc/tools/verify_runtime_package.py build/H1-Mission-2K-runtime-data.zip
```

每个图集生成后立即压缩并写入 ZIP；`data-build.json` 和 ZIP 旁的报告记录压缩前后的字节数。验证器检查数量、容器、实际首块解码及原 DataLib 一致性，拒绝遗漏压缩的纹理或玩家存档。

已有未压缩或 H1CZ v1 的**生成运行目录**可以转换到全新目录：

```sh
python h1-mission-pc/tools/compress_runtime_data.py \
  --source build/old-2k-runtime --out build/compressed-2k-runtime
```

转换器拒绝已有输出或源目录内的输出，跳过玩家存档，保留原目录并更新成品清单。不要将 `assets/` 当作输入。`asset_tool.py pack --compressed` 供单独图集回包使用；`prepare_ci_data.py --raw` 仅供旧格式对照实验。

Windows 的 `build.py` 和 `package.py` 也默认压缩新生成的资源，并随包保存字体和解码器许可证；源码 ZIP 包含两种解码器源码。已有目录升级应使用上述转换器，v2 资源会直接复用。

## 验证范围

原生读取测试包含旧格式、顺序／跨块／回退读取、预测／无损 WebP、透明 RGB、不完整末尾像素、损坏校验和、有损／超限图片拒绝、截断文件、无效头和超过 4 GiB 的逻辑定位。Windows x86 的 24 项、x64 的 7 项检查及素材工具的 20 项检查通过；另有 3 项原子发布和格式升级检查。已实际运行压缩原版资源的创建角色、保存、重启读档和设置菜单，并在 2560×1440 场景加载压缩地图和 RIFE 动画。

整套 **1,371 个资源、约 40.25 GB 逻辑数据**已经全部经过独立原生 C 解码器逐字节对照。平台 CI 在 Linux、macOS Intel／ARM64 和 Android 模拟器使用默认压缩数据运行游戏；构建及运行检查通过，下载产物上传仍受账户存储额度限制。详见 [v2 验证记录](runtime-image-compression-validation.json)。自动测试不代表完整剧情、全部地图或 Android ARM64 真机验收。

本机固定资源区间、文件系统缓存已热、每项 80 次新建解码器读取的均值：主角单姿势约 1.96 ms，大树约 22.32 ms，插帧压缩数据约 0.47 ms；后者不含 RLE 展开和 GPU 上传。这些是缓存未命中时的读取／解压开销，不是每个显示帧的固定成本。2K／300% 视野后台移动测试两版的提交间隔中位数均约 16.5 ms；OS 文件缓存冷热未控制一致，不能由此宣称 FPS 提升或保证全地图帧率。
