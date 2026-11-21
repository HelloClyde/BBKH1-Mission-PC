# 选中按钮的图集接缝

主菜单、声音和阴影开关、音量滑块、创建角色及设置页的“确定”按钮选中后出现细线。原因有两层：原生绘制只把采样限制在整张纹理内，非整数缩放时会读到请求裁剪区域外的分隔线；整张 SeedVR 图集中，分隔线的灰白晕边还会进入按钮自身的有效区域。声音开关的整块不透明背景也与设置页的背景略有差异。

`bitmap.c` 现在以源裁剪区域内的像素中心计算上下界，在保持原采样相位的同时约束采样。目标边界、逻辑尺寸、点击区域、透明度和游戏逻辑保持原规则，原图回退也遵守相同边界。

资源 2、4、29、51 共 22 个按钮区域同时修正了素材边缘。按原图白色分隔线确认相邻边，只延展两枚实际像素，必要时清理该边一枚原像素范围内的明显浅色直线。声音开关的外部棕色区域由现有高清 RGB 的颜色和外部连通性识别，再匹配到已接受的声音设置背景。内部图案和原字保留，alpha 每个字节保持；没有新增模型任务、贴字或整图重新生成。

修复前的四张高清 PNG 保存在 `assets/mission-hd-scene/ui-atlas-repair/inputs/`，图格定义在 `workflows/mission-ui-atlas-regions.json`。可无 GPU 复现：

```powershell
python h1-mission-pc/tools/repair_ui_atlas_edges.py `
  --assets assets/mission --base assets/mission-hd-scene `
  --inputs assets/mission-hd-scene/ui-atlas-repair/inputs `
  --out build/ui-atlas-replay
```

现有 `asset_tool.py pack` 的高清 profile 回包流程直接读取四张接受后的 PNG，无需特殊运行时素材滤镜。`profile.json` 的逻辑/物理尺寸、图格和其他母版保持不变。原始 `assets/mission/` 未修改。

新增裁剪回归在修复前真实失败，在修复后通过：白色相邻格包围绿色按钮，覆盖四种输出分辨率、十个绘制位置、非整数高清图集、缩小图集、原图回退和屏幕裁剪。全套原生 CTest 为 13/13；素材定向检查 4/4；四张 PNG 的保留输入 CLI 重放逐字节相同，H1TX 的 BGRA 与发布 PNG 一致。

Windows 实际运行旧版七个用例和候选七个用例，均退出码 0、`failed=0`，无待绘制资源或越界。选中/切换/滑动均通过真实游戏事件处理完成，只向测试新建进程发送输入。鼠标测试先发送位置事件，因为 SDL Windows 的按钮事件使用最近的鼠标位置；早期输入标定失败的试运行未计入验收。原生源码不变时复用已通过的 13 项测试，素材调整后只重跑受影响的 UI 检查。

下图是同位置实际 2560×1440 游戏帧裁剪，左为修复前，右为修复后：

![选中按钮修复前后](screenshots/ui-crop-comparison.jpg)

完整记录为 `h1-mission-pc/evidence/ui-crop-validation.json`。这是 Windows 原生 C 移植版截图，不是真机截图。现有 2K 包安装了验证过的 EXE 和四张 H1TX；其余 442 张纹理文件身份未变，存档、配置、字体及地表材质哈希未变。已打开的游戏需保存退出后重新启动，载入新程序及纹理。
