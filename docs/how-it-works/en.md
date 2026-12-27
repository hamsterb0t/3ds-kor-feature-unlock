# How 3DS KOR Feature Unlock works

**English** · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

This page explains what the app really changes, and why each change is needed. You do not need it to use the app. For that, see the [guide](../tutorial/en.md).

Words used here:

- **Title ID**: the number of a program in the console. The Korean HOME Menu is `000400300000A902`.
- **RomFS**: the data files of a program, such as texts, pictures and screen layouts.
- **Addresses** such as `0x00280BDC` are places in the program's code (`code.bin`) as it lies in memory, where it starts at `0x00100000`. In a patch file (`code.ips`) the same place has the address minus `0x100000`.

## 1. The idea in short

The Korean firmware was made from the same source as the others. Most of the code and the screens for themes, badges, Nintendo Network ID (NNID) and Miiverse are still inside. They are switched off in three ways:

1. **A check of the region.** The region number of Korea is 5. The code says "if the region is 5, hide this button".
2. **Empty texts.** The Korean text files have the entries for these features, but nothing is written in them.
3. **Missing system apps.** NNID settings and Miiverse are separate programs that were never released for Korea.

So the app does not add new features. It turns the checks around, fills in the empty texts and installs the missing programs.

## 2. How a program is changed without writing to it

The HOME Menu and System Settings in the console's memory (NAND) are **never changed**. [Luma3DS](https://github.com/LumaTeam/Luma3DS) applies the changes each time a program is loaded:

| File on the SD Card | What Luma3DS does with it | Luma3DS setting |
|---|---|---|
| `luma/titles/<title ID>/code.ips` | changes a few bytes of the code in memory | Enable game patching |
| `luma/titles/<title ID>/romfs/...` | gives the program this file when it asks for its own file of that name (LayeredFS) | Enable game patching |
| `luma/sysmodules/<title ID>.ips` | the same as `code.ips`, for a system module that starts with the console | Enable loading external FIRMs and modules |

If the files are deleted or the setting is switched off, the original program runs again.

A patch fits only one version of a program, because the addresses move with every version. The app therefore checks the versions first and stops if one is different:

| Program | Title ID | Version |
|---|---|---|
| HOME Menu | `000400300000A902` | 15361 |
| System Settings | `0004001000027000` | 7168 |
| the Miiverse login screen | `000400300000E302` | 22530 |
| NS, the module that starts programs | `0004013000008002` | 23553 |

## 3. Themes

Four instructions in the HOME Menu are changed.

**The button.** The window of the HOME Menu settings has a group with the theme button. On a Korean console an animation hides that group: frame 1 means hidden, frame 0 means shown. At `0x00280BDC` the number 1 becomes 0.

**The place for the themes.** Themes are kept on the SD Card in an "ExtData" folder with a number. The function at `0x00220944` gives the number of the region: `2CC` for Japan, `2CD` for the USA, `2CE` for Europe, and 0 for every other region. With 0 the theme menu works, but it uses a folder no other program knows. Three instructions (`0x00220948`, `0x0022094C`, `0x0022095C`) make it `2CF`. That is the number [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS) uses for Korean consoles, so themes you install there appear in the HOME Menu.

**The texts.** 147 of the 589 texts of the Korean HOME Menu are empty. The app fills in Korean ones.

## 4. Badges

The badge screen is complete in the Korean HOME Menu, and its button appears when there is badge data on the SD Card (ExtData `14D1`). What fails is a check at `0x0026F524`: it compares the NNID in the badge file with the NNID of the console. If they are different, **all badges are taken off**. A console without an NNID has the number 0, so badges with another number never fit.

One instruction (`0x0026F54C`) is changed, so that the result is always "the same".

That is also why the guide warns you about turning badges off: the original HOME Menu then makes this check again, and takes off the badges if the numbers differ.

## 5. NNID and Miiverse

This is the largest part. Four programs of the Korean console and four of the US console are changed.

### 5.1 The missing system apps

A Korean console lacks seven system titles. The app gets the US ones from Nintendo's update server, which consoles get their updates from:

| Title ID | What it is | Size |
|---|---|---|
| `000400100002C000` | NNID settings | 5.0 MB |
| `0004001B00018002` | pages for NNID settings | 3.1 MB |
| `0004001B00018102` | pages Miiverse shows without a connection | 0.9 MB |
| `0004001B00018202` | letters (fonts) both use | 12.0 MB |
| `000400300000BD02` | Miiverse | 4.9 MB |
| `0004003000008B02` | posting to Miiverse from a game | 1.2 MB |
| `000400300000F602` | the drawing board | 0.8 MB |

- They are installed **unchanged**. They are signed by Nintendo, and the console checks the signatures as it does for an update.
- The app knows the SHA-256 of the list of contents (TMD) of each title. Anything else is refused before it is installed.
- The app speaks to the server with its own small HTTP code instead of the console's HTTP service. [Nimbus](https://github.com/PretendoNetwork/nimbus) changes that service so that Nintendo's addresses lead to Pretendo, and the update server would not be found.
- The US System Settings (`0004001000021000`) are downloaded too, but only saved as a file. One picture is taken from it (see 5.3), then the file is deleted. They are never installed.

### 5.2 HOME Menu: the Miiverse button

With all features on, the patch of the HOME Menu has 233 records of 4 bytes: 4 for themes, 1 for badges and 228 for Miiverse. It takes so many because not only a check, but also small pieces of code are missing for Korea:

- The button at the bottom and its counterpart in the window over a paused game are hidden. These checks are turned around.
- Two tables say which program belongs to which button (`0x002254CC` and `0x0021E0CC`). The Korean column gets the numbers of the US programs for Miiverse, posting and NNID settings.
- Touching the button, pressing A on it, moving to it with the +Control Pad and the picture on the top screen had no code. The app puts short pieces of new code over functions that are never called in the Korean HOME Menu (between `0x00221F34` and `0x002222F0`). The free space at the end of the program cannot be used: Luma3DS puts its own code there.
- The HOME Menu keeps a number for what it is opening. The number used for Miiverse (`0xD8`) is also used by the **System Settings** shortcut in the HOME Menu settings. So the Miiverse button leaves a mark in memory, and the new code runs only when the mark is there. Without it, the original code runs unchanged.

### 5.3 System Settings: the fifth button

System Settings have a layout with four buttons and one with five. The file that describes the first page says five, but for Korea the code changes it back to four. The app undoes that:

| Address | Before | After |
|---|---|---|
| `0x00231C54` | 4 buttons | 5 buttons |
| `0x00231D34` | layout `Top_D_01` | layout `Top_D_02` |
| `0x00270D78` | no name for the fifth button | its name |
| `0x001D0F18` | opens title `2C200`, which was never released | opens `2C000`, the US NNID settings |
| `0x0019C058` | needs a newer agreement | see 5.5 |

The top screen of the HOME Menu also shows a small model of the settings with its buttons. Luma3DS cannot replace this picture (it is in a part called ExeFS). So the HOME Menu is changed to open `banner_mset.bin` from the SD Card for this one program. If the file is not there, it uses the original. The app makes the file from the US model with five buttons and the Korean title picture of your own console.

### 5.4 NS: starting the right program

Programs call each other by a short number (AppID), for example `117` for Miiverse. When the console starts, the module NS makes a table of which number is which title. For Korea the numbers for Miiverse and posting lead to the Japanese titles, which are not there. Four instructions are changed to read the US column instead (`luma/sysmodules/0004013000008002.ips`).

### 5.5 The US programs: Korean language

The US programs expect a US console. Run on a Korean one, they look for Korean files that they do not have. Their patches are small:

- **Where the pages come from.** The pages are in separate data titles that Luma3DS cannot change. The programs are told to look in their own RomFS (`file:///rom:/`) instead, where LayeredFS can add files. A list of allowed addresses in the program is changed in the same way. The app then puts the pages there, with Korean texts.
- **The agreement.** The programs ask for version 1.2 or 1.3 of Nintendo's network agreement. A Korean console can only save "agreed to 1.0". Without a change it would ask again every time and not connect. The programs now ask for 1.0. If you never agreed, you are still asked.
- **The kind of keyboard.** For an ID and a password the programs ask for keyboard types 4 and 5, which the Korean keyboard refuses. They get type 3, the one for e-mail addresses. The checks of the ID and password stay, and the password is still hidden.
- **The date at the top.** The US letters have no Korean, so the day of the week was empty. The programs now use the Korean letters of your console.

**Two programs without LayeredFS.** In the drawing board (`F602`) and the login screen (`E302`, already in the Korean console) Luma3DS cannot find the places it needs for LayeredFS, and they stop when there is a `romfs` folder. For these two, the Korean texts are inside `code.ips` itself, with a short piece of code that puts them in place of the empty or English ones.

### 5.6 Nimbus

Miiverse itself was closed in 2017. The fan-run [Pretendo Network](https://pretendo.network) offers a replacement, and Nimbus makes the console connect to it. Nimbus also has a `code.ips` for Miiverse, but Luma3DS reads only one for each title. So the app **joins** both:

- Records that are the same are kept once.
- If both want to change the same place in different ways, the app stops and tells you.
- The file of Nimbus is kept as `nimbus_original.ips` and put back by **Remove all patches**.
- If a later Nimbus overwrites the joined file, the app notices and asks you to turn the feature on again.

### 5.7 Korean letters for web pages

Miiverse and NNID settings are partly web pages, and their browser reads only TrueType fonts. The US font has no Korean letters, and we may not include one. The Korean system font of the console is a picture font: every letter is a small picture of 24 × 26 dots in 16 shades of grey.

The app turns these pictures into outlines. A grey dot becomes a partly filled square, on the side of its darkest neighbour, and the edge of the filled area is traced. The result is a TrueType font of 1.6 MB. (The pages refuse fonts of more than about 2.6 MB.) Every console with the same system font gets exactly the same file, so its SHA-256 is checked too.

## 6. No Nintendo files: the building rules

The finished files contain texts and layouts of Nintendo, so they cannot be shared. Instead, the app has `data/kit.bin` (149 KB), a list of building rules for 276 files. Each rule is a row of steps of two kinds:

```
copy    200 bytes from file A of your console, starting at 1000
insert  "테마 변경"                                (our own text)
copy    the rest of file A
```

The app reads the original from your console, checks its SHA-256, follows the steps and checks the SHA-256 of the result. So every console gets exactly the files that were tested, or a clear error. `tools/make_kit.py` describes the format.

## 7. Why GodMode9 is needed once

A real console lets an app read only its own files. If an app asks for the RomFS of the HOME Menu, the answer is error `D9004676`. (Emulators do not check this.) [GodMode9](https://github.com/d0k3/GodMode9) runs before the system starts and may read everything.

So the script `gm9/kor-feature-unlock.gm9` copies about 7 MB to `3ds/kor-feature-unlock/source/`. It only reads the NAND and writes only to that folder. Before that, it checks that the Korean HOME Menu is there.

A console can have two systems, SysNAND and EmuNAND. The app leaves a small file (`emunand`) if it was started on an EmuNAND. The script looks for it and reads the same system. If the Korean HOME Menu is not there, the script tries the other system and any further EmuNANDs. It does not look at the region in `SecureInfo_A`: a console that was changed to the Korean region keeps its old region there, and Luma3DS lets the system read `SecureInfo_C` instead.

## What the app repairs by itself

- **The Korean font of the console is not the original.** The app asks. *Keep* makes the web font from the font that is there: any uncompressed picture format, letters of any size (large ones are made smaller), and if there are more letters than fit into 2.6 MB, Chinese characters and then rare Hangul are left out. *Restore* downloads the original title from Nintendo's update server into memory, checks every part against fixed SHA-256 values, and only then lets the system install it over the other one. The app never deletes the title itself. Restoring has not been tried on a real console.
- **The Korean font cannot be read, or no web font can be made from it.** The app saves the original title `0004009B00014202` from Nintendo's update server as a file on the SD Card and checks it. An app cannot decrypt it, so the GodMode9 script takes the font out of it. The console's own font is not changed.
- **A copy in `source/` is damaged.** The app deletes it. It then reads the title itself where the console allows that (titles that only hold data), or saves the US System Settings again. For the others, the script must run again.
- **Nimbus's `code.ips` is damaged.** The copy the app kept earlier is used.
- **A folder in `luma/` cannot be replaced.** The app tries three times, then removes everything it made and starts over once.
- **Luma3DS settings are off.** After turning a feature on, the app changes the needed `0` to `1` in `luma/config.ini`. It leaves *Enable loading external FIRMs and modules* alone if other files would then be loaded too.
- **The GodMode9 script is missing or from another version.** The app writes its own copy at every start.

Titles in the console's memory are never deleted or overwritten to repair something. These repairs have not been tried on a real console yet.

## 8. Order of the work

1. Check the versions, the free space and Nimbus.
2. Install missing system titles (NNID and Miiverse only).
3. Make all files in `3ds/kor-feature-unlock/new/` and check each one. If something fails here, nothing has changed in `luma/`.
4. Move whatever is in the way in `luma/` to `3ds/kor-feature-unlock/backup/`, then move the new folders in.
5. If a move fails, take out what was already moved and put the old files back.

Every folder the app makes contains `kor-feature-unlock.txt`. The one file outside such a folder, the patch for NS, is recognised by its content. Only these are removed again, never the files of another mod. `log.txt` says what was done.

**Why the HOME Menu has seven patches.** A title can have only one `code.ips`, but there are three features with their own buttons. So the kit has one finished patch for each of the seven combinations.

## 9. What stays, and how to go back

**Remove all patches** takes away everything in `luma/` that the app made and puts back what was there. The seven US titles stay in the NAND, but nothing leads to them any more.

If the HOME Menu does not start, hold SELECT while turning the console on and switch off **Enable game patching**. The changes are only on the SD Card, so the original programs run again at once.

## 10. Limits

- Only for the Korean firmware 11.16.0-42K. Another version has other addresses.
- A new NNID cannot be made on a Korean console. The app only lets you link one that exists.
- What was tested on a real console, and what was not, is in the [README](../../README.md#what-has-been-tested).
