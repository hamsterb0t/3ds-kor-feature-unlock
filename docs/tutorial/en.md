# 3DS KOR Feature Unlock

[한국어](ko.md) · **English** · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

Korean 3DS consoles came without themes, badges, Nintendo Network ID or Miiverse. This app turns these features on, with Korean text, right on the console.

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- **Themes and badges** in the HOME Menu
- **Nintendo Network ID settings** inside System Settings
- **Miiverse** in the HOME Menu, with drawing. It connects to the fan-run Pretendo Network, not to Nintendo
- No PC needed. The app builds everything from the files of your own console and gets the missing system apps from Nintendo's official update server
- Turn each feature on or off separately, or remove all patches with one button

## 1. What you need

- A **Korean** 3DS or 2DS. On consoles from other regions, the app changes nothing
- **Luma3DS 13 or newer** (custom firmware). If you do not have it yet, follow [3ds.hacks.guide](https://3ds.hacks.guide/) first
- **GodMode9** in `luma/payloads`. You already have it if you followed [3ds.hacks.guide](https://3ds.hacks.guide/)
- The newest system version (11.16.0-42K)
- 24 MB of free space on the SD Card
- For NNID and Miiverse, also: Wi-Fi, about 36 MB of free space in the console's internal memory, [Nimbus](https://github.com/PretendoNetwork/nimbus/releases), and a Pretendo account

## 2. Remove other HOME Menu mods first

**Do you use [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) or another theme patch for Korean consoles? Remove it before you start.** That mod and this app use the same folder, `luma/titles/000400300000A902`. If both are installed, they conflict and the HOME Menu may no longer start.

1. Open [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) on that project's page.
2. Usual method: delete the folder that you copied to the SD Card, `luma/titles/000400300000A902`.
3. If you once installed it as a CIA, follow the CIA part on that page. Only a GodMode9 script can restore the original HOME Menu in that case.

If you forget, the app finds the other mod's files and warns you. If you continue, the app moves them to `3ds/kor-feature-unlock/backup` and switches that mod off. **Remove all patches** puts that mod back.

![Remove other HOME Menu mods first](../images/warning-en.png)

## 3. Copy the app and set up Luma3DS

1. Download `3ds-kor-feature-unlock-v1.4.zip` from the Releases page and unzip it. Turn the console off, put the SD Card into your PC and copy the folders `3ds` and `gm9` to the root of the SD Card.
2. Put the SD Card back. **Hold SELECT** while you turn the console on.
3. In the Luma3DS menu, turn on **Enable game patching** and **Enable loading external FIRMs and modules**, then press START to save.

## 4. The first time: system apps, then GodMode9

A real console does not let apps read the files of other system apps, such as the HOME Menu. So GodMode9 copies these files to the SD Card once. Until that is done, the app shows only the buttons for this section. If you follow these steps in order, you need to start GodMode9 only once.

![Step 1: Get the system apps](../images/prep-en.png)

1. Open the Homebrew Launcher and start **3DS KOR Feature Unlock**. If you want NNID and Miiverse, touch **Step 1: Get the system apps**, then **Continue**. The app downloads up to 32 MB of system apps from Nintendo's server and installs them (Wi-Fi needed). If you only want themes and badges, you can skip this step.
2. Close the app. Turn the console off. **Hold START** while you turn it on, then choose **GodMode9** in the Luma3DS menu.
3. Press the **HOME button** and choose **Scripts...**, then **kor-feature-unlock**. Confirm with A.
4. If GodMode9 asks for permission to write to the SD Card, press the buttons it shows. The script never needs permission to write to the console's memory (SysNAND). If GodMode9 asks for that permission, cancel.
5. When **Done.** appears, press A. Press the HOME button again and choose **Poweroff system**.
6. Turn the console on and start the app. The app now shows the buttons for sections 5 and 6.

![The first time: system apps, then GodMode9](../images/gm9-en.png)

The script only reads the console's memory. It writes about 7 MB of copies to `3ds/kor-feature-unlock/source` on the SD Card. Before the app uses a copy, it checks that the copy matches the original.

If you skip the system apps now and turn on NNID and Miiverse later, the app installs the system apps at that point and asks you to run the script once more. Run the script again after a system update. 

The app and the script work on the Korean firmware only. If you use an EmuNAND, start the app there once before you run the script. The script then copies from the EmuNAND. A console that was changed to the Korean region should work too. The SysNAND and the EmuNAND share the `luma` folder. For NNID and Miiverse, keep the SysNAND on the latest system version as well: an older one may not start with these patches. The US System Settings are not installed. The app only saves them as a file on the SD Card, for their banner, and deletes that file after the copy.

## 5. Themes and badges

1. Open the Homebrew Launcher and start **3DS KOR Feature Unlock**.
2. Touch **Themes: Turn on**, then **Continue**. It takes a few seconds. For badges, do the same with **Badges: Turn on**.
3. Touch **Restart the console**.
4. Open HOME Menu Settings (top left). The theme menu is there now.

Nintendo's Theme Shop has closed. You can add your own themes with [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) and your own badges with [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases). GYTB needs a linked Nintendo Network ID.

## 6. Everything, with NNID and Miiverse

> **You cannot make a new ID on a Korean console.** We tried it on a real console, and it failed with errors 022-5432 and 022-2402. Create the account on the website [pretendo.network](https://pretendo.network/account/register), then just link it on the console.

1. Create a Pretendo account at [pretendo.network](https://pretendo.network/account/register). Do this yourself, and never give your password to anyone.
2. Install [Nimbus](https://github.com/PretendoNetwork/nimbus/releases), start it once, choose **Pretendo** and let it finish.
3. Start **3DS KOR Feature Unlock** and touch **Turn everything on**, then **Continue**.
4. Wait. This takes a few minutes. Do not turn the power off.
5. Touch **Restart the console**.
6. Open System Settings, touch the Nintendo Network ID button, choose `만들어 둔 ID 등록` (link an existing ID) and enter your Pretendo account details.
7. Open Miiverse with its green icon in the HOME Menu.

**If error 022-5432 appears when you link the account or open Miiverse,** try this: switch to **Nintendo** in Nimbus and open the Nintendo eShop once. An error in the eShop does not matter. Then switch back to **Pretendo** in Nimbus and sign in again. This solved it for one user.

The user agreement shown during setup comes from the Pretendo server. It is available in English, Español and Français; there is no Korean version yet. After you update Nimbus, the app may say that NNID and Miiverse must be turned on again. If so, touch **Turn everything on** once more. To turn on only NNID and Miiverse, touch **NNID and Miiverse: Turn on** instead of **Turn everything on**.

## 7. Turn features off or remove all patches

When a feature is on, its button says **Turn off**. Touch that button, then **Continue**, and restart the console: only that feature is turned off. **Remove all patches** turns everything off and puts your earlier files back. The system apps from Nintendo's server stay on the console. They do not appear anywhere, and they do no harm.

If you turn badges off while the console's NNID is not the one the badges were received with, the HOME Menu takes off all badges you placed. If you want to keep your layout, first back up ExtData `14D1` with Checkpoint.

## 8. If something goes wrong

**The HOME Menu does not start**  
Turn the console off. Hold SELECT while you turn it on, switch off Enable game patching and press START. The HOME Menu now starts without changes. Then use Remove all patches in the app.

**The console does not even reach the HOME Menu**  
Put the SD Card into a PC and delete `luma/sysmodules/0004013000008002.ips`.

**Everything is on, but nothing has changed**  
Check the two Luma3DS settings from section 3. The top screen of the app shows whether they are on.

**The app says that the HOME Menu is not the original**  
A custom HOME Menu was installed as a CIA. Remove it first (see section 2).

**The app says that a copied file is not the original**  
Run the GodMode9 script again (section 4). If the message does not go away, a system app on the console was replaced, for example by a custom HOME Menu installed as a CIA. See section 2.

**The app says that the Korean font is not the original**  
Another font was installed over the Korean font of the console, for example a combined Korean and Japanese one. **Keep the current font** makes the letters for web pages from the font that is there and does not touch the console's memory. **Restore the original font** downloads Nintendo's font from its update server and installs it over the other one (Wi-Fi needed, test feature). Back up the NAND and charge the console before you restore, and restart it afterwards. If the app says that the power must not be turned off, keep the console on and press the button to install the font again.

**The app says that it downloaded the original Korean font**  
The Korean font of the console was replaced or cannot be read. The app saves the original one from Nintendo's server on the SD Card. The font in the console stays as it is. Run the GodMode9 script once more (section 4), then touch the same button in the app again.

**GodMode9 says "Not found in this console"**  
Start the app and touch **NNID and Miiverse: Turn on** first. This installs the missing system apps. Then run the script again.

**The download fails**  
Check your Wi-Fi connection and the free space, then touch Turn everything on again. The app continues with whatever is still missing.

## 9. Tested consoles

Only these real consoles were used for testing:

| Console | System version | Luma3DS | What was tested |
|---|---|---|---|
| Older 3DS (Korea) | 11.16.0-42K | 13.5 | **This app itself**, including the GodMode9 copying step and Turn everything on: themes, badges, NNID settings with an existing ID, and Miiverse with drawing. Also tested: turning each feature on and off with its own button, and Remove all patches. An EmuNAND has not been tried on a real console |

**Nothing else has been tested on a real console.** Other regions, models and versions were only tried in an emulator or a simulation, or not at all. Back up your SD Card first, and please open an issue to tell us how it went. The automatic repair added in version 1.1 was only tested on a PC, not on a console.
