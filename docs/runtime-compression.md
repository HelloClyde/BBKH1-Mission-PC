# 运行资源压缩

仓库的原版 PNG、高清 PNG、透明通道、RIFE 动画帧和工作流保持原样。压缩只发生在生成成品的阶段；不覆盖 `assets/`，不重新生成图像，不减少动画帧。

## 成品大小与读取

同一套完整 2K 运行数据，旧的未压缩布局约 **37.7 GiB**，新的安装数据约 **5.6 GiB**，减少约 **85%**。其中包含 1,232 个普通纹理资源、105 个插帧动作包及地表、小地图、额外 UI，共 1,371 个压缩资源。这里比较的是实际安装数据，外层 ZIP 解开后仍保持压缩。

H1TX、H1AN、H1WG、H1TD、H1MM 的逻辑内容完整保留，外层加 H1CZ v1 容器，每块使用带校验和的独立 Zstd 帧。普通图集默认 256 KiB 一块，动作包 64 KiB，连续地表 4 KiB；较小的地表块适合按行随机读取。旧 DataLib 与存档布局保持兼容。

宿主资源读取层根据索引定位所需块，只缓存一个解码块，继续使用现有纹理缓存。不在启动时展开整套素材，也不生成庞大的解压目录。纹理解码后仍是 BGRA，**此次节省磁盘空间，不降低同等画面下的显存占用**。新程序可读旧的未压缩资源；旧程序不能读 H1CZ，更新数据时应一起更新程序。

## 构建

安装 `requirements-assets.txt`，其中固定 `zstandard==0.25.0`。运行时使用随源码保存的 Zstd 1.5.7 C 解码器，无需安装 Python 或 Zstd。来源、校验和和生成命令见 `third_party/zstd/UPSTREAM.md`，许可证随成品保存。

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

已有未压缩的**生成运行目录**可以转换到全新目录：

```sh
python h1-mission-pc/tools/compress_runtime_data.py \
  --source build/old-2k-runtime --out build/compressed-2k-runtime
```

转换器拒绝已有输出或源目录内的输出，跳过玩家存档，保留原目录并更新成品清单。不要将 `assets/` 当作输入。`asset_tool.py pack --compressed` 供单独图集回包使用；`prepare_ci_data.py --raw` 仅供旧格式对照实验。

Windows 的 `build.py` 和 `package.py` 也默认压缩生成的资源，并随包保存字体和解码器许可证；源码 ZIP 包含 Zstd 解码器源码。已经压缩的资源不会重复编码。

## 验证范围

原生读取测试包含旧格式、顺序／跨块／回退读取、损坏校验和、截断文件、无效头和超过 4 GiB 的逻辑定位。Windows x86、x64 构建与回归已通过；已实际运行压缩原版资源的创建角色、保存、重启读档和设置菜单，并在 2560×1440 场景加载压缩地图和 RIFE 动画。

另用原生 C 解码器逐字节对照主角图集、树、UI、插帧动作包和连续地表。平台 CI 在 Linux、macOS Intel／ARM64 和 Android 模拟器使用默认压缩数据运行游戏。自动测试不代表完整剧情、全部地图或 Android ARM64 真机验收。
