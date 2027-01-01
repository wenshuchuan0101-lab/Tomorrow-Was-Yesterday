# Miel · 复拍说明

打开成片和源文件都不需要运行脚本。以下是复拍、编辑和复查的方法。使用 Blender 5.2.1 LTS 和 Cycles。下文命令在 Honey31 目录下运行，示例使用 PowerShell。

## 角色和镜头

- `Miel-Stride.blend` 保存角色、动作、毛发、皮肤修形、两台试镜以及原始姿势。场景 01 的 A 相机拍动作，D 相机拍尾巴。场景 02 的 B 相机用 75° 水平视野估算跟随距离。
- `Miel-Light.blend` 通过相对路径引用同目录的 `Miel-Stride.blend`。场景 03 的 L 相机围绕同一只狗连续移动。F 118 至 137 从追赶转入小跑，F 156 从身后看到脚垫和蓬松尾巴，F 205 后转头。镜头变速、路径、纸花布景都只存在于这条试拍中。
- 无需自动运行 Python。动作、形态键、驱动器和几何节点都保存在 Blender 内。机位随拍不需要 UE。角色在整段中的位移不会叠进动作库的 01 至 10。
- 工程内的 01 至 10、完整 00 试镜和 11 窗边试拍的时间单位均为每秒 30 帧。循环播放时跳过末尾与第一帧相同的重复姿势。试拍无声。

## 复拍一帧

```powershell
$blender = 'C:\Program Files\Blender Foundation\Blender 5.2\blender.exe'
& $blender -b --disable-autoexec .\Miel-Stride.blend --python-exit-code 3 --python .\Stride\Source\take.py -- cam=A frames=134 out=tmp/reviewA w=1920 h=1080 s=38 min=12 thresh=.02 shutter=.194 gpudenoise
& $blender -b --disable-autoexec .\Miel-Stride.blend --python-exit-code 3 --python .\Stride\Source\take.py -- desk frames=134 out=tmp/reviewB w=1920 h=1080 s=32 min=10 thresh=.02 shutter=.19 gpudenoise
& $blender -b --disable-autoexec .\Miel-Light.blend --python-exit-code 3 --python .\Stride\Source\take.py -- cam=L frames=156 out=tmp/reviewL w=1920 h=1080 s=60 min=18 thresh=.016 shutter=.21 gpudenoise
& $blender -b --disable-autoexec .\Miel-Light.blend --python-exit-code 3 --python .\Stride\Source\plume.py -- cam=L frames=156 out=tmp/reviewTail tight=1.04 stillstop=4.3 w=3840 h=2160 s=128 min=32 thresh=.0095 shutter=.027 compress=65
```

渲染脚本默认检测 OptiX。CPU 复拍时去掉 `gpudenoise` 并加 `cpu`。试拍文件会出现在 `Stride/tmp` 下相应的子目录。脚本只在当前进程调整相机和采样，退出时不会改写源文件。F 156 的 4K 静帧单独设置焦距与焦平面，动作和布景保持一致。

## 检查形变

`layers.py` 设定肩胛前送、前肢缓冲、屈膝、后蹬、小腿伸展以及腰背的拱起与舒展。左右肢单独控制，共 12 个形态键。数值按幼犬比例设计，只表示这只模型的修形程度。

`follow.py` 用蒙皮坐标架保持每束毛的朝向。`groom_lock.py` 记录每根躯干和腿部毛发所落的三角面及重心坐标，直接跟随变形后的皮肤。毛干的校正量沿长度衰减，末端保留原始弧度。更改 Coat 拓扑或三角面的顺序后需要重新绑定。仅调动作、灯光和材质时不需要重绑。

`surface_check.py` 将同一姿态中修形开启和关闭的结果配对，比较皮肤、毛根和趾尖。采样的修正前记录为 `Checks/before_main.json` 和 `Checks/before_light.json`。相同帧的修正后记录为 `sheet_main.json` 和 `sheet_light.json`。`check_pin.py` 对每个整数帧的全部躯干毛根复查，独立记录在 `root_main.json` 和 `root_light.json`。毛根按设计埋入皮肤约 1 毫米。`check_groom.py` 单独检查尾巴上的 27,446 根毛发。

```powershell
& $blender -b --disable-autoexec .\Miel-Stride.blend --python-exit-code 3 --python .\Stride\Source\verify.py -- full Reopen
& $blender -b --disable-autoexec .\Miel-Stride.blend --python-exit-code 3 --python .\Stride\Source\check_actions.py
& $blender -b --disable-autoexec .\Miel-Stride.blend --python-exit-code 3 --python .\Stride\Source\contact.py -- dense
& $blender -b --disable-autoexec .\Miel-Light.blend --python-exit-code 3 --python .\Stride\Source\check_light.py -- all
foreach ($scene in @('Miel-Stride.blend','Miel-Light.blend')) {
    & $blender -b --disable-autoexec $scene --python-exit-code 3 --python .\Stride\Source\check_pin.py
    & $blender -b --disable-autoexec $scene --python-exit-code 3 --python .\Stride\Source\check_groom.py -- full
    & $blender -b --disable-autoexec $scene --python-exit-code 3 --python .\Stride\Source\surface_check.py
}
```

这些复查写入 `Stride/tmp`。触地用实际爪垫的底部与试拍地面的距离判断。触地期间爪尖水平位移的数值只适用于录制的路径、采样间隔和场景比例。游戏内移动与碰撞仍待确认。

## 需要从造型源重建时

平时可直接改 .blend。以下脚本用于重建新的中间文件，建议使用不同的临时文件名以保留自己调过的版本。脚本读取 Honey31 下 `Source/Libs` 里的 Blender Python 依赖。初始曲面样本和动作缩略图分别留在 `tmp` 下的 .npz 和两个 icons 目录里。

1. 用 Blender 后台空场景执行 `Stride/Source/puppy.py -- name=edit rig fur motion shoot save cam=film f=134 density=1 skip`。
2. 载入 `Stride/tmp/edit.blend` 执行 `finish.py -- to=tmp/edit_pair.blend thumbs pair`。两个试镜共用角色和毛发。
3. 在后台用 `edit_pair.blend` 打开 `groom_lock.py -- save`。结果保存至 `Stride/tmp/refine/Miel-Stride.blend`。
4. 以后台空场景运行 `short.py -- refined final`。窗边试拍保存在同一 refine 目录并引用上一步的文件。
5. 用上面的命令打开这两个临时文件复查。角色库、姿态和窗口光照均可单独编辑。

## 预览文件

侧面和后视的逐帧查看使用 `library.py` 从保存的动作以每半帧一次的间隔渲染。实测投影和各肢触地状态由 `phasemap.py` 输出。侧视分区图是按修形范围着色的同一只模型。对照线两边来自同一帧的两次三维渲染。视频与图集均可离线播放。

`deliver.py` 读取 `Stride/tmp/refine` 下的最终原始帧。它只用于重新出片，完整的逐帧临时文件在核对成片后清理。播放器不读取这些临时文件。使用 Blender 自带的 Python、NumPy 和 PATH 中的 FFmpeg 与 FFprobe 复核当前交付物。

```powershell
$python = 'C:\Program Files\Blender Foundation\Blender 5.2\5.2\python\bin\python.exe'
& $python -B .\Stride\Source\check_media.py --legacy
```

## 两个角度的分区和对照

对第 01 和 02 个动作，使用 `library.py` 导出机位与采样。侧面用 `side phases`，背后用 `readback phases near`。相机方位约为 92° 和 −159°。侧视圆点取左侧形态键的代表顶点，后视圆点改取右侧顶点。UV 和骨架投影输出至 `Checks/phases1.json`、`Checks/rearview1.json` 及动作 02 的同名文件。每条四肢骨链的末端颜色取自对应爪垫的触地状态。

使用 `readback muscles all sub=2` 复拍后侧分区。这里仅在渲染进程隐藏躯干毛发，尾巴、头和耳朵继续保留。分区颜色根据模型自己的修形范围加权。圆点表示靠近镜头的形体位置，右侧读数是左右两边或腰背两种姿势的当前控制量，不代表生物学数据。在后视状态下选择肩、胸或腰背会切回侧面。

渲染时保留默认的逐帧重建。启用跨帧复用数据的旧测试中，窗边镜头的第 220 帧开始出现被毛颜色骤变。检查实际导出视频的方法如下。

```powershell
& $python -B .\Stride\Source\color_check.py final 210 262
```
