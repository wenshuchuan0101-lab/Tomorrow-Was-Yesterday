# 实习生007 · Tomorrow Was Yesterday

一间办公室、一只微型机器人和一笔迟到的工资。妹妹循着姐姐留下的痕迹，穿过六段彼此相连的记忆。

## 游玩

**[在浏览器直接游玩](https://wenshuchuan0101-lab.github.io/Tomorrow-Was-Yesterday/)**　·　[直接进入第二章](https://wenshuchuan0101-lab.github.io/Tomorrow-Was-Yesterday/?chapter=2)　·　[Windows 版下载](https://github.com/wenshuchuan0101-lab/Tomorrow-Was-Yesterday/releases/latest/download/Intern007-Windows-x64.zip)

网页版在「章节回顾」里可任选六章。按 Esc 查看当前操作或暂停。主线与回顾存档分开保存在浏览器中。[网页源码、构建和更新说明](Web/README.md)

Windows 版完整解压后启动「实习生007.exe」。选择「开始游戏」进入主线，或打开「章节回顾」直接体验任意一章。选章试玩保留主线存档。

| 章节 | 场景 |
| --- | --- |
| 01　注意力争夺 | 一边应付工位上的文件，一边开着机器人找线索。 |
| 02　微缩办公室 · 追逐迟到的金币 | 和小金毛爬上书桌，穿过键盘和显示器，追回姐姐的工资。 |
| 03　图纸内外 | 姐妹从图纸两侧补全一条路。 |
| 04　言外之意 | 从不同角度看清老板的话。 |
| 05　最后的重量 | 在倾斜的城堡里，给回家的路加一点重量。 |
| 06　飞鸟 | 躲开注视，解开丝线，跑向窗口。 |

## 在 UE 5.9 打开

1. 安装 Git LFS，使用 Git 克隆仓库，在工程根目录运行 `git lfs pull`。GitHub 默认源码压缩包可能只包含大文件指针。
2. 使用 UE 5.9 和对应的 Windows C++ 工具链编译 TomorrowWasYesterdayEditor 目标。可选的 Tripo3DUEBridge 不影响游玩。
3. 打开 [TomorrowWasYesterday.uproject](<TomorrowWasYesterday 5.9/TomorrowWasYesterday.uproject>)，从主地图 `/Game/OfficePrototype/LV_OfficeDualPlay` 点击「播放」。独立章节场景在运行中搭建，单独打开地图文件只会看到容器。

## 源文件

- [关卡、镜头与交互](<TomorrowWasYesterday 5.9/Source/TomorrowWasYesterday>) 和 [运行时资源](<TomorrowWasYesterday 5.9/Content/NightShift>)
- [第二章概念设计](ArtSource/NightShift/LateCoin/Concept/Design.md) 和 [模型、材质、文档和音效](ArtSource/NightShift/LateCoin)
- [幼犬 Miel 的 Blender 原稿与动作研究](ArtSource/NightShift/Honey31/Stride/Source/BUILD.md)。在 Honey31 目录打开「看跑姿.html」或「看小狗.html」。这套毛发和跑姿保留为独立源稿，UE 中仍使用原有搭档。
- [早期办公室原型说明](Docs/组长与表里世界.md) 供查阅早期交互，现行玩法以上述六章和游戏内界面为准。

开发机配置、个人存档、构建缓存和试拍逐帧文件不在仓库内。
