# 漏项补全母版

本目录暂存本轮已经验收的 170 张阴影／遮罩、668 张静态素材及 12 组动画。每个编号目录包含可编辑 PNG 与 `resource.json`；实际 SeedVR／BiRefNet 作业在 `jobs/`，对照检查图与逐资源接受记录在 `review/`。`progress.json` 记录当前范围及哈希。

75 组动画仍在生成和检查，完整 `../profile.json` 暂不切换。模型生成完成与美术验收分别记录，不能将工作目录中的任意候选加入 profile。

新透明通道来自超分后的 RGB，未套回旧 alpha。所有原逻辑图格、坐标和锚点保持一致。普通离线打包及本轮工具说明见 [asset-omission-completion.md](../../../docs/asset-omission-completion.md)。
