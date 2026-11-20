# 已确认的两种树木替换

本文记录最初 1007／1036 两种树。后续其他树种的统一清点、Tile 流程及验收范围见 [树木家族补齐](tree-family.md)；已认可的这两张母版保留原文件。

原有树木虽已使用 SeedVR，但阔叶细节涂抹，稀疏树冠还把叶间空隙保留成灰色。此次替换截图对应的身体图集 **1007、1036**，使用用户确认的细节和 Color Match 结果；地图内所有引用这两张图集的实例随之更新。其他树种、灌木和地表未在此批次重新生成。

| 身体图集 | 原逻辑尺寸 | 2K 物理纹理 | 已接入方法 |
| --- | --- | --- | --- |
| 1007 阔叶树 | 361×299 | 1925×1583 | 原 RGBA 合成白底、4× ESRGAN 初始化、FLUX.2 Klein 9B Tile、整图／分块 BiRefNet、新 RGB 边缘校正、分区 Color Match |
| 1036 稀疏树冠 | 616×417 | 3285×2208 | 原图 Qwen RGBA 中间结果合成白底、FLUX.2 Klein 9B 低强度 Tile 精修、同一遮罩／校色后处理 |

纹理保留原逻辑矩形、锚点、图格和索引。独立阴影及 C 程序未修改。Tile 是实际的重叠空间分块：各块在模型内独立处理后合并，并非只使用分块 VAE。节点配置为 1024 像素、重叠 128；核心分块节点会回退边缘块起点，实际重叠可以更大，逐块坐标保存在 `tree-completion.json`。仍可能有少量局部重构／接缝变化，不承诺逐叶恢复未知细节。

## 新遮罩与原图配色

BiRefNet 从新白底 RGB 推理 alpha。整图推理能保留主干，但固定 1024 输入会漏掉大树的细碎孔洞；原生分块推理改善孔洞，却可能漏掉局部缺乏上下文的主干。最终合并两者的新遮罩，用新 RGB 的可靠有色区域保留主体，清理已知白底并去除不确定边缘的白色混合。原图 mask 没有盖回新 RGB。

Color Match 只对这份新 RGBA 的颜色进行处理，透明度逐字节不变。参考原图的透明像素不参与配色统计；分别匹配叶片、下部树干和上部枝条，在 Lab 中校正色相／饱和度，仅平移材质亮度均值。没有空间滤波、缩放或重画纹理。

原图白底高强度结果的叶形与树皮有重构，原生 Qwen、连续两遍 SeedVR、补白固定网格等试验没有作为运行时素材混入。1036 的 Qwen 图只作为本次已确认流程的中间参考，保存在 `tree-jobs/01036/qwen-base/`。

## 可编辑母版与复现

运行母版依旧位于 `assets/mission-hd-scene/tiles/`，`profile.json`、`sources.json` 和 `tree-completion.json` 指向准确方法及文件哈希。`tree-jobs/` 保存实际 API 图、白底输入、RGB、整图／分块作业、新 alpha、校色前 RGBA 和配色测量。FLUX.2 模型文件指纹见 `tree-model-identity.json`。原始 `assets/mission/` 保留不变。

配色工具使用 `requirements-superres.txt` 的客户端依赖；重新打包已有 PNG 仍只需要 `requirements-assets.txt`。

```powershell
python h1-mission-pc/tools/match_tree_palette.py `
  --reference assets/mission/images/01007.png `
  --input assets/mission-hd-scene/tree-jobs/01007/pre-color-rgba.png `
  --out build/tree1007-matched.png --report build/tree1007-colours.json

python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out /path/to/game/data
```

此工具针对绿树材质，不是 UI／发光特效的通用校色。保色提示词见 [mission-tree-color-preserving.prompt.txt](../workflows/mission-tree-color-preserving.prompt.txt)，实际旧／新提示词在同一 1024 局部、相同模型、seed42 和四步采样下做过对照。文字约束减轻了绿色偏色，但未独立稳定所有木材色调，后置 Color Match 因而保留。当前接入 PNG 使用实际作业中记录的提示词和确认后的校色；没有声称新提示词已经重新生成整棵树。

## 验证与范围

校色工具的颜色恢复、透明度保持和不可见白色／洋红背景排除检查 2/2 通过；独立工具对两张真实母版重放，RGBA 像素与用户确认稿完全一致。未改变的原生 C、排序、主角／NPC／菜单和地表检查复用此前结果。

`verify_tree_runtime.py` 在独立目录、显式私有测试存档中生成两张原生纹理，再运行 Windows SDL 的两个实际场景。图集 1007、1036 都产生 `TEXTURE_TILE ... 0`，画布为 2560×1440，退出为 `failed=0`，没有漏绘待定对象或图格越界，私有存档不变。测试存档不入仓库。

已验证的两张 H1TX 原样安装到现用 2K 包，总数量仍为 446、总大小仍为 8,449,924,936 字节；用户存档更新前后哈希相同。游戏进程会缓存旧纹理，保存退出并重新启动后生效。

完整记录见 [树木运行与安装证据](../h1-mission-pc/evidence/tree-detail-validation.json)。下图为更新后实际程序画面：

![阔叶树游戏画面](screenshots/tree-game-1007.jpg)
![稀疏树冠游戏画面](screenshots/tree-game-1036.jpg)

下面是配色对照：原图、上一版细节、最终校色母版。

![原图与校色对照](screenshots/tree-palette-detail.jpg)
