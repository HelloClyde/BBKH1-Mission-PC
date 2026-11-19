# 旧静态翻译对照后端

本目录仍维护 MIPS 寄存器和 PC 状态，仅用于对照；默认构建不包含它。

显式构建需配置 `-DH1_BUILD_LEGACY_MIPS=ON`，使用 Windows x64 GCC/SDL2，并通过 `tools/translate.py` 从本地原 BDA 重建 `generated/mission.bin`。旧的 4,544 组指令差分及旧版验收记录属于此后端，不代表默认原生 C 后端。

正常使用请按仓库 README 构建 `native/`。
