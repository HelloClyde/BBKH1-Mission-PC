> 历史记录：以下仅适用于 legacy 静态 MIPS 翻译后端。默认原生 C 后端见 [native-c.md](native-c.md)。

# 独立仓库验证

目标：将已经验证的 PC 版本整理为独立的私有源码快照。项目是 PC/SDL 构建，没有 BDA 产物或 SDK 子模块。

游戏及 SDL 平台 C 源码保持与此前 Windows 验收版本一致。仅调整构建工具查找、打包路径及文档，使之不依赖开发机用户名、其他项目目录或硬编码的工具安装位置。原 BDA、固件、字体、游戏资源与存档均不进入 Git。

已保留此前验收结果：原生窗口、开局、剧情、光明城移动、保存/重启读档、4,544 组指令对照、截图格式修复和地名提示色修复。摘要见 `h1-mission-pc/evidence/`；图片见 `docs/screenshots/`。

2026-11-19 从暂存区用 `git checkout-index --all` 物化单独的干净目录，按 README 重建初始化镜像并执行构建。原 BDA 和准备好的资源通过命令参数从目录外提供，未收录进检出或 Git。

```sh
python h1-mission-pc/tools/translate.py "/path/to/使命.bda"
python h1-mission-pc/tools/build.py --data "/path/to/prepared-data" --build build \
  --cc "/path/to/gcc.exe" --cmake "/path/to/cmake.exe" --sdl2-dir "/path/to/SDL2/cmake/package"
cmake --build build --target h1_mission_graphics_probe
ctest --test-dir build -R '^mission_graphics_colors$' --output-on-failure
```

结果：Windows x64、GCC 16.1.0、SDL2 2.32.10、CMake/Ninja Release 编译通过，图形回归 1/1 通过。136 份游戏、生成代码及运行时 C/头文件与此前验收候选一致（只归一化换行）。重建程序 `.text` 与此前验收候选逐字节一致，故复用已有运行行为验证，不为仓库整理重复执行存读档业务矩阵。

代码段 SHA-256 为 `aa06c01aaf87cf1ca59db52b4086e55b9a8e1cde3624a92855a9724720a911f1`，初始化镜像 SHA-256 为 `6b80b93f3b3d2352accc46a9f2d593c7b707690717bd15c4b4cde2d2608f9cc9`。机器可读摘要见 [repository-validation.json](repository-validation.json)。镜像仍被 Git 排除。

没有配置或声称已通过 GitHub Actions，没有创建 tag 或 Release。仓库初始推送范围仅为私有源码快照。
