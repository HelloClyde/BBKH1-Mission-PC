# 角色动作中间帧母版

此目录保存 RIFE 4 倍插帧后经 SAM 3.1 视频抠图、透明边缘细化和筛查的 PNG。原关键帧仍在 `../mission-hd-scene/`，不重复覆盖。

`profile.json` 记录每条接受的原姿势对、三个中间 PNG、哈希、逻辑尺寸、锚点、物理画布和实际任务来源。`pending` 必须为空才能称为全部角色处理完毕；被隔离的间隔列于每个角色的 `rejected` 中，运行时保留原姿势。

[播放与编辑回包说明](../../docs/actor-animation-runtime.md)。
