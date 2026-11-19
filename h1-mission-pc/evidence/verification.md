# PC 候选验证记录

日期：2026-11-19。平台：Windows x64，GCC 16.1.0，SDL 2.32.10，CMake / Ninja Release，C11。

## 通过

- `tools/build.py`：从现有生成 C 配置、编译并准备原版资源成功，记录为 `repro-build.log`。
- 手写平台层 `-std=c11 -Wall -Wextra -Wpedantic -fsyntax-only`：零警告，记录为 `compiler-warnings.log`。
- `tools/verify_translation.py`：142 个指令模板、4,544 组确定性输入与 Unicorn MIPS32 对照一致，覆盖通用寄存器、HI/LO、PC、512 字节内存区域、延迟槽和 branch-likely 撤销。结果为 `translation-check.json`。
- 最终候选的 `tools/verify_game.py --desktop --run-dir build/h1-mission-pc/acceptance-final`：从没有存档的独立数据目录，通过 SDL 按键执行标题菜单、角色创建、开场、地图移动、保存退出，再启动第二个进程加载存档。两次进程均退出码 0，无 FAULT。
- 保存产生 16,798 字节的 `VERSION-2.0` 存档。保存时地图摄像机坐标 `2320,1190`，第二个进程读档后为同一坐标。原始文件哈希和测试目录见 `acceptance.json`。
- 实际 SDL 视频后端 `windows`，音频后端 `wasapi`。最终两个场景分别混出 79,279 和 30,675 个非零 PCM 采样；这证明 SDL 输出设备及混音路径工作，未对扬声器音质做主观评价。
- 最终画面已查看，见 `pc-loaded.png`。PE 导入只依赖 SDL2.dll 和 Windows 系统 DLL；SDL2 的许可随运行包提供。

最终候选日志：`save-final.log`、`save-final-trace.log`、`load-final.log`、`load-final-trace.log`。源码与可执行文件指纹为 `fingerprints.json`。

## 范围

上面的两个最终场景重验了画布存储与混音更改。较早的调试日志保留用于定位曾发生的接口缺失、错误按键类型和画布拖影；不能用较早失败记录替代最终通过记录，也不能把最终通过扩大为全游戏通关。

尚未逐项验证全部剧情、战斗、任务、物品和地图；没有验证 CC2500 联机、Linux/macOS 构建或 H1 真机性能。PC 无线接口返回无对端状态。文本编辑、系统确认框等低频分支已提供兼容实现，但没有纳入上述键盘开局和存读档验收。

运行包仅复制不可变资源和原始配置，不复制本次生成的存档。打包以文件校验复用同一候选，不再重复游戏业务流程。

## 截图显示修复

同日用户指出聊天中的截图全黑。检查发现旧截图的 RGB 数据正常，但全部像素 Alpha 为 0：导出时将游戏的 `0x00RRGGBB` 像素错误标记为 ARGB。此前预览未识别这一透明度问题。

`src/main.c` 现使用 SDL 的 RGB888 格式导出不带透明通道的 24 位 BMP。定向导出检查通过，转换后的图片 Alpha 为 255；旧 PNG 只修正 Alpha，RGB 逐像素保持一致。证明记录为 `screenshot-alpha.json`，可见图片为 `pc-loaded.png` 和 `title-opaque.png`。

与已通过存读档验收的程序比较，最终程序 `.text` 长度一致，仅两个字节变化，对应截图像素格式常量。游戏逻辑、SDL 窗口显示和存档代码不变，因此复用存读档结果，只重验截图导出。`fingerprints.json` 同时记录已验收游戏候选及修复后的可执行文件指纹；后续验收驱动增加截图为 24 位 BMP 的检查。

## 地名提示文字颜色修复

用户随后指出“光明城”提示框仍是黑块。核对 V1.41 实现：GUI+8FC 调用 `0x800E9F7C` 写 HDC+0x14（背景色）；GUI+900 调用 `0x800E9FAC` 写 HDC+0x50（文字色）；GUI+910 分别读取这两个字段绘字。SDL 兼容层之前将两者接反，导致提示文字画成黑色。

现在按原接口恢复背景色和文字色。`mission_graphics_colors` 定向测试通过，覆盖前景/背景语义、两个画布的颜色独立、GUI+910/914 和原字库的三个汉字。Windows 原生窗口分别运行读档进地图及角色创建页，均无 FAULT；画面中“光明城”的 157 个字形像素为原程序设置的金黄色 RGB(252,249,21)，275 个背景像素为黑色，截图保持不透明。姓名字段也显示为原设文字色。

记录：`toast-check.json`、`toast-colors-test.log`、`toast-game.log`、`toast-character.log`；画面：`toast-fixed.png`、`character-colors.png`。这里只重验受影响的文字显示分支；指令翻译和存档序列化的既有结果继续复用。此前“仅两个字节变化”的说明仅适用于上一轮截图导出修复；本轮还修改了两个颜色服务的映射。
