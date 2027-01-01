# 金毛幼犬的 Blender 源文件

打开上一级目录的 `Miel.blend` 即可编辑、切换动作及按 F12 渲染。无须运行此目录的代码、安装插件或联网。渲染工作区中内嵌的 PNG 是双姿态参考成片。两套姿势另存为可编辑的 Pose 动作。

## 场景与尺寸

Blender 5.2.1 LTS，Windows x64，Cycles，30 fps。小狗朝 +X，Z 向上。造型与动作脚本中的输入为第二关的场景厘米，在生成 Blender 数据时乘 0.01 转为米。尺寸对应游戏中的微缩角色比例。

场景 01 提供表演和尾部特写机位。场景 02 是按游戏视野和相机臂长搭建的独立试色台。共享小狗及键帽。两段视频按相同的帧号对照。跟随视图使用替代玩家的跟随点，不能据此判断游戏里的遮挡与触发时机。

* `form.py`、`studio.py`、`paint.py` 和 `details.py` 负责形体、色彩、五官、爪垫及项圈。
* `bind.py`、`action.py` 和 `motion.py` 定义骨架、蒙皮、足部求解与动画。移动轨迹仅随 00 试镜保存。十条单项动作的 Root 保持原位。
* `groom.py` 和 `follow.py` 负责毛流、分缕和毛根随动。尾巴的额外动态由末节骨骼上的两个自定义属性驱动。毛发保留为 Blender Curves。
* `director.py`、`desk.py`、`review.py` 和 `finish.py` 负责机位、布光、键帽、预览精度和界面。
* `portrait.py` 是双姿态同场拍照用的独立布光，两次定姿来自同一只小狗。重做此构图时再运行它。
* `library.py` 从单项动作渲染独立样片。跳跃移动、船身起伏及键帽回弹由试拍布景单独驱动，退出该过程不会回写到源文件。

## 单独复查现有文件

在 Honey31 目录打开 PowerShell。命令在独立 Blender 进程运行。检查记录写入 `tmp`。本次结果在 `Source/Checks`。

```powershell
$b = 'C:/Program Files/Blender Foundation/Blender 5.2/blender.exe'
New-Item -ItemType Directory -Path './tmp' -Force | Out-Null
& $b -b --disable-autoexec ./Miel.blend --python-exit-code 3 --python ./Source/verify.py -- full StudioCheck
& $b -b --disable-autoexec ./Miel.blend --python-exit-code 3 --python ./Source/check_actions.py
& $b -b --disable-autoexec ./Miel.blend --python-exit-code 3 --python ./Source/check_groom.py -- full
```

检查记录中 `toeSlip_max_mm` 为脚垫贴近地面时相邻两帧的水平位移。帧内压入量约 0.1 毫米，用于软爪接触。镜头边界取样包括尾毛。第 137 帧下沿约剩 6.10% 画高，略低于检查线 0.061，角色没有出画。

尾巴检查逐帧比较全部曲线的首末端与变形后的局部坐标，另外在 14 个关键姿态抽样检测毛根与皮肤的位置。检查文件为 `tailcheck.json`。长度和摆幅采用当前场景单位。

## 选帧重渲染

下面只重渲染几个样本。输出目录已有的图片会被跳过。可另指定空目录。完整试镜及跟随距离用 `frames=1-354`，尾部特写用 `frames=1-180`。单项动作用 `act=1` 至 `act=10`，把 `best` 换为 `all` 即可输出该项全片。逐帧文件比较大，无须全部保留。无 OptiX 的机器可将 `gpudenoise` 改为 `cpu`。

```powershell
& $b -b --disable-autoexec ./Miel.blend --python-exit-code 3 --python ./Source/take.py -- out=tmp/testA frames=1,134,215,288 cam=A s=38 min=12 thresh=.02 shutter=.194 gpudenoise
& $b -b --disable-autoexec ./Miel.blend --python-exit-code 3 --python ./Source/take.py -- out=tmp/testB frames=134,215 desk s=32 min=10 thresh=.02 shutter=.19 gpudenoise
& $b -b --disable-autoexec ./Miel.blend --python-exit-code 3 --python ./Source/take.py -- out=tmp/testD frames=1,36,99,169 cam=D sub=2 s=32 min=11 thresh=.019 shutter=.112 gpudenoise
& $b -b --disable-autoexec ./Miel.blend --python-exit-code 3 --python ./Source/library.py -- out=tmp/checkClip act=10 best w=1440 h=810 s=32 min=10 thresh=.019 shutter=.16 gpudenoise
```

如要单独更新库中的成片，可将单项渲染的 `out` 设为 `tmp/bank`，使用 `all`。确认渲染完成后，用 Python 执行 `Source/encode_actions.py 5` 可编码并复查编号 05 的视频。该步骤使用本机 FFmpeg 和 FFprobe，只会新增缺失的视频。已有文件会直接与对应的渲染序列作对比。核对结果写入 `Source/Checks/action_video.json`。

## 从头重建

以下步骤只供需要修改程序化造型的美术人员。新建独立 Blender 进程并从出厂空场景开始，勿在已打开的个人场景中运行初始化模块。`Source/Libs` 中保留了本机 Blender Python 3.13 重建网格所需的依赖，版本列于 `requirements.txt`。改动形体时可先运行 `form.py -- all` 重算几何。

```powershell
& $b -b --factory-startup --python-exit-code 3 --python ./Source/puppy.py -- rig fur motion shoot save name=rebuild cam=film f=134 density=1 skip
& $b -b --disable-autoexec ./tmp/rebuild.blend --python-exit-code 3 --python ./Source/finish.py -- to=tmp/layout.blend pair
& $b -b --disable-autoexec ./tmp/layout.blend --python-exit-code 3 --python ./Source/stills.py -- out=tmp/icons w=976 h=800 s=26 min=10 gpudenoise update frames=0-12 shutter=0
& $b -b --disable-autoexec ./tmp/rebuild.blend --python-exit-code 3 --python ./Source/finish.py -- to=Miel-rebuild.blend thumbs pair
```

重建默认沿用 `Source/poses.json` 及 `Render/Miel-Pair.png`。以下命令可在临时目录重新生成姿态数据，并将双姿态图片另存到 `Tests`。核对后再决定是否更新这两份参考。

```powershell
& $b -b --factory-startup --python-exit-code 3 --python ./Source/puppy.py -- rig fur pair shots=pair test=9 n=rebuild w=3200 h=1800 s=96 density=1 archive
```
