# 3DS KOR Feature Unlock

[한국어](ko.md) · [English](en.md) · [日本語](ja.md) · **简体中文** · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

韩版 3DS 没有主题、徽章、Nintendo Network ID 和 Miiverse。这个应用可以直接在主机上开启这些功能，并以韩语显示。

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- HOME 菜单的**主题和徽章**
- 主机设置中的 **Nintendo Network ID 设置**
- HOME 菜单中的 **Miiverse**，支持手绘。它连接的不是任天堂，而是由爱好者运营的 Pretendo Network
- 不需要电脑。应用会用你主机里的文件制作所需的全部内容，缺少的系统应用则从任天堂官方更新服务器下载
- 每个功能都能单独开启或关闭，也可以用一个按钮删除所有补丁

## 1. 需要准备

- **韩版** 3DS 或 2DS。在其他地区的主机上，应用不会做任何更改
- **Luma3DS 13 或更新版本**（自制固件）。如果还没有，请先按照 [3ds.hacks.guide](https://3ds.hacks.guide/) 安装
- **GodMode9**（位于 `luma/payloads`）。如果你是按照 [3ds.hacks.guide](https://3ds.hacks.guide/) 安装的，就已经有了
- 最新的系统版本（11.16.0-42K）
- SD 卡上 24 MB 的可用空间
- 如果还要使用 NNID 和 Miiverse：Wi-Fi、主机存储空间中约 36 MB 可用空间、[Nimbus](https://github.com/PretendoNetwork/nimbus/releases)、Pretendo 账号

## 2. 先移除其他 HOME 菜单修改

**你在使用 [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) 或其他韩版主机用的主题补丁吗？请在开始前移除。** 它们和本应用使用同一个文件夹 `luma/titles/000400300000A902`。同时使用会产生冲突，HOME 菜单可能无法启动。

1. 打开该项目页面的 [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) 部分。
2. 一般方法：删除你之前复制进去的 `luma/titles/000400300000A902` 文件夹。
3. 如果以前是用 CIA 安装的，请按照该页面的 CIA 部分操作。这种情况下，只有 GodMode9 脚本才能恢复原来的 HOME 菜单。

即使忘了移除，应用也会发现这些文件并提醒你。如果选择继续，应用会把这些文件移到 `3ds/kor-feature-unlock/backup`，并停用那个修改。轻触 **Remove all patches** 后，这些文件会被放回原处。

![先移除其他 HOME 菜单修改](../images/warning-en.png)

## 3. 复制应用并设置 Luma3DS

1. 关闭主机，把 SD 卡插入电脑。从 Releases 页面下载 `3ds-kor-feature-unlock-v1.4.zip` 并解压，然后把 `3ds` 和 `gm9` 两个文件夹复制到 SD 卡根目录。
2. 把 SD 卡放回主机，**按住 SELECT** 开机。
3. 在 Luma3DS 菜单中开启 **Enable game patching** 和 **Enable loading external FIRMs and modules**，然后按 START 保存。

## 4. 首次准备：获取系统应用，然后运行 GodMode9

在实机上，应用无法读取 HOME 菜单等其他系统应用的文件。所以要先用 GodMode9 把这些文件复制到 SD 卡，这只需要做一次。复制完成前，应用只显示本节的按钮。按以下顺序操作，只需进入 GodMode9 一次。

![Step 1: Get the system apps](../images/prep-en.png)

1. 打开 Homebrew Launcher，启动 **3DS KOR Feature Unlock**。如果要使用 NNID 和 Miiverse，请轻触 **Step 1: Get the system apps**，再轻触 **Continue**。应用会从任天堂服务器下载最多 32 MB 的系统应用并安装（需要 Wi-Fi）。如果只用主题和徽章，可以跳过这一步。
2. 关闭应用。关闭主机电源。**按住 START** 开机，在 Luma3DS 菜单中选择 **GodMode9**。
3. 按 **HOME 键**，依次选择 **Scripts...** 和 **kor-feature-unlock**，然后按 A 确认。
4. 如果 GodMode9 要求 SD 卡的写入权限，请依次按下屏幕上显示的按键。这个脚本不需要主机内存（SysNAND）的写入权限；如果 GodMode9 要求这项权限，请取消。
5. 出现 **Done.** 后按 A。再按一次 HOME 键，选择 **Poweroff system** 关闭电源。
6. 重新开机并启动应用。现在应用会显示第 5、6 节的按钮。

![首次准备：获取系统应用，然后运行 GodMode9](../images/gm9-en.png)

脚本只读取主机内存。它会把约 7 MB 的副本写到 SD 卡的 `3ds/kor-feature-unlock/source`。应用在使用这些副本前，会逐个检查它们是否与原版相同。

如果跳过了第 1 步（获取系统应用），之后又要开启 NNID 和 Miiverse，应用会在那时安装这些系统应用，并要求你再运行一次脚本。系统更新后，也请再运行一次脚本。

应用和脚本只能在韩版固件上运行。如果使用 EmuNAND，请在运行脚本前先在 EmuNAND 中启动一次应用，这样脚本就会从 EmuNAND 复制文件。从其他地区改为韩版的主机应该也可以使用。SysNAND 和 EmuNAND 共用同一个 `luma` 文件夹。要使用 NNID 和 Miiverse，请把 SysNAND 也保持在最新系统版本：版本较旧时，SysNAND 可能会因为这些补丁而无法启动。美版主机设置不会被安装。应用只是为了使用它的横幅，把它作为文件保存到 SD 卡，复制完成后就会删除这个文件。

## 5. 开启主题和徽章

1. 打开 Homebrew Launcher，启动 **3DS KOR Feature Unlock**。
2. 轻触 **Themes: Turn on**，再轻触 **Continue**，几秒钟就能完成。徽章也用同样的方法，通过 **Badges: Turn on** 开启。
3. 轻触 **Restart the console**。
4. 打开 HOME 菜单左上角的设置，现在里面有主题菜单了。

任天堂的主题商店已经关闭。请用 [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) 添加自己的主题，用 [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases) 添加自己的徽章。GYTB 需要已绑定的 Nintendo Network ID。

## 6. 全部开启（包括 NNID 和 Miiverse）

> **韩版主机上无法创建新 ID。** 我们在实机上试过，出现了 022-5432 和 022-2402 错误。请在网站 [pretendo.network](https://pretendo.network/account/register) 上创建账号，在主机上只进行绑定。

1. 在 [pretendo.network](https://pretendo.network/account/register) 创建 Pretendo 账号。请务必自己创建，不要把密码告诉任何人。
2. 安装 [Nimbus](https://github.com/PretendoNetwork/nimbus/releases) 并启动一次，选择 **Pretendo**，等待它完成。
3. 启动 **3DS KOR Feature Unlock**，轻触 **Turn everything on**，再轻触 **Continue**。
4. 请等待，这需要几分钟。期间不要关闭电源。
5. 轻触 **Restart the console**。
6. 打开主机设置，轻触 Nintendo Network ID 按钮，选择 `만들어 둔 ID 등록`（绑定已有的 ID），然后输入你的账号。
7. 用 HOME 菜单中的绿色 Miiverse 图标打开 Miiverse。

**如果在绑定账号或打开 Miiverse 时出现 022-5432 错误，**请试试这个方法：在 Nimbus 中切换到 **Nintendo**，打开一次任天堂 eShop。eShop 出现错误也没关系。然后在 Nimbus 中切换回 **Pretendo**，重新登录。有一位用户这样解决了问题。

设置过程中显示的用户协议来自 Pretendo 服务器，只有 English、Español 和 Français 版本，还没有韩语版。更新 Nimbus 后，如果应用提示需要重新开启 NNID 和 Miiverse，请再轻触一次 **Turn everything on**。只想开启 NNID 和 Miiverse 时，请轻触 **NNID and Miiverse: Turn on**，而不是 **Turn everything on**。

## 7. 关闭功能或删除全部补丁

功能开启后，它的按钮上会显示 **Turn off**。轻触这个按钮，再轻触 **Continue**，然后重启主机，就只会关闭这一项功能。**Remove all patches** 会关闭全部功能，并把原来的文件放回原处。从任天堂服务器下载的系统应用会留在主机里，但不会显示出来，也没有害处。

关闭徽章后，如果主机当前的 NNID 与获得这些徽章时的 NNID 不同，HOME 菜单会取下所有已摆放的徽章。如果想保留摆放布局，请先用 Checkpoint 备份 ExtData `14D1`。

## 8. 遇到问题时

**HOME 菜单无法启动**  
关闭电源。按住 SELECT 开机，关闭 Enable game patching 并按 START，就会启动原来的 HOME 菜单。然后在应用中轻触 **Remove all patches**。

**连 HOME 菜单都进不去**  
把 SD 卡插入电脑，删除 `luma/sysmodules/0004013000008002.ips`。

**已经开启，但没有任何变化**  
请检查第 3 节中 Luma3DS 的两个设置。应用的上屏幕会显示它们是否已开启。

**应用提示 HOME 菜单不是原版**  
自定义 HOME 菜单是用 CIA 安装的。请先按照第 2 节移除它。

**应用提示复制的文件不是原版**  
请再运行一次 GodMode9 脚本（第 4 节）。如果仍然出现这个提示，说明主机的系统应用已被替换，例如被用 CIA 安装的自定义 HOME 菜单替换。请参阅第 2 节。

**应用提示韩文字体不是原版**  
主机的韩文字体被其他字体覆盖了，例如韩日合并字体。**Keep the current font** 会用现有字体制作网页所需的文字，不会改动主机内存。**Restore the original font** 会从任天堂更新服务器下载原版字体并覆盖安装（需要 Wi-Fi，测试功能）。恢复前请备份 NAND 并充电，完成后请重启主机。如果应用提示不要关闭电源，请保持开机并按下按钮重新安装字体。

**应用提示已下载原版韩文字体**  
主机的韩文字体已被替换或无法读取。应用会从任天堂服务器把原版字体保存到 SD 卡，不会更改主机里的字体。请再运行一次 GodMode9 脚本（第 4 节），然后在应用中再次轻触同一个按钮。

**GodMode9 显示 Not found in this console**  
先启动应用，轻触 **NNID and Miiverse: Turn on**，它会安装缺少的系统应用。然后再运行一次脚本。

**下载失败**  
请检查 Wi-Fi 和可用空间，然后再轻触一次 **Turn everything on**。应用会从缺少的部分继续下载。

## 9. 实机测试环境

只在以下实机上测试过：

| 主机 | 系统版本 | Luma3DS | 测试内容 |
|---|---|---|---|
| 旧款 3DS（韩版） | 11.16.0-42K | 13.5 | **用本应用自身**，经过 GodMode9 复制步骤和 Turn everything on 确认：主题、徽章、使用已有 ID 的 NNID 设置、Miiverse 和手绘。另外也确认了：用各自的按钮单独开启和关闭每个功能，以及 Remove all patches。EmuNAND 尚未在实机上测试 |

**其他环境都没有在实机上测试过。** 其他地区、机型和版本最多只在模拟器或模拟运行中试过。请先备份 SD 卡，并通过 issue 告诉我们结果。1.1 版新增的自动修复只在电脑上测试过，还没有在实机上测试。
