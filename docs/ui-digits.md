# C 绘制的界面数字

数字资源 17 已由原生 C 矢量绘制接管。原 AI 超分会给 0～9 添加斑点、断笔和不一致的轮廓，数字不再使用该生成结果。

实现集中在 [ui_digits.c](../h1-mission-pc/native/platform/ui_digits.c)，用统一笔画、基线、三次贝塞尔曲线和 4×4 子像素抗锯齿生成十个字形，没有系统字体、外部字体许可、模型或运行时下载依赖。白字黑底、金字棕底沿用原资源的两套配色和排列。数字顺序、每字 8×12 的逻辑字格及数值右对齐沿用原游戏。

![原图、AI、C 数字对比](screenshots/ui-digits-comparison.png)

实际纹理尺寸取自 `mission-pc.ini` 的绘图分辨率：2560×1440 时数字图集为 43×1271，3840×2160 时为 64×1906。它们都映射回原 8×240 逻辑图集，游戏仍按 20 个字格裁剪。数字图格进入现有 LRU 缓存，普通绘制复用像素，不为每个数字或每一帧重新计算曲线。

资源绑定到 ID 17 后，运行时先生成 C 字形，再考虑其他外部纹理。因此已有 `00017.h1tx` 的 AI 图片也不会盖掉代码数字。其他资源继续使用正常纹理加载。新建超分计划保留源图指纹，但不再将资源 17 提交给模型；历史计划与旧缓存保留作证据，不会被当作当前数字来源。

原始 `assets/mission/images/00017.png` 和 DataLib 均未覆盖。[digits-2k.png](../assets/generated-ui/digits-2k.png) 是从实际 C 渲染探针导出的效果示例，不是游戏依赖。要修改字形，调整 C 模块中的 `digit_paths`；要修改配色，调整 `ui_digits_render` 的颜色值。重新编译即可生效。

## 实际验证

已完成 480×272、1280×720、2560×1440、3840×2160 四种尺寸的 20 个字格、白／金配色、抗锯齿、缓存命中、解码地址解绑，以及损坏的旧 AI 纹理被绕过的检查。数字探针和受影响的图形／分辨率回归共 3 项 CTest 通过；超分计划排除规则及既有约束共 9 项 Python 测试通过。源码模块和函数注释检查通过。

```powershell
cmake --build build --target h1_mission_ui_digits_probe h1_mission_resolution_probe h1_mission_graphics_probe
ctest --test-dir build -R "mission_ui_digits|mission_resolution|mission_graphics_colors" --no-tests=error --output-on-failure
python -m unittest discover -s h1-mission-pc/tests -p test_hybrid_assets.py -v
```

`h1_mission_ui_digits_probe` 同时导出 `ui-digits-2k.ppm`，可用普通图片工具转换成 PNG；预览与运行时调用同一个 C 绘制模块。

以下为 **2560×1440 Windows/SDL 实际游戏属性界面**，确认运行追踪出现 `UI_DIGITS C-vector logical=8x240 physical=43x1271`。新程序读取隔离存档副本，未改动存档；运行错误数为 0。其他美术仍是该隔离运行目录的素材，不代表全套高清包验收。

![实际游戏中的 C 数字](screenshots/ui-digits-game.png)

具体候选指纹与范围见 [验证记录](../h1-mission-pc/evidence/ui-digits-validation.json) 和 [CTest 日志](../h1-mission-pc/evidence/ui-digits-checks.txt)。本轮没有重复运行未修改的算术、战斗、手柄和全部剧情测试。
