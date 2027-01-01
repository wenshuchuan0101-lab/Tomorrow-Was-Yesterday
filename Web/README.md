# 实习生007 · 网页版

[直接游玩](https://wenshuchuan0101-lab.github.io/Tomorrow-Was-Yesterday/)　·　[直接进入第二章](https://wenshuchuan0101-lab.github.io/Tomorrow-Was-Yesterday/?chapter=2)　·　[下载 Windows 版](https://github.com/wenshuchuan0101-lab/Tomorrow-Was-Yesterday/releases/latest/download/Intern007-Windows-x64.zip)

建议使用支持 WebGL 2 和 WebAssembly 的新版桌面浏览器，打开硬件加速。主菜单有完整故事和六章回顾。触屏设备建议横屏使用，左侧摇杆移动，右侧 ↑ 跳跃。点击右上角的暂停按钮可以查看本章操作。网址末尾的 `?chapter=1` 到 `?chapter=6` 可以直达各章。浏览器按需加载当前场景。主线和最近一次选章试玩分开自动保存，只在同一设备、同一浏览器、同一站点下有效。清除网站数据会丢失进度。

| 操作 | 按键 |
| --- | --- |
| 移动 | WASD。第一章用 A、D 让机器人转向 |
| 交互、确认、翻页 | E 或点击交互标记。日记可以向左拖动 |
| 盖章 | 点击左上角工作区或按 J |
| 跳跃 | 空格 |
| 调整镜头 | 按住左键拖动 |
| 提示 | Q |
| 返回检查点 | R |
| 暂停、操作说明、选章 | Esc 或 P |
| 全屏 | F |

## 版本对应

- `scripts/wasm.mjs` 读取同仓库 UE 5.9 的 Shift 系列 C++，将六章的场景构造、人物移动、机关逻辑、镜头、日记和终幕编译到 WebAssembly。适配层在 `bridge/`。如果原生接口或状态布局变化，请先核对适配器和存档格式。
- `game/` 管理浏览器输入、菜单、自动保存、Web Audio 和 WebGL 2 绘制。`scripts/shaders.mjs` 转译项目的手绘材质函数。浏览器使用简化光影、碰撞、角色细节和入职交互，完整 UE 画面以 Windows 版为准。
- `baked/` 保存从原关卡和入职序列读取的办公室几何和动作轨迹，以及网页实机选章缩略图。更改办公室和序列时才需重新导出。`ArtSource` 提供角色、动作、音效和纸面原稿。
- `dist/` 为可直接静态托管的成品。使用相对路径，资源名带内容摘要。页面使用独立的 `gh-pages` 分支，避免静态资源被替换为 Git LFS 指针。仓库名、GitHub Pages 来源和账户名不变时，重复发布使用同一个地址。

## 本地运行

如果只想预览已提交的版本，在 Web 目录运行 `node scripts/serve.mjs`，打开 [本机预览](http://127.0.0.1:4173/Tomorrow-Was-Yesterday/)。不要双击 HTML 文件。

从源码重建时，需要节点环境 Node.js 22 或更高版本、Git LFS、Zig 0.14.1、Blender 5.2 和带 libwebp、libmp3lame 的 FFmpeg。非标准安装可指定环境变量 `ZIG`、`BLENDER`、`FFMPEG`。执行下面的命令时位于仓库根目录。

```sh
git lfs pull
cd Web
npm ci
npm run build
npm test
npm run preview
```

预览服务保持运行时，在 Web 目录另开终端执行 `npm run test:browser`。它用独立的无头浏览器测试菜单、序章、六章入口、存档和直达链接。可用 `CHROME` 指定本机 Chromium 或 Edge 可执行文件路径。测试截图写到不提交的 `test-output/`。若只修改浏览器界面，且本机已做过完整构建，可运行 `node scripts/build.mjs --cached`。改动原生代码、角色或素材后使用完整构建。

### 通关和恢复测试

在预览服务运行时，以下命令会打开独立的无头浏览器。不会使用你的日常浏览器存档。

| 命令 | 检查范围 |
| --- | --- |
| `npm run test:story` | 用键盘和鼠标从主菜单经过序章、六章和结局，确认通关记录并返回菜单 |
| `npm run test:story -- --retry --resume` | 让工作区消失、从桌面掉下、手动返回检查点、被监视发现，在 14 处保存并重新进入后继续通关 |
| `npm run test:story -- --touch` | 用 Chromium 的横屏触控模拟，覆盖摇杆和按键同时操作、屏幕文档点击、图纸拖放和翻页 |
| `npm run test:recovery` | 在本机模拟文件中途截断和浏览器缓存旧版入口，检查自动重试、手动重连与原网址保留 |

通关测试用发布包的 WebAssembly 生成按键路线，再用浏览器输入事件重放。测试控制渲染时钟，方便在不同速度的机器上重现同样的操作。它不写入人物位置或通关标记，不能用来测量实际游玩时长或设备帧率。设置环境变量 `GAME` 为上方的公开地址，可以对已发布版本执行 `test:browser` 和 `test:story`。网络故障模拟仅允许使用本机预览。

## 在原链接更新

完成构建和测试后，从 Web 目录执行。先检查待提交的文件，如有相关的 UE 源文件和美术资产改动，逐项加入同一次提交。

```sh
git add -- .
git diff --cached --stat
git commit -m "更新实习生007网页版" -- .
git push origin main
npm run publish:pages
```

发布命令检查主分支同步状态和成品文件，再把当前提交的 `Web/dist` 添加为发布分支的新版本。它使用 Git 的现有登录凭据。首次启用 GitHub Pages 时，在仓库 Pages 设置中选择 `gh-pages` 分支根目录。网站部署完成后，执行 `npm run test:live` 核验网页及所有资源的 SHA-256。发布后沿用原网址和选章参数。已打开的标签页可以刷新后使用新内容。如果网页缓存了旧版入口，页面会在启动时检查资源版本。只上传 UE 文件不会重新构建网页版。

## 重新读取办公室

仓库已包含可用数据。要同步新的静态摆放和镜头，在 UE 5.9 启用 PythonScriptPlugin，用对应项目的 UnrealEditor-Cmd 依次运行 `-run=pythonscript` 及 `-script=<绝对脚本路径>`。两个脚本不保存原地图。将环境变量 `INTERN_EXPORT` 分别设为临时目录中的 `office-stage.json` 和 `opening-stage.json`。

| UE 脚本 | 在 Web 目录打包 |
| --- | --- |
| `scripts/office-export.py` | `node scripts/pack-office.mjs <office-stage.json 的路径>`。同目录需保留导出的 .geo |
| `scripts/opening-export.py` | `node scripts/pack-opening.mjs <opening-stage.json 的路径>` |

更新后检查会议室工牌、门轴、工位及机器人的实机位置，并重新构建。
