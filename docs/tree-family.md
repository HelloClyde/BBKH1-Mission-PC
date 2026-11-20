# 树木家族 Tile 补齐

本页为 ca8daca 树木批次记录；后续仅修改的物品 HUD11 见 [面板修正](hud-item-panel.md)，树木母版保持。

此前只将 1007、1036 两种树接入已确认的 Tile 结果。其余树仍使用先前的 SeedVR 或保持帧，因此换地图、换树种时仍会看到模糊树冠。本轮按原始资源清点了 32 项树木及木本植物，包含阔叶树、花树、秋叶、枯枝、雪树和棕榈。它们的图集 ID、分类和处理策略固定在 `workflows/mission-restoration-policy.json`；最终完成、检查及安装范围以 `tree-family-completion.json` 和验证记录为准。

## 当前默认策略

树木使用 FLUX.2 Klein 9B 空间 Tile：原 RGBA 合成背景、RealESRGAN 初始化、1024 像素块及 128 配置重叠、参考条件采样、重叠合并、新 BiRefNet 透明度及原图配色。这里的 Tile 是模型实际逐块处理，包含分块前的 VAEEncode 与分块后的采样／解码／合并，不是仅分块 VAE。

其他新 RGB 任务默认 SeedVR，角色动画保留顺序帧 SeedVR。该默认策略不意味着重做已确认的地表、水面、菜单和其他素材。用户明确要求保留的 17 张 HUD／面板保持现状，传送书保持完整原图直接 SeedVR，不去字、不贴字。历史 `upscale_hybrid.py` 的 Qwen 试验及旧 alpha 回套入口不能当作当前默认生产方案。

已经认可的 1007、1036 逐字节保留。1004 与 1007 的原始 alpha 几何一致，是配色变体，复用已验证的 Tile RGB／新遮罩，再匹配 1004 的参考配色；不伪称为新模型作业。其余树使用各自原 RGBA 独立生成。

## 树种与透明边缘

阔叶树使用原参考位置和叶形约束；雪松单独约束细针叶、枝层和原积雪，棕榈约束长羽状叶，花树约束原花簇；枯枝禁止添加叶片，并约束原分枝关系。雪地阔叶和雪地细枝明确以白色积雪、霜晶为主要材质，保留原积雪覆盖和附带石块。通用树木提示词曾将雪松重构为阔叶，另一份低强度雪松结果过软；首轮另外三张雪树有积雪减少或枝型变化，一张备用树带近洋红源背景。半强度源潜变量的枯枝试样也比旧版更软，因此回到已确认的正常四步 Tile 配置。这些试样均拒绝，不能混入最终母版。

绿色及普通木材使用白底。雪树使用与积雪区分的蓝底，避免白雪与白底难以分离；原洋红色键及原图中的近键色 252/17/251 先规范为透明输入，不移除正常粉花。小树只在推理画布外补背景，模型输出再裁回原框；图片物理尺寸与逻辑落点不随推理留白变化。

8223、8272 是带石块的组合图，完全空潜变量采样曾在空白处增加枝冠，因此单独使用源潜变量及 `denoise=0.75`，在原四步 sigma 表中采样末三步，并明确约束原横向树冠和空白位置。具体图和提示词以对应作业记录为准；这与已拒绝的八步、半强度软化试验不同。

这两张组合保形结果仍偏软，最后仅在新 alpha 的内部融合完全 Tile 结果的高频亮度；材质色度和亮度不相容时降低权重，亮度变化上限 10.9 Lab L，并轻度锐化已有结构。新 alpha 的所有字节和校色前边缘 RGB 不变，额外生成的树不会随细节融合进入轮廓。结构图在 `structure-rgba.png`，额外 Tile 输入／图／RGB／遮罩在 `detail-donor/`，参数在 `detail-fusion.json`。它们的细节增益比直接 Tile 的树小，不能视为同等程度的高清重建。

新 RGB 分别做整图与原生 1024 分块 BiRefNet，重叠权重归一化后合并。颜色、背景键与局部前景投影仅参考新 RGB，原遮罩用于输入合成、颜色参考及离线比较，不用于覆盖输出。雪树另外清除背景蓝色残片，避免校色后变成灰色孔洞。Color Match 按叶、花、雪、上部枝条和下部树干采样参考颜色；保留亮度纹理、只修材质亮度均值和色度，不模糊或缩放新细节，透明度逐字节保持。

有些绿色配色变体连树干也偏绿，颜色分组里几乎没有独立树干样本；此时使用树冠／树干位置分组，记录在校色报告中。不能把这种情况误当作透明度缺失，或为补树干而回套旧 mask。

## 编辑和复现

先生成独立 RGB，再从记录的 RGB 完成透明度和配色，断点复用相同作业 ID：

```powershell
python h1-mission-pc/tools/restore_tree_family.py --assets assets/mission `
  --base assets/mission-hd-scene --out build/tree-family-review `
  --comfy-input E:/ComfyUI/input
python h1-mission-pc/tools/finish_tree_family.py --assets assets/mission `
  --base assets/mission-hd-scene --out build/tree-family-review `
  --comfy-input E:/ComfyUI/input
```

两条命令均可重复传 `--resource ID` 只处理指定树种。已接受的两种树保留，配色变体复用也记录来源；不要删掉作业 ID 盲目重提。改变提示词／模型参数应使用新候选目录。`review_tree_family.py` 生成原图、旧母版、新结果及同坐标 1:1 细节对照。

组合图的最后融合可以直接用仓库缓存复现，不重新运行模型：

```powershell
python h1-mission-pc/tools/refine_tree_composites.py --assets assets/mission `
  --structure assets/mission-hd-scene --detail assets/mission-hd-scene `
  --out build/tree-composite-replay
```

32 项包含原先两张保留、27 张新增常规 Tile、一张同几何配色复用及两张保形融合组合。本轮接受使用 29 个主要 RGB 作业和两份额外细节 RGB；首轮错误整图、软化试样及中断试验另列于 `tree-family-rejected-trials.json`，不作为完整母版。

普通回包不需要 ComfyUI：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out build/scene-data
```

## 验收边界

32 项中的 27 项能在原地图静态对象表中找到实例，另外 1004、1039、1103、8226、8235 为无静态引用的源变体，单独离线检查。渲染存档仅调整私有副本的地图、角色位置与镜头，选择原地图未阻塞／未占用／非触发地面；地图、脚本、剧情和 NPC 资源不改动。它们用于原地图静态绘制检查，不计为剧情、任务或传送流程通过；地名等剧情状态仍来自原存档。

检查包括每张母版的布局、树种、孔洞、亮／暗背景、配色及 1:1 细节；原图轮廓 IoU 仅辅助发现几何变化，不能证明美术质量。运行纹理的图格、尺寸、索引和落点保持原样；程序、独立阴影及其他素材不因这批树木替换而改变。此前两种树的历史方法和证据见 [最初的树木替换](tree-detail.md)。

## 本轮结果

32 张母版均已逐图查看，新增替换 30 张，原两张的 PNG 文件字节保持。27 个原地图 Windows SDL 绘制检查全部通过：实际绘制目标资源、2560×1440 画布、私有存档未写回，无加载失败、待绘制资源及越界。其余五张仅离线检查，不计为实景通过。

树木工具的 12 项检查通过；两张组合的缓存 CLI 复现与两张保留树的 CLI 文件保留均为 2/2、PNG 逐字节一致。原生源码、打包代码及相关旧输入未变化，因此复用连续地表阶段的 12 项原生检查和 20 项打包检查。具体指纹、日志、限制与安装保护哈希见 `h1-mission-pc/evidence/tree-family-validation.json`。

现有 2K 包只替换了 30 个测试过的树木 H1TX，446 张图集总数及字节数不变；原两树、其他 17 张 HUD／面板、完整原字 SeedVR 传送书、程序、地表材质、存档和配置保持。运行时有纹理缓存，已打开的游戏需要保存退出后重新启动。

以下为实际游戏帧的 1280×720 预览，原始捕获为 2560×1440：

![新增阔叶树实景](screenshots/tree-family-1032.jpg)

![雪树林实景](screenshots/tree-family-8243.jpg)
