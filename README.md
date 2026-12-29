# DockPups · 桌面小狗

![五种外观的任务庆祝效果](celebrate.png)

**[Windows 互动版](https://github.com/zli80738-prog/DockPups/releases/download/v3.0.0-beta.1/DockPups-3.0-Windows-x64.zip) · [Mac 互动版](https://github.com/zli80738-prog/DockPups/releases/download/v3.0.0-beta.1/DockPups-3.0-macOS.zip) · [仅卡通外观](https://github.com/zli80738-prog/DockPups/releases/download/v3.0.0-beta.1/DockPups-Cartoon-Packs.zip) · [仅实拍外观](https://github.com/zli80738-prog/DockPups/releases/download/v2.0.0/DockPups-2.0-Packs.zip)**

## 互动预览版 3.0

右键小狗，添加待办或选择一项任务专注 25 分钟。完成时点清单里对应的任务，小狗会跳起来撒星星。计时结束只做提醒，任务由你勾选。可以暂停、继续或改用自定义时长。

默认每 30 分钟提示喝水，每 60 分钟提示走动。右键进入「循环提醒」可改间隔、自定义提醒，或输入 0 关闭。任务和偏好保存在本机。单击摸头，双击捡球，按住拖动。右键「换狗狗和互动」可换外观、喂饼干、哄睡或跟随鼠标。

这是独立应用。Windows 用户请全部提取后打开 DockPups.exe，Mac 用户请在 Mac 上解压并打开 DockPups.app。建议先退出旧桌宠，避免重复提醒。未做发行签名或 Apple 公证。已完成核心逻辑和渲染测试，Windows 已检查进程启动，桌面交互和 Mac 实机运行仍待验证。[完整说明](PLAY.txt) · [预览版发行页](https://github.com/zli80738-prog/DockPups/releases/tag/v3.0.0-beta.1)

## 卡通资源包

![卡通金毛和萨摩耶](cartoon.gif)

已安装 DockCat 或 DockCatWin 的用户可以单独下载卡通资源包。解压后将 Packs 下的 golden、samoyed 目录复制到 Mac 的 CatPacks 或 Windows 的 UserData/AssetPacks，再加载并保存。该包仅包含外观，任务和专注功能请使用上方互动版。

## 构建互动版

项目根目录运行 `npm install`、`node draw.cjs`、`python render.py`，然后运行 `python assets.py packs packs` 生成 dogs.bin 和图标。需要 Node.js 22+、Python 3.11+、Pillow。Windows 使用 Zig 0.13.0，执行 `zig rc /fo dog.res dog.rc`，再执行 `zig cc -target x86_64-windows-gnu -O2 -s -Wl,--subsystem,windows windows.c dog.res -lgdi32 -luser32 -o DockPups.exe`。Mac 本机可用 `clang -O2 -fno-objc-arc mac.m -framework AppKit -o DockPups` 编译，放入应用包 Contents/MacOS，将 dogs.bin 放入 Contents/Resources。共享逻辑测试使用 `zig cc test.c -o check.exe` 后运行 check.exe。

## 2.0 实拍资源与原版宿主

[原版 macOS 与 Windows 下载](https://github.com/zli80738-prog/DockPups/releases/tag/v2.0.0) · [原版安装步骤](INSTALL.txt)

![实拍三种小狗](preview.gif)

支持金毛麦芽、萨摩耶雪球和西高地米粒。实拍图来自多只真实幼犬。修改 layers 中的素材后运行 python render.py 和 python preview.py 生成图片。python build.py 用于 2.0 的实拍资源包，详情见 [原版构建说明](https://github.com/zli80738-prog/DockPups/blob/v2.0.0/README.md)。

## 来源和许可

程序、脚本、卡通素材按 [PolyForm Noncommercial 1.0.0](LICENSE.txt) 提供。实拍照片及改编图按 [PHOTOS.txt](PHOTOS.txt) 中各自的许可使用。感谢 [DockCat](https://github.com/Auwuua/DockCat)、[DockCatWin](https://github.com/yitian-ma/DockCatWin) 和 Wikimedia Commons 摄影者。[2.0 上游版本及改动记录](NOTICE.txt)

