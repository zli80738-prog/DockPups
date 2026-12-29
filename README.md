# DockPups 2.0 · 实拍幼犬桌宠

**[下载 macOS 版](https://github.com/zli80738-prog/DockPups/releases/download/v2.0.0/DockPups-2.0-macOS.zip)　·　[下载 Windows 版](https://github.com/zli80738-prog/DockPups/releases/download/v2.0.0/DockPups-2.0-Windows-x64.zip)　·　[仅下载狗狗资源](https://github.com/zli80738-prog/DockPups/releases/download/v2.0.0/DockPups-2.0-Packs.zip)**

![麦芽、雪球和米粒的动作对照](preview.gif)

为 [DockCat v0.7](https://github.com/Auwuua/DockCat/tree/v0.7) 和 [DockCatWin v0.4.0](https://github.com/yitian-ma/DockCatWin/tree/v0.4.0) 制作的三套照片资源。三只并排展示供对比，程序一次显示一只。单击换姿势，拖动抱起，右键选择设置和出门。

| 名字 | 品种 | 资源包 ID |
| --- | --- | --- |
| 麦芽 | 金毛寻回犬 | `golden-photo` |
| 雪球 | 萨摩耶 | `samoyed-photo` |
| 米粒 | 西高地白梗 | `westie-photo` |

## 安装

- macOS 12+ 支持 Apple Silicon 和 Intel。在 Mac 上解压 macOS 发行包，把 DockCat.app 拖进应用程序并打开。右键进入「设置 → 宠物设置 → 打开资源包位置」，将 Packs 内的三个文件夹放进 CatPacks。选择 ID，点「加载所选」并保存。
- Windows 10 / 11 x64 将 Windows-x64 发行包全部提取到可写目录，打开 DockCatWin.exe。预选麦芽，提醒默认关闭。右键进入设置，选择资源包，重新加载并保存。
- 已安装宿主时，只需将资源压缩包解压后 Packs 下的三个文件夹放进 Mac 的 CatPacks 或 Windows 的 UserData/AssetPacks。不要用发行包覆盖已有存档。见 [安装指南](INSTALL.txt)。

## 影像与动作

选用真实幼犬照片，抠图后清理边缘并调色。一个品种用了不同幼犬的照片，动作之间会有个体差异。每套有 3 张休息图、1 张对话图、1 张抱起图、1 张过渡图、12 帧向右散步序列和 2 张 Mac 图标。部分姿势共用照片。散步按照片分层摆动四肢和尾巴，属于简化动画。菜单与系统行为沿用上游，部分文案仍会提到猫。

## 重新制作

Python 3.11 或更高版本，安装依赖后运行下列命令。所有成品 PNG 均在 [Release](https://github.com/zli80738-prog/DockPups/releases/latest) 中，日常使用无需构建。仓库仅保留源图、脚本与预览。运行 render.py 会生成包含署名的 packs 目录。

```sh
python -m pip install -r requirements.txt
python render.py
python preview.py
python build.py
```

`layers` 存放处理过的透明照片，`poses.json` 对应各姿态的图像、比例和旋转角度。修改对应图层后可重新生成。更换走路图时需要同步调整 `render.py` 中的关节和轮廓。若更换照片，请更新项目和各包内的 PHOTOS.txt，核实授权。

构建两端完整发行包时，按 [NOTICE.txt](NOTICE.txt) 所列链接下载上游两个原始 ZIP，在项目根目录运行以下命令。

```sh
python build.py --mac DockCat.zip --win DockCatWin-v0.4.0-win-x64.zip
```

检查结果和安装包输出在 dist 目录。构建会核对宿主哈希、压缩包内容、程序架构、PNG 透明度、帧序和脚底高度。当前版本完成了文件与结构校验，尚未在两端实机验证启动和交互。

## 许可与致谢

本项目为非官方资源包。宿主与脚本适用 [PolyForm Noncommercial 1.0.0](LICENSE.txt)。照片及其改编图依 [PHOTOS.txt](PHOTOS.txt) 所列许可独立使用。请保留作者、来源、许可链接和改动记录。感谢 Wikimedia Commons 的摄影者，以及 Auwuua、yitian-ma 和上游贡献者。
