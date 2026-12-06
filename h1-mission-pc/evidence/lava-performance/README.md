# 末日熔岩性能验收数据

`baseline-30`／`candidate-30` 是 30 怪对照，`baseline`／`gpu-cache-1024` 是 50 怪压力对照。CSV 为原始采样，JSON 是当时运行生成的摘要，`*-metrics.log` 保留 GPU renderer、缓存计数和地图身份。`validation32*`／`validation64*` 是最终源码构建与 CTest 日志。

最终参数、源码 LF 指纹、程序哈希、统计边界和本地安装收据见 [验收索引](../../../docs/lava-performance-verification.json)。运行不改玩家存档，也没有提交私有存档。

`archived-benchmark-driver.py` 保存本机运行时的驱动原文及压力场景生成方法，供审计。它的 ROOT／REPO／GAME／SCENE 是当时工作目录，直接移到本目录运行需要先调整这些路径；`setup` 需要显式提供本机游戏和存档副本，不能在玩家运行目录中执行。已归档测试无需为文档、打包或展示再次运行。复测只针对相关源码、关键输入或环境发生变化的情况。
