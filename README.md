**English** · [한국어](docs/readme/ko.md) · [日本語](docs/readme/ja.md) · [简体中文](docs/readme/zh_cn.md) · [繁體中文](docs/readme/zh_tw.md) · [Français](docs/readme/fr.md) · [Deutsch](docs/readme/de.md) · [Italiano](docs/readme/it.md) · [Español](docs/readme/es.md) · [Português](docs/readme/pt.md) · [Nederlands](docs/readme/nl.md) · [Русский](docs/readme/ru.md)

# 3DS KOR Feature Unlock

Korean 3DS consoles came without themes, badges, Nintendo Network ID and Miiverse. This app turns them on, with Korean text, right on the console.

**[Step-by-step guide](docs/tutorial/en.md)**: how to install and use it, with pictures. The app itself speaks Korean and English.

| Main page | Done |
|---|---|
| ![Main page](docs/images/main-en.png) | ![Done](docs/images/done-en.png) |

Captured on a real Korean 3DS. The ID and the nickname are covered:

| Miiverse in the HOME Menu | Theme and badge settings | Miiverse starting |
|---|---|---|
| ![Miiverse in the HOME Menu](docs/images/real-home.png) | ![Themes and badges](docs/images/real-home-settings.png) | ![Miiverse](docs/images/real-miiverse.png) |
| **NNID button in System Settings** | **NNID settings** | **Miiverse communities** |
| ![System Settings](docs/images/real-settings.png) | ![NNID settings](docs/images/real-nnid.png) | ![Miiverse communities](docs/images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **Remove [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) and other HOME Menu or theme patches first.** They use the same folder (`luma/titles/000400300000A902`), so they conflict and the HOME Menu may no longer start. Follow [that project's own uninstall guide](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-), also if you once installed it as a CIA.

> [!IMPORTANT]
> **You cannot make a new ID on a Korean console.** On our console it failed with the errors 022-5432 and 022-2402. Make a Pretendo account on [pretendo.network](https://pretendo.network/account/register) first, then link it on the console.

> [!NOTE]
> **The first time, GodMode9 is needed once.** A real console does not let apps read the files of other system apps such as the HOME Menu. So the app starts with two steps: **Step 1: Get the system apps** (for NNID and Miiverse) and **Step 2: GodMode9**, which shows how to copy the files with the included script. It only reads the console's memory and writes the copies to the SD Card. In this order GodMode9 is needed only once. See the guide, section 4.

## What it does

- **Themes and badges** in the HOME Menu
- **Nintendo Network ID settings** inside System Settings
- **Miiverse** in the HOME Menu, with drawing. It connects to the fan-run [Pretendo Network](https://pretendo.network), not to Nintendo
- Everything is built on your console from its own files, copied once with GodMode9. Missing system apps come straight from Nintendo's official update server
- Each feature has its own on/off button: **Themes**, **Badges**, **NNID and Miiverse**. **Turn everything on** does all three
- **Remove all patches** with one button. If another mod was in the way, it is kept in a backup folder and put back

## Install in short

1. You need a **Korean** console on the Korean firmware 11.16.0-42K (SysNAND or an EmuNAND of Luma3DS: the app and the GodMode9 script use the NAND the app was last started on, and stop on any other firmware. A console that was changed to the Korean region should work too) with [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 or newer and [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 or newer.
2. Remove other HOME Menu mods (see above).
3. Download the zip from **Releases** and copy `3ds` and `gm9` to the root of the SD Card.
4. Hold SELECT while turning the console on, switch on **Enable game patching** and **Enable loading external FIRMs and modules** and press START.
5. For NNID and Miiverse: make a Pretendo account on the website, install [Nimbus](https://github.com/PretendoNetwork/nimbus) and start it once.
6. Open **3DS KOR Feature Unlock** from the Homebrew Launcher. For NNID and Miiverse touch **Step 1: Get the system apps**: it downloads up to 32 MB from Nintendo's update server (also the US System Settings, only saved as a file on the SD Card for their top-screen banner with the NNID button: they are never installed, and the file is deleted after the copy). For themes and badges only, skip it.
7. Copy the console's files once: hold START while turning the console on, choose GodMode9, press HOME, then **Scripts...** › **kor-feature-unlock**. Turn the console off.
8. Open the app again and choose **Turn everything on**, or turn on single features with the buttons **Themes: Turn on**, **Badges: Turn on** and **NNID and Miiverse: Turn on**. Then restart.

## What it changes

| Where | What | After **Remove all patches** |
|---|---|---|
| SD Card, `luma/` | patches and Korean texts for the HOME Menu, System Settings and Miiverse | removed, your earlier files are put back |
| SD Card, `3ds/kor-feature-unlock/source` | copies of the console's own files, made by the GodMode9 script | stay. Delete the folder if you like |
| Console memory (NAND), only with NNID and Miiverse | up to seven small system apps of the US console, unchanged and signed by Nintendo | stay. Nothing shows them, and they do no harm |

If the HOME Menu does not start: hold SELECT while turning the console on, switch **Enable game patching** off and press START. If the console does not even reach the HOME Menu, delete `luma/sysmodules/0004013000008002.ips` on a PC.

## What has been tested

| Console | System | Luma3DS | What was tested |
|---|---|---|---|
| Older 3DS, Korea | 11.16.0-42K | 13.5 | **This app** on the SysNAND: Step 1, the copying step in GodMode9 2.1.1 and **Turn everything on**: themes, badges, NNID settings with an existing ID, Miiverse with drawing (with Nimbus 2.2.0 and GYTB 1.0). Also turning each feature on and off by its own button, and **Remove all patches** |

The wording on the app's screens was revised after these tests. The new wording was checked in an emulator only.

**Nothing else has been tested on a real console.** That includes:

- an EmuNAND, a console that was changed to the Korean region, and the stop on a firmware that is not Korean. Only the GodMode9 script was run for these, in a simulation on a PC
- New 3DS and 2DS models, and other versions of the system or of Luma3DS
- posting to Miiverse from inside a game

Make a backup of the SD Card, and of the NAND if you can. If you try it, please open an issue and say how it went.

## No Nintendo files inside

Neither this repository nor the download contains programs, pictures or fonts of Nintendo. (The screenshots only show how it looks on a console.) `data/kit.bin` holds our Korean texts, our code changes and a list of which parts of the console's own files to copy. Every original file is checked before it is used and every result afterwards. Please do not share the files the app makes or the copies in `3ds/kor-feature-unlock/source`, and do not attach them to issues.

## How it works

Why these features are hidden on Korean consoles, what each patch changes, and how the files are made without including any of Nintendo's.

**[Read how it works](docs/how-it-works/en.md)**

## For developers

See [docs/BUILD.md](docs/BUILD.md).

| Folder | Content |
|---|---|
| `source/` | the app |
| `data/` | the building rules, with the Korean texts |
| `gm9/` | the GodMode9 script that copies the console's files, made by `tools/make_gm9.py` |
| `tools/` | makes the building rules, packs the release |
| `tests/` | tests that run on a PC |

## License

[MIT License](LICENSE). Libraries have their own licenses: [THIRD_PARTY.md](THIRD_PARTY.md).

This is an unofficial fan project. It is not made or supported by Nintendo or Pretendo. Nintendo 3DS and Miiverse are trademarks of Nintendo. Use it at your own risk and keep a backup.
