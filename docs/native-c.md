# 默认原生 C 后端

旧版把每条指令机械改写成 C，仍维护 `r[32]`、HI/LO、虚拟 RAM 和 PC；称其为完整 C 源码移植不准确。该版现位于 `h1-mission-pc/legacy/`，只有显式设置 `-DH1_BUILD_LEGACY_MIPS=ON` 才参与构建。

默认入口为 `h1-mission-pc/native/main.c`，直接调用 `game_entry()`，再调用游戏初始化、标题、会话、资源及地图函数。原指令跳转已恢复为函数调用和 C 控制流。接口通过带参数的 C 函数指针调用 SDL 服务，不再从 CPU 寄存器或模拟栈取参数。产物不包含指令分派器，不读取 `mission.bin`，也不运行 H1 固件。

目前保留原游戏数据布局：用 Windows 32 位大地址进程映射数据与 BSS，用原生指针和 malloc 管理资源。映射区为可读写数据，没有执行权限；初始化 C 数组只保留原 `.text` 之后的数据。恢复的局部输出结构保持连续布局，解决了固件 API 写入多字段输出时覆盖独立 C 局部变量的问题。双字返回值按 C 的 64 位 ABI 传递，并以 612 组单/双精度算术对照宿主结果。

`native/recovered/` 仍有地址命名和数据别名。入口、会话、标题、地图同步、资源加载/绘制及音频等已命名，其他名称需要结合行为继续整理。保留这些数据兼容层不等于运行原指令；但也不能把恢复结果称为原作者的可读源工程。

离线恢复工具在 `tools/`，不参与正常构建。`RefineNativeRecovery.java` 修正重复函数边界、双字返回与菜单分支。窗口函数 `0x83c080e4` 的第二个点击分支表触发 Ghidra 原生反编译进程崩溃；该函数使用 `tools/recovery-overrides/` 中保存的 C 修正，按原八项表中的六个坐标分支直接生成点击事件，未写占位成功返回或回退指令执行。原始分析日志只作本地证据，不把反编译器失败说成通过。

验收命令：

```powershell
cmake --build build --target h1_mission_graphics_probe h1_native_arithmetic h1_sdl_probe
ctest --test-dir build --output-on-failure
python h1-mission-pc/tools/verify_native.py --build build --run-dir build/acceptance-native --desktop
```

验收目录必须全新，避免覆盖已有存档。验证器通过真实 SDL 事件执行标题、角色创建、移动保存、重启读档和设置；检查保存坐标与加载坐标、文件签名、音频输出及截图中的文字颜色。不可变资源可硬链接复用，配置和存档隔离。

本次候选的结果与指纹保存在 `h1-mission-pc/evidence/native-acceptance.json`、`native-checks.txt` 和 `native-build.json`。旧 `verification.md` 与 `docs/repository-validation.md` 属于旧静态翻译后端，不能作为新版验收证据。

当前已知边界：固定的 Windows 32 位数据 ABI；仍有恢复命名及未人工整理的函数；全部剧情、战斗、物品、地图尚未逐项验证；无线联机未实现。没有创建 tag、Release 或声称 CI/H1 真机验证通过。
