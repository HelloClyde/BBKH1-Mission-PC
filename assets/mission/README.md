# 《使命》可编辑素材

本目录包含从本地原游戏资源解包的全部 **2,344 个有效资源条目**，原资源 ID 保持不变。

| 目录或文件 | 内容 |
| --- | --- |
| `catalog.html`、`previews/` | 可离线打开、按 ID 搜索的图片索引；预览为图集第一格 |
| `images/` | 1,233 张完整 PNG 图集，保留原图块排列、色键和 alpha |
| `audio/` | 266 个单声道、16 位、11025 Hz PCM WAV |
| `scripts/`、`maps/` | 58 个原格式脚本及 30 个原格式地图 |
| `records/` | 757 个其他原格式数据记录，按原类型分组 |
| `fonts/`、`defaults/` | 运行字库和原始默认配置；不含个人存档 |
| `original/images/` | 原图片编码的 zlib 备份；用于未修改素材逐字节还原，不要直接编辑 |
| `manifest.json` | 原 ID、类型、索引槽、校验值、图块/图集尺寸及可编辑文件路径 |

打开 `catalog.html` 找到资源，编辑 `images/资源ID.png` 后，使用仓库的 `h1-mission-pc/tools/asset_tool.py pack` 生成 DataLib。PNG 是编辑入口，缩略图和备份不是编辑入口。工具会自动更新资源长度与偏移。

完整命令、高清母版与原逻辑尺寸的关系见 [素材工具说明](../../docs/assets.md)。素材来源及许可范围见 [DATA_NOTICE](../../DATA_NOTICE.md)；这些原游戏派生素材不适用本项目的 MIT 许可。
