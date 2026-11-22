# RIFE → SAM 动作链示例

`input/hero-walk-rgb.png` 是男主方向 6 的行走 RGB APNG，末帧接回首帧；`hero-walk-first-mask.png` 是同画布首帧完整高清 alpha。

[原生工作流](../../../workflows/mission-rife-sam31-actor.json) 和 [实际游戏接入说明](../../../docs/actor-animation-runtime.md)。示例不需要自定义节点。工作流执行模型链，普通游戏包另经过边缘细化、坏相位筛查和稳定的原逻辑索引映射。
