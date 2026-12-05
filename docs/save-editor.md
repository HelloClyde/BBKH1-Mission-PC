# 独立存档修改器

本地桌面工具，不需要运行游戏、ComfyUI 或联网。Windows 目录版无需安装 Python；源码可在带 Tk 的桌面 Python 中运行。请完整解压文件夹并保留 `_internal`，然后运行其中的 `H1-Mission-Save-Editor.exe`，不要只复制 EXE。

## 使用

1. 退出游戏，打开「使命存档修改器」，选择游戏 `data/` 下的 `lyxz1.lysav` 等文件。
2. 在「角色属性」里修改金币、体格、敏捷、体质、基础灵气、基础技能及可分配点数，也可补满生命与能量。
   需要满级时，点击角色选择栏右侧的「一键满级（99级）」，再保存。
3. 在「武器与背包」按名称搜索原版物品，选择数量并「放入背包」。支持 163 种原版物品，包括 41 种武器、护甲、饰品、药水和宝石。
4. 点击「保存并备份」，重新进入游戏读取该存档。新增武器和护甲在游戏背包中正常装备。

每次覆盖保存都在同目录创建带时间戳的 `.bak` 原档，写入完成后才替换目标文件；也可以「另存为」保留现有存档。游戏或其他工具改过原文件时，修改器会要求重新打开，避免覆盖新进度。恢复时可打开 `.bak`，再另存为原来的 `lyxz1.lysav` 等文件名。

## 属性与装备

五项基础属性与金币是持久编辑。攻防、命中和生命上限等战斗数值会由游戏在换装或升级时重新计算，界面已标注；需要长期提升时优先改基础属性。任务、地图及剧情进度保留原样。

「一键满级」将当前选中的已有角色升至原版上限 **99 级**，同步原脚本的累计经验阈值、有效的经验条差值，并清零本级经验。按原版每级发 5 属性点（可存上限 99），每升到偶数级发 1 修炼点；保留已有点数，99 级时重复点击不会重复发奖。命中与生命／灵气／技能值上限增加相应的等级成长，并补满当前资源；既有装备及自定义数值的额外加成保留。基础属性点需要自行分配、技能仍需在游戏中修炼。按钮只改变内存，点击「保存并备份」才写入存档。

「当前装备」用于查看原有装备。修改器不直接篡改已装备编号，因为装备还有攻击动作和属性缓存；物品加入背包后通过原游戏装备，动作、加成和数量会一起更新。原有随机装备保持原编号和记录，不能凭空生成随机词条或绕过装备等级要求。

![测试存档在实际游戏中的基础属性](screenshots/save-editor-game.jpg)

## 格式与边界

保留原 `.lysav` 编码和记录布局，只修改已确认的角色属性及背包字节，其他区段逐字节保留。当前 `VERSION-2.0` 已完成真实游戏读入、装备、保存及再次读取；`VERSION-1.0` 只做了头部保留和离线往返检查，H1 真机双向互读尚未验收。Android 存档可复制到电脑编辑，再放回对应存档目录；本工具不是 Android 原生应用。

基础属性范围 0～999、可分配属性点 0～99、修炼点 0～32767、物品数量 1～32767，其他数值在界面保存时校验。不会自动激活不存在的同伴，也不编辑坐标或传送到未验证位置。

攻击各项限制为 0～16000，生命／灵气／技能资源及防御上限为 30000，给暴击与装备叠加留出空间。旧版写入的过高值在打开时会提示；点击「修复战斗溢出数值」会限制过高的战斗缓存并保证当前资源不超过上限，仍需「保存并备份」才写入。修复不改等级、金币、武器或剧情。

## 源码与打包

```sh
python h1-mission-pc/tools/save_editor.py
```

`save_editor/model.py` 处理存档与备份，`catalog.py` 读取物品目录，`app.py` 提供 Tk 界面。目录可从仓库原始记录重建：

```sh
python h1-mission-pc/tools/build_save_editor_catalog.py
python -m unittest discover -s h1-mission-pc/tests -p "test_save_editor*.py" -v
```

Windows 打包建议使用官方 Python 3.12。目录版将组件放在程序旁，避免本机临时目录组件访问异常，并缩短启动准备过程：

```sh
python -m pip install -r requirements-save-editor.txt
python h1-mission-pc/tools/bundle_save_editor.py --out build/save-editor-dist --work build/save-editor-package
python h1-mission-pc/tools/verify_save_editor_bundle.py --exe build/save-editor-dist/H1-Mission-Save-Editor/H1-Mission-Save-Editor.exe --out build/save-editor-startup.json
```

也可手动运行 `Save editor checks` 工作流并勾选 `package_windows`，通过后安装包 Artifact 保留一天。普通 push 只检查，不保存二进制附件。

满级版 [Windows／macOS／Linux 源码检查](https://github.com/HelloClyde/BBKH1-Mission-PC/actions/runs/47536763587)已通过。Windows 完整目录约 27 MiB，成品在本机安装目录移除 Python／Tcl 环境变量后成功启动，确认已包含满级按钮，全部组件与本次构建的 SHA256 清单一致。

初版验收见[验收清单](save-editor-verification.json)。[满级更新验收](save-editor-maxlevel-verification.json)包含 18 项存档／备份检查、6 项实际 Tk 控件命令检查、与原 C 实现逐字节核对全部 256 个编码值及 32 个字段偏移，以及真实游戏满级读档、装备、保存和再次读取。桌面自动截图工具因 `failed to write kernel assets / os error 3` 无法启动，本轮没有把修改器窗口的视觉截图验收计为通过；游戏内截图来自实际 SDL 渲染。
