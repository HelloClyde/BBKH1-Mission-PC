# 显示分辨率与独立尺寸素材

运行目录的 `mission-pc.ini` 控制实际绘图画布和初始窗口尺寸。标准构建首次复制该文件，后续构建保留已有配置。也可以用 `h1_mission.exe --config C:/path/to/mission-pc.ini` 指定配置文件。

```ini
[display]
window_width=1920
window_height=1080
render_width=1920
render_height=1080
filter=nearest
render_fps=60

[assets]
texture_directory=data/textures
cache_mb=64
```

| 设置 | 含义 |
| --- | --- |
| `window_width/window_height` | 初始窗口尺寸，可拖动窗口继续调整 |
| `render_width/render_height` | 所有画布的实际像素尺寸，PC 截图也使用这个尺寸 |
| `render_fps` | 地图显示帧率目标，30～60，默认 60；不改变 30ms 玩法逻辑步长 |
| `filter` | 最终画布缩放到窗口时的滤镜：`nearest` 或 `linear` |
| `texture_directory` | 打包器生成的独立尺寸纹理目录，缺少替换图时使用原素材 |
| `cache_mb` | 高清图格缓存预算，单位 MiB，范围 1～512，默认 64 |
| `gpu_cache_mb` | GPU 纹理缓存预算，单位 MiB，范围 1～1024；桌面默认 512，Android 默认 256 |

随仓库配置为 1280×720；没有配置文件时默认 960×544。单个实际画布最多 16,777,216 像素，可配置 1920×1080、2560×1440、3840×2160 等尺寸。无效配置项会报告文件与行号，画布超出像素预算时单独报错；显式指定的配置不存在时不会静默忽略。

游戏的地图、碰撞、UI 布局和存档继续使用原有坐标单位。480×272 是原布局的坐标基准，不是现在的实际帧缓冲限制。绘图边界映射到配置的实际画布，直接以 RGB888 提交给 SDL，没有先缩回 480×272 或 RGB565 的中间呈现步骤。窗口与画布比例不同时 SDL 留边；鼠标事件先由 SDL 映射到实际画布，再统一映射到游戏坐标，留边区域点击会被忽略。文字输入候选框的位置也转换到窗口坐标。

## 使用不同像素尺寸的素材

界面数字资源 17 已由 [原生 C 矢量字形](ui-digits.md) 接管，按当前绘图分辨率生成白色、金色 0～9，并复用图格缓存。该资源优先使用代码绘制，不读取原数字 PNG 或 AI 替换纹理；其他素材继续按下方方式替换。

1. 在 `assets/mission/catalog.html` 找到资源，修改对应 PNG。
2. 保留原图格数量和排列；整张 PNG 的宽、高必须分别能被原列数、行数整除。每种素材可以使用自己的像素密度，不要求全项目同时放大，也不只限于整数倍。
3. 按常规命令打包或构建，默认保留新素材的真实像素。

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission --out build/data
```

原尺寸图片继续进入 DataLib。像素尺寸改变的 PNG 导出为 `data/textures/资源ID.h1tx`，DataLib 中保留原图和原几何信息作为兼容回退。游戏按原逻辑图格裁剪，采样独立尺寸纹理到实际画布。比如原来 480×272 的标题背景可以换成 960×544 或 1920×1088，而按钮坐标和触屏范围无需改动。原图与不同密度的新图可混用。

`.h1tx` 是构建产物，不需要提交到 Git。保留和提交 PNG 母版即可。打包器会管理生成文件；恢复某张 PNG 的原尺寸并重新打包时，会删除其先前生成的替换纹理。替换素材后重启游戏。

纹理文件头为小端 `<4s7I`：`H1TX`、版本、原图格宽高、实际图格宽高、列数、行数，后续为逐格排列的 BGRA32 像素。运行时逐格读取，并以 LRU 保持缓存预算，不会把整套高清动画同时展开到内存。传统整张 PNG 打包最多 256,000,000 像素；逐格 profile 和运行时最多 512,000,000 像素。单个图格必须能放入配置的缓存预算。批量生成 2K 素材见 [ComfyUI 工作流](superres.md)。

当前新生成的 2K 运行包使用 `cache_mb=256`，原版未配置时仍默认 64 MiB。这是 CPU 解码贴图缓存预算，不是整个进程或显存的总上限；该调整与整帧直接解码的验证见 [运行内存优化](memory-optimization.md)。

GPU 缓存单独使用 `gpu_cache_mb`，计入缓存的完整纹理像素并限制条目数量；渲染目标、天气和驱动分配不在此预算内。大量高清插帧怪物同时出现时，较大的 GPU 缓存可减少反复上传；本机 1 GiB 配置的实测及边界见 [末日熔岩性能优化](lava-performance.md)。

`--resize-images` 仍提供显式的旧格式降采样导出；使用它会丢弃输出中的高清细节。正常高清替换流程不需要此参数。运行时支持高清素材，但仓库中的原美术和点阵字库没有因此自动变为高清重绘。原游戏要求连续像素指针的兼容读取接口保留原布局快照；PC 程序的截图参数输出完整配置分辨率。

## 验证范围

图形探针验证实际画布、跨画布细节复制、图格裁剪、RGBA 透明、真彩色 SDL 呈现、缓存切换以及窗口调整后的真实鼠标事件。`verify_display.py` 验证三种配置尺寸和真实 2×/4× PNG 经打包后的细像素显示：

```powershell
cmake --build build --target h1_mission_resolution_probe h1_mission_graphics_probe h1_sdl_probe
ctest --test-dir build -R "mission_resolution|mission_graphics_colors|h1_sdl_runtime" --output-on-failure
python h1-mission-pc/tools/verify_display.py --build build --run-dir build/display-acceptance --desktop
```

运行目录必须是全新目录。验证器仅修改其中的私有素材副本，仓库母版和个人存档不受影响。完整记录见 `h1-mission-pc/evidence/display-validation.json`。

以下是配置为 1280×720 的实际游戏画布截图，使用的仍是原美术素材：

![1280×720 实际游戏画布](screenshots/display-city.png)

新版 2K 地表另使用 `data/terrain/grass-detail.h1td`：按独立的世界逻辑坐标生成 6 倍密度地表缓存，再映射到配置画布。画布、窗口及逻辑坐标仍分别配置；缺少材质或图集不适用时沿用原绘制。此缓存不改变角色、建筑、UI 的资源尺寸，详见 [连续地表修正](terrain-surfaces.md)。
