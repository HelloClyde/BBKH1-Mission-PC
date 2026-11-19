# GPT Image 水面材质

使用内置 `image_gen`（GPT Image）编辑工具，参考原资源 407／图格 1 及被否定的水面比较图，重绘连续水面。实际工具输出 **1254×1254**，保存在 [gpt-water-master.png](gpt-water-master.png)。这是参考原图的高清重绘，不是无损恢复；没有将 1254 冒称为原生 2K，模型具体版本未由工具返回。原始提示词见 [gpt-water-prompt.txt](gpt-water-prompt.txt)。

[water-2k.png](water-2k.png) 是适配 **2560×1440 游戏绘图密度**的 341×169 图格。工具按周期 UV 将母版投影到原 64×32 菱形几何，过滤细纹混叠，并以半纹素保护边处理相邻图格取整。透明区域由固定几何计算，没有套回旧 Alpha，也没有额外生成噪点、锐化或调色。

母版对边并非逐像素相同，不能声称数学上精确无缝。最终导出 PNG 的 5×5 铺图已视觉检查，原先明显的块状纹理和格线得到改善；内部 691,859 像素检查的漏底背景数为 0。下面是原图、旧 AI、新 GPT Image；这是素材拼接预览，非游戏运行截图。

![水面比较](../../../docs/screenshots/gpt-water-comparison.png)

[source-mapping.json](source-mapping.json) 列出 9 个逐像素相同的原水面槽。仅替换这些槽；岸线、其他水面变体及动画水效仍待适配。

## 重建局部素材包

在仓库根目录使用具备 Pillow、NumPy 的 Python，目标密度可配置：

```powershell
python h1-mission-pc/tools/prepare_water_material.py `
  --out "build/gpt-water-2k/profile" --width 2560 --height 1440
python h1-mission-pc/tools/asset_tool.py pack `
  --assets assets/mission --profile "build/gpt-water-2k/profile/profile.json" `
  --out "build/gpt-water-2k/data"
```

生成工具验证映射中的原图格与整体源指纹。局部 profile 覆盖 9 张原图集中的 9 个水面槽，其余 3,671 格使用 `{"original_frame": 索引}`：从已验证的原 PNG 取出 RGBA 并最近邻采样，不能计为 AI 高清化。打包器仍只依赖 Pillow，流式写出 848,299,168 字节 H1TX，原 DataLib 和索引均逐字节保持。仓库只保存母版、提示词、映射、工具及预览，不保存模型或 H1TX。

profile 的 `complete: true` 仅表示这组指定资源可打包，不表示全套高清游戏完成。后续合入全量 profile 时，只应用映射中的 9 个水面槽，保留全量 profile 的其他高清格，避免用此处原图回退覆盖已完成的高清图。

精修入口也支持原图回退；默认 `--assets assets/mission`，使用其他源目录时显式指定：

```powershell
python h1-mission-pc/tools/asset_tool.py edit-frame `
  --assets assets/mission --profile "build/gpt-water-2k/profile/profile.json" `
  --id 407 --frame 1
```

## 已验证范围

19 项素材工具测试通过，覆盖原图回退颜色／Alpha、失败不覆盖旧档案、回退格独立精修等。打包后逐个核对 9 个水面槽的 BGRA 与导出 PNG 一致，逻辑网格及文件长度正确。

隔离的 2560×1440 Windows/SDL 场景加载退出码 0、错误数 0，追踪确认读取到资源 741 的高清图集。这证明格式与场景加载可用，水面视觉结论来自重复铺图；未逐项看过所有新水块与岸线，也没有覆盖用户主运行目录。详见 [验证记录](../../../h1-mission-pc/evidence/gpt-water-validation.json)。

旧生产缓存中共享这 9 个槽的水面图已换成新版，旧图片和旧 QA 另存保留。最终 profile 会把此项记录为 GPT Image 材质替换，单独计数，不会把它算成旧 Qwen 原生 RGBA 的质量通过。对应 10 项流程约束测试通过。
