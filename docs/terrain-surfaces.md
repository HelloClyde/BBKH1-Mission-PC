# 连续地表与草地细节

本文记录此前的运行期平滑及草纹细节方案。光明城随后改为[实际地图拼接后 SeedVR、重叠融合再按世界坐标拆分](world-ground.md)，直接读取完整恢复的 RGB；已确认水面及其他地图仍保留本文路径作为回退。

用户反馈的截图中，草地有大块菱形色差、斜向细线和模糊纹理。逐块超分后的 RGB 不能在任意邻居间自然衔接，原来的微细节融合又削弱了草地。原 alpha／采样覆盖审查在三种分辨率、四个镜头相位下未发现漏画孔洞，因此仅扩大透明边缘不能解决色块。

`platform/terrain.[ch]` 现在按实际地图与世界坐标连续合成地表。原地表图集不改文件：草地低频颜色做带权邻域融合，跨菱形边界做窄带过渡；保留石路原有结构及细节，降低旧边界附近的不连续高频。源材质、地图格与碰撞逻辑仍来自原游戏，建筑、人物、阴影和 UI 继续使用原遮挡顺序。

草地另使用真实 SeedVR 上下文恢复的高频亮度。接受作业 `8ea8e176-b73a-4319-ab6a-abaa192f5ea7` 将原 360×192 地图区域恢复为 1920×1024；记录在 `assets/mission-hd-scene/ground-detail/job/`。模型为既有 SeedVR2 7B INT8、Euler 单步、CFG 1、Lab 校色，实际采样参数以保存的工作流为准。没有重新生成 450 张母版，也没有使用 imagegen。石路 SeedVR 试样因涂抹感被拒绝，未混入当前素材。

从该草地图提取 sigma=3、幅度 ±24 的亮度高频，排除输入中已有的地块网格印痕，保存为可编辑的 16 位 PNG。镜像采样固定在世界坐标，不随镜头随机漂移。草地颜色权重限制作用区域，不把这份草纹覆盖到灰色石材或水面；材质不能创造新的道路、草丛或改变地图布局。颜色分类仍是启发式方法，其他地区须结合实际画面继续检查。

原生程序按 128×64 逻辑单位、6 倍密度缓存局部地表，含边界保护像素；LRU 分块上限 64 MiB，另有当前源图集、材质及工作缓冲。四个 SDL 工作线程预取邻块，所有缓存插入和回收在主线程进行；切换地图或修改图格时等待任务并使缓存失效。线程持有独立地图快照及只读素材，不直接读取正在修改的游戏数组。首次进入预热缓存，普通移动复用已有分块。缺少可选材质、非 64×32 菱形地表、图集形状不兼容或资源超限时沿用原地表绘制。

## 编辑和复现

正常构建／回包只需要既有 Python 和 Pillow，不运行模型：

```powershell
python h1-mission-pc/tools/asset_tool.py pack --assets assets/mission `
  --profile assets/mission-hd-scene/profile.json --out build/scene-data
```

额外生成 `build/scene-data/terrain/grass-detail.h1td`，约 4 MB；运行游戏无需 Python。使用原画质 profile 回包时会移除这一个受工具管理的旧材质文件，避免误用高清地表。不会移除存档或其他文件。

如需从已记录的 RGB 重新提取细节，使用离线 NumPy/OpenCV 依赖：

```powershell
python h1-mission-pc/tools/prepare_ground_detail.py `
  --job assets/mission-hd-scene/ground-detail/job --world-origin 2048 64 `
  --out build/ground-detail --pack build/material-runtime
```

重新推理原地图上下文时，运行 `try_ground_context_seedvr.py --base assets/mission-hd-scene --out build/ground-review --comfy-input E:/ComfyUI/input`，再从输出的 `terrain-jobs/context-028` 提取；默认仅重做接受的草地上下文。作业 ID 先落盘，输出校验 SHA 后可复用；模型权重不进 Git。

## 验证与边界

原生 C 的 12 项 CTest 通过。新增地表检查覆盖两种画布、接缝／覆盖率、非零细节材质下的滚动像素稳定性、缓存回收再访问、图格修改、负坐标、不适用图集回退及线程释放。另有 5 项细节材质测试、20 项素材打包测试通过；源码检查为 56 个业务／数学模块、783 个带注释函数。

实际 Windows SDL 的草地、石路、四方向行走、书页叠加四项均通过，画布为 2560×1440；行走包含 83 个不同相机位置和四方向真实输入。截图已检查，无待加载或越界位图，人物、建筑及书页正常叠加。早期自动脚本受窗口失焦影响而停留在读档页，未计为通过；脚本输入现显式包含目标窗口焦点事件，普通交互的失焦处理保持原行为。

本机该轮四方向行走，缓存命中的地表绘制中位数 2.55 毫秒、95 分位约 3.18 毫秒；首次缓存预热约 0.58～0.72 秒。这里只计地表绘制，不代表整帧耗时。该路线未出现同步缺块，其他长距离路线仍可能等待新块，不能据此承诺所有场景无停顿。64 MiB 上限按实际记录检查通过。

相关 10 张地表图集已离线通过几何兼容检查，实际游戏验收限定于上述光明城场景，其他地图未逐一实玩。原始资源、446 张 H1TX、450 张静态地表母版、树木、水面、菜单和上轮修正的两页书均保持不变。本次运行目录仅更新程序和新增草地材质，并保留用户存档及配置。详情见 `h1-mission-pc/evidence/terrain-surface-validation.json`。

![同位置更新前](screenshots/terrain-grass-before.jpg)
![实际草地更新后](screenshots/terrain-grass-after.jpg)
![实际石路](screenshots/terrain-road-after.jpg)
![移动后场景](screenshots/terrain-walk-after.jpg)
