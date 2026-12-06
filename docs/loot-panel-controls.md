# 右下角物品整理列表

修正的是右下角小列表底部的「拾取／丢弃／返回」。旧贴图的文字范围低于原生按钮，生成的底板也超出按钮矩形，按下时会露出错位残影。资源12的三个底板和资源13的三个按下图块现按原生24×13矩形统一，文字留出内边距；列表、外框和透明度保留。未重绘背包窗口。

| 操作 | 默认键盘 | 手柄 |
| --- | --- | --- |
| 打开／返回整理列表 | Z | 右摇杆向下推一次，回中后可再次切换 |
| 选择物品 | ↑／↓ | 十字键／左摇杆上下 |
| 拾取 | Enter | A／PlayStation × |
| 丢弃 | Delete，或列表内的 A | X／PlayStation □ |
| 返回 | Esc | B／PlayStation ○ |
| 上／下滚动 | PageUp／PageDown | LB／RB |

字母快捷键以原版默认控制配置为准。拾取和丢弃执行原版业务流程，保留剧情道具的丢弃限制。

使用同一Windows x86_64候选程序，在2560×1440实际SDL渲染中核对普通及三个按下状态。操作检查使用独立合成存档，通过游戏实际输入和保存，再解码保存结果；不修改玩家存档。虚拟手柄检查覆盖右摇杆下推、保持、回中与再次触发；尚未进行实体手柄人工验收。完整结果见[验收记录](loot-panel-verification.json)。

![同一测试场景的修正前后](screenshots/loot-panel-alignment-20261206.png)

母版与来源：`assets/mission-hd-scene/loot-label-alignment-20261206/`。重建命令（需Pillow、NumPy及现有UI模块的OpenCV依赖）：

```powershell
python h1-mission-pc/tools/repair_loot_labels.py --base assets/mission-hd-scene --out build/loot-labels
```

重建只读取保存的SeedVR母版，确定性修正原生按钮底板和已有字体，不运行模型、不修改原始素材；成品两图按UI无损压缩。

本地2K版已安装同一候选程序和两张无损贴图，旧文件已备份，玩家存档和配置保持不变。[跨平台CI](https://github.com/HelloClyde/BBKH1-Mission-PC/actions/runs/47598835550)通过Linux x64、macOS x86_64／arm64及Android ARM64模拟器检查。
