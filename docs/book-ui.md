# 传送书原图直接 SeedVR

用户确认原图第二页就有纸角卷起的造型，要求保留原图，只做 SeedVR 超分，不再去字或重新贴字。当前45/46两张书页都以完整原图为输入，保留原有书法标题、白色页脚、横线、配色和卷角。之前换成Noto的标题及页脚已被替换，尚未安装的字形重建、配色和展平纸面实验均已撤回。

链路采用既有SeedVR2 7B INT8、种子42、Euler单步、CFG 1、512/128分块VAE及工作流自带Lab颜色恢复。原240×219书页恢复为1280×1159，逻辑坐标与点击区域保持原样。透明输入合成中性灰底，输出仅从新RGB分离透明边缘及去灰污染，不把放大的旧alpha套回去。

**没有去字、贴字、换字体或额外配色后处理。** 输入中原不透明像素与原PNG的RGB一致；成品所有完全不透明像素与实际SeedVR RGB逐像素一致。标题与“上一页／下一页”均由模型直接恢复，不能称为重新排字或精确字体光栅化。城市列表是游戏原有动态文字，仍由现有程序绘制，本轮未修改程序和动态字体。

接受的原图、灰底输入、工作流及RGB保存在`assets/mission-hd-scene/book-direct-jobs/`；母版指纹、轮廓和不贴字记录在`book-completion.json`，模型／作业身份在`book-direct-model-identity.json`。旧`book-jobs/`是上一轮去字后贴字的历史，不代表当前输入。

重新生成独立候选：

```powershell
python h1-mission-pc/tools/restore_book_ui.py --assets assets/mission `
  --base assets/mission-hd-scene --out build/book-direct-review `
  --comfy-input E:/ComfyUI/input
```

正常回包只使用接受的PNG，不需要模型或GPU：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out build/scene-data
```

Windows SDL在原传送点使用独立存档副本，打开第一页、PageDown翻第二页、PageUp翻回、Esc关闭四项通过，均为2560×1440，无待加载或越界位图。打开与翻回第一页的完整帧缓冲逐像素相同，未发现旧页累积；原图卷角应保留，不能以去掉卷角作为翻页正确的标准。

运行目录只替换45/46两张H1TX，程序、其他纹理、地表材质、存档和配置不变。原生检查复用相同程序／源码／输入已通过的12项结果，透明处理助手复用未改动的5项检查。当前输入与模型RGB一致性另做逐像素验证。详情见`h1-mission-pc/evidence/book-direct-validation.json`。

![直接SeedVR第一页](screenshots/book-direct-first.jpg)
![直接SeedVR第二页](screenshots/book-direct-second.jpg)
