# SeedVR 与原生透明素材批处理

水面 407／图格 1 的旧结果也已被用户否定：它没有明显漏底，但材质存在块状拼贴，不能算水面质量通过。当前采用 [GPT Image 水面重绘及周期投影](../assets/materials/water/README.md)，旧模型图与统计保留为历史证据。

**历史静帧试验，已撤回动画一致性通过的判断。** 用户指出同一男主的发型漂移后，复查确认单帧 SeedVR 本身也会把头发补成不同纹理，逐帧 Qwen 还会再生成细节。动画转向 [视频 SeedVR 与 BiRefNet 新遮罩试验](temporal-assets.md)，不再启动整套逐帧 Qwen 生产。纯 Qwen 原生 2K 路线继续停止。

下方记录此前按透明度分流的静帧流程：不透明图格仅用 SeedVR2 7B；透明图格使用 **SeedVR 未套遮罩的 RGB → Qwen Image 2.1 原生 RGBA**。Qwen 输出侧直接连接配套 VAE 和 SaveImage，没有旧 mask 输入。这些作业保留用于比较与选择性精修。

默认实际画布为 2560×1440，可通过 `--width`、`--height` 配置素材密度，通过 `mission-pc.ini` 配置运行分辨率。原逻辑图格、资源 ID、帧序和锚点保持。比如 150×150 的人物逻辑图格对应 800×794 的物理纹理，不会把每个人物拉成整屏。

整套源素材为 1,233 张图集、22,375 个压缩图格槽；压缩图格不总等于运行时动画帧。本轮按压缩图格精确去重后：

| 路径 | 去重图格数 |
| --- | ---: |
| 不透明，SeedVR | 60 |
| 透明，SeedVR → Qwen | 9,103 |
| 单色轮廓，原 RGBA 联合重采样 | 3,694 |
| 已确认 Qwen 变形的光效 65～79，原 RGBA 保形 | 15 |

另有 304 个全透明槽、2 个纯色槽和 9,197 个重复槽。纯色轮廓没有可供模型恢复的材质；保形光效没有把改变过的 RGB 与旧 mask 拼接，而是对原 RGBA 一起重采样。所有重复槽仍占据原图集位置。

## 执行与续跑

使用已有 ComfyUI 和安装好 Pillow、NumPy、SciPy、requests、aiohttp 的 Python 环境。模型文件及 SHA-256 见 [模型试验记录](../h1-mission-pc/evidence/qwen21-native-rgba.json) 和 [SeedVR 说明](superres.md)。工具不安装节点，不重启服务，不打断其他任务；每批只在共享队列空闲时提交。

```powershell
python h1-mission-pc/tools/upscale_hybrid.py `
  --out "D:/H1-Mission-HD" --comfy-input "E:/ComfyUI/input" `
  --width 2560 --height 1440
```

也可按 `--phase plan|shape|seedvr|qwen|finish` 分阶段运行。再次执行同一命令会复用已有文件与已提交 prompt ID；`progress.json` 显示当前阶段，`jobs/` 保存完整实际图、参数、prompt ID 和服务器输出名。完成的图格及手工修订保留。源素材不要在同一任务中途修改；打包器还会复核全部源文件指纹。

本历史流程在两个模型的编码器前均使用 `RebatchImages(batch_size=1)` 的输出列表，适用于彼此无关的静图。它也把真正连续的角色动作切开了，因而不能利用视频的时间上下文；新动画流程已取消 SeedVR 前的 singleton 拆分。Qwen 仍逐张编码参考，避免其 `image[:1]` 丢掉后续图格。

此前展示的主角四帧跨越了待机与走路边界，轮廓与落点检查没有发现头部纹理切换；不再将这组结果视为一致性通过。怪物、地面图块、细树枝和界面文字的静态抽样仍保留。以下上排为原图，下排为历史混合输出，不是游戏运行截图。

![同尺寸素材抽样](screenshots/hybrid-families.png)

透明图格先按可见区域选取带安全边距的矩形，按原物理密度放大。Qwen 参考图为未裁切 RGB，补中性灰至 32 像素网格；输出只去掉添加的矩形空白，再放回固定位置。原 Alpha 仅参与矩形定位及质量比较，**不参与输出像素遮罩**。原生 PNG 保存在 `native-rgba/`，生产图格只把模型生成 Alpha≤3 的残留清零，以免多层累积成雾；`seedvr/` 保留独立 RGB 中间图。

## 复核与打包

`qa/` 记录生成轮廓与原图的重合、面积变化、空白边距残留及可见区域的透明强度变化。原素材有 193 张图集包含真实的中间 Alpha 值，不能只检查输出是否存在透明通道。异常结果放入 `review/`，不自动混进 `tiles/`；这些指标用于找异常，不代替画面质量验收。存在缺失或待复核图格时，工具拒绝写出完整 `profile.json`。

界面文字须单独看图核对，轮廓一致不能证明汉字没有被改写。`review_hybrid.py --root <目录>` 列出待复核项；带 `--key <键> --compare <对比图.png>` 生成同尺寸对照。核对后用 `--accept --note "具体核对结果"` 接纳；确实改坏的文字或特效可用 `--preserve-original --note "具体问题"` 联合缩放原 RGBA。后者不会拼接改变过的 RGB 与旧遮罩，并在最终 profile 中独立记载，不能计作模型质量通过。原始模型输出仍保留用于后续精修。

9000 系列地名也属于文字素材。“光明城”实图已逐字核对；爆炸光效 5541 的模型结果丢失了外围渐隐，已明确退回原 RGBA 联合缩放，未把尖锐的失败样本混入成品。实际图、作业和判断见 [抽样记录](../h1-mission-pc/evidence/hybrid-batch-pilot.json)。

只有全套图格已接纳后，才能打包：

```powershell
python h1-mission-pc/tools/asset_tool.py pack `
  --assets assets/mission --profile "D:/H1-Mission-HD/profile.json" `
  --out "D:/H1-Mission-PC-2K/data"
```

H1TX 按图格流式写入 BGRA，运行时按需缓存，避免把巨大动画图集一次装入 32 位地址空间。全套 QHD 原始纹理约 35.6 GB，PNG 及模型中间图另占磁盘。后续精修仍用 [逐格编辑入口](superres.md)，不要直接覆盖去重共享图格。
