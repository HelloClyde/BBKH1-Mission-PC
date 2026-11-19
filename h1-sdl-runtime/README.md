# H1 SDL2 PC 平台层

为 C 应用保留 480×272 RGB565 兼容接口，并提供独立尺寸的 RGB888 画布呈现、可配置 SDL 窗口、H1 键码、单调计时、基础 PCM 队列和文件读写。示例图案和测试声音由 C 生成。

- `include/h1_pc.h`：公开 C API。
- `src/`：平台实现；`examples/demo.c`：原创交互示例。
- `tests/runtime_probe.c`：显示、事件、声音、计时和文件测试。

构建入口及实际验证环境见 [仓库 README](../README.md)。本库被游戏目录的 CMake 作为同一提交内的依赖编译，无需另行下载 SDK。RGB565 和 H1 V1.41 键码约定参考 H1 SDK 的研究资料；源码来源和许可范围见 [DATA_NOTICE.md](../DATA_NOTICE.md)。

`h1_pc_open_window` 指定窗口大小，`h1_pc_present_rgb` 直接呈现实际分辨率画布，并将 SDL 视口坐标设为该画布尺寸。使命前端再统一映射到游戏坐标。
