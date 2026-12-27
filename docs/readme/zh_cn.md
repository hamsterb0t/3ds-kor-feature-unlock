[English](../../README.md) · [한국어](ko.md) · [日本語](ja.md) · **简体中文** · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

# 3DS KOR Feature Unlock

韩版 3DS 没有主题、徽章、Nintendo Network ID 和 Miiverse。这个应用可以直接在主机上开启这些功能，并以韩语显示。

**[分步教程](../tutorial/zh_cn.md)**：图文说明如何安装和使用。应用本身只有韩语和英语界面。

| 主界面 | 完成 |
|---|---|
| ![Main page](../images/main-en.png) | ![Done](../images/done-en.png) |

以下画面截自韩版 3DS 实机，ID 和昵称已遮盖：

| HOME 菜单中的 Miiverse | 主题和徽章设置 | Miiverse 启动画面 |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **主机设置中的 NNID 按钮** | **NNID 设置** | **Miiverse 社区** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **请先移除 [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) 以及其他 HOME 菜单修改或主题补丁。** 它们使用同一个文件夹（`luma/titles/000400300000A902`），会产生冲突，HOME 菜单可能无法启动。请按照[该项目自己的卸载说明](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-)操作；如果曾经以 CIA 方式安装过，也请照此处理。

> [!IMPORTANT]
> **韩版主机上无法创建新 ID。** 我们在实机上试过，出现了 022-5432 和 022-2402 错误。请先在 [pretendo.network](https://pretendo.network/account/register) 上创建 Pretendo 账号，再在主机上绑定。

> [!NOTE]
> **首次使用时需要用一次 GodMode9。** 在实机上，应用无法读取 HOME 菜单等其他系统应用的文件。因此应用会先显示两个步骤：**Step 1: Get the system apps**（用于 NNID 和 Miiverse）和 **Step 2: GodMode9**，后者说明如何用附带的脚本复制文件。脚本只读取主机内存，并把副本写入 SD 卡。按这个顺序操作，GodMode9 只需使用一次。详见教程第 4 节。

## 功能

- HOME 菜单的**主题和徽章**
- 主机设置中的 **Nintendo Network ID 设置**
- HOME 菜单中的 **Miiverse**，支持手绘。它连接的是爱好者运营的 [Pretendo Network](https://pretendo.network)，而不是任天堂
- 所有内容都是在你的主机上，用主机自身的文件制作的，这些文件只需用 GodMode9 复制一次。缺少的系统应用直接从任天堂官方更新服务器下载
- 每个功能都有自己的开关按钮：**Themes**、**Badges**、**NNID and Miiverse**。**Turn everything on** 会同时开启三项
- 用一个按钮 **Remove all patches** 删除全部补丁。如果有其他修改与之冲突，会先移到备份文件夹，删除补丁时再放回原处

## 安装概要

1. 需要一台使用韩版固件 11.16.0-42K 的**韩版**主机，并装有 [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 或更高版本，以及 [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 或更高版本。（SysNAND 或 Luma3DS 的 EmuNAND 均可：应用和 GodMode9 脚本使用上次启动应用时所在的 NAND，在其他固件上会停止运行。从其他地区改为韩版的主机应该也可以使用。）
2. 移除其他 HOME 菜单修改（见上文）。
3. 从 **Releases** 下载 zip，把 `3ds` 和 `gm9` 复制到 SD 卡根目录。
4. 按住 SELECT 开机，开启 **Enable game patching** 和 **Enable loading external FIRMs and modules**，然后按 START。
5. 如需 NNID 和 Miiverse：在网站上创建 Pretendo 账号，安装 [Nimbus](https://github.com/PretendoNetwork/nimbus) 并启动一次。
6. 从 Homebrew Launcher 打开 **3DS KOR Feature Unlock**。如需 NNID 和 Miiverse，请轻触 **Step 1: Get the system apps**：它会从任天堂更新服务器下载最多 32 MB 的数据（其中也包括美版主机设置，只作为文件保存到 SD 卡，用来取得带 NNID 按钮的上屏幕横幅；它不会被安装，复制完成后该文件就会删除）。如果只需要主题和徽章，可以跳过这一步。
7. 复制一次主机的文件：按住 START 开机，选择 GodMode9，按 HOME，然后选择 **Scripts...** › **kor-feature-unlock**。完成后关闭主机电源。
8. 再次打开应用，选择 **Turn everything on**，或用 **Themes: Turn on**、**Badges: Turn on** 和 **NNID and Miiverse: Turn on** 按钮单独开启某项功能。然后重新启动主机。

## 会更改什么

| 位置 | 内容 | **Remove all patches** 之后 |
|---|---|---|
| SD 卡，`luma/` | HOME 菜单、主机设置和 Miiverse 的补丁与韩语文本 | 删除，并把你以前的文件放回原处 |
| SD 卡，`3ds/kor-feature-unlock/source` | GodMode9 脚本制作的主机自身文件的副本 | 保留。不需要时可以删除该文件夹 |
| 主机内存（NAND），仅在使用 NNID 和 Miiverse 时 | 美版主机的小型系统应用，最多七个，未经修改，带有任天堂签名 | 保留。不会显示在任何地方，也没有害处 |

如果 HOME 菜单无法启动：按住 SELECT 开机，关闭 **Enable game patching**，然后按 START。如果主机连 HOME 菜单都进不去，请在电脑上删除 `luma/sysmodules/0004013000008002.ips`。

## 实机测试环境

| 主机 | 系统版本 | Luma3DS | 测试内容 |
|---|---|---|---|
| 旧款 3DS（韩版） | 11.16.0-42K | 13.5 | 在 SysNAND 上用**本应用自身**测试：Step 1、GodMode9 2.1.1 中的复制步骤和 **Turn everything on**；主题、徽章、使用已有 ID 的 NNID 设置、Miiverse 和手绘（使用 Nimbus 2.2.0 和 GYTB 1.0）。也测试了用各自的按钮开启和关闭每个功能，以及 **Remove all patches** |

应用界面的文字在这些测试之后做过修订，新文字只在模拟器中检查过。

**其他环境都没有在实机上测试过。** 其中包括：

- EmuNAND、从其他地区改为韩版的主机，以及在非韩版固件上停止运行的功能。对于这三项，只在电脑上模拟运行过 GodMode9 脚本
- New 3DS 和 2DS 机型，以及其他版本的系统或 Luma3DS
- 在游戏中向 Miiverse 发帖

请备份 SD 卡，如有可能也请备份 NAND。如果你试用了，请通过 issue 告诉我们结果。

## 不含任天堂的文件

本仓库和下载文件都不包含任天堂的程序、图片或字体。（截图只是为了展示在主机上的样子。）`data/kit.bin` 中只有我们的韩语文本、我们的代码改动，以及要从主机自身文件中复制哪些部分的列表。每个原始文件在使用前、每个生成的文件在制作后都会经过检查。请不要分享应用生成的文件或 `3ds/kor-feature-unlock/source` 中的副本，也不要把它们附加到 issue 中。

## 工作原理

介绍这些功能为什么在韩版主机上被隐藏、每个补丁改了什么，以及如何在不附带任天堂文件的情况下制作所需文件。

**[阅读工作原理](../how-it-works/zh_cn.md)**

## 开发者信息

请参阅 [docs/BUILD.md](../BUILD.md)（英文）。

| 文件夹 | 内容 |
|---|---|
| `source/` | 应用 |
| `data/` | 制作文件的规则，包括韩语文本 |
| `gm9/` | 复制主机文件的 GodMode9 脚本，由 `tools/make_gm9.py` 生成 |
| `tools/` | 生成制作规则，打包发布文件 |
| `tests/` | 在电脑上运行的测试 |

## 许可证

[MIT License](../../LICENSE)。各个库有自己的许可证：[THIRD_PARTY.md](../../THIRD_PARTY.md)。

这是非官方的爱好者项目，并非由任天堂或 Pretendo 制作或支持。Nintendo 3DS 和 Miiverse 是任天堂的商标。使用风险自负，请做好备份。
