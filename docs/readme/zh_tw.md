[English](../../README.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · **繁體中文** · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

# 3DS KOR Feature Unlock

韓版 3DS 原本沒有主題、徽章、Nintendo Network ID 和 Miiverse。這個應用程式能直接在主機上開啟這些功能，並以韓文顯示。

**[逐步教學](../tutorial/zh_tw.md)**：以圖文說明如何安裝和使用。應用程式本身只有韓文和英文介面。

| 主畫面 | 完成 |
|---|---|
| ![Main page](../images/main-en.png) | ![Done](../images/done-en.png) |

以下畫面擷取自韓版 3DS 實機，ID 和暱稱已遮蓋：

| HOME 選單中的 Miiverse | 主題和徽章設定 | Miiverse 啟動畫面 |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **主機設定中的 NNID 按鈕** | **NNID 設定** | **Miiverse 社群** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **請先移除 [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) 以及其他 HOME 選單改造或主題修補。** 它們使用同一個資料夾（`luma/titles/000400300000A902`），會發生衝突，HOME 選單可能無法啟動。請依照[該專案自己的解除安裝說明](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-)操作；如果曾經以 CIA 方式安裝過，也請照此處理。

> [!IMPORTANT]
> **韓版主機上無法建立新的 ID。** 我們在實機上試過，出現了 022-5432 和 022-2402 錯誤。請先在 [pretendo.network](https://pretendo.network/account/register) 上建立 Pretendo 帳號，再到主機上連結。

> [!NOTE]
> **第一次使用時需要用一次 GodMode9。** 在實機上，應用程式無法讀取 HOME 選單等其他系統應用程式的檔案。因此應用程式會先顯示兩個步驟：**Step 1: Get the system apps**（用於 NNID 和 Miiverse）和 **Step 2: GodMode9**，後者說明如何用附帶的腳本複製檔案。腳本只會讀取主機記憶體，並把副本寫入 SD 卡。照這個順序操作，GodMode9 只需使用一次。詳見教學第 4 節。

## 功能

- HOME 選單的**主題和徽章**
- 主機設定中的 **Nintendo Network ID 設定**
- HOME 選單中的 **Miiverse**，支援手繪。它連線到由愛好者營運的 [Pretendo Network](https://pretendo.network)，而不是任天堂
- 所有內容都是在你的主機上，用主機自身的檔案製作的，這些檔案只需用 GodMode9 複製一次。缺少的系統應用程式會直接從任天堂官方更新伺服器下載
- 每個功能都有自己的開關按鈕：**Themes**、**Badges**、**NNID and Miiverse**。**Turn everything on** 會同時開啟三項
- 用一個按鈕 **Remove all patches** 移除所有修補。如果有其他改造與之衝突，會先移到備份資料夾，移除修補時再放回原處

## 安裝概要

1. 需要一台使用韓版韌體 11.16.0-42K 的**韓版**主機，並裝有 [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 以上版本，以及 [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 以上版本。（SysNAND 或 Luma3DS 的 EmuNAND 皆可：應用程式和 GodMode9 腳本會使用上次啟動應用程式時所在的 NAND，在其他韌體上會停止執行。從其他地區改為韓版的主機應該也可以使用。）
2. 移除其他 HOME 選單改造（見上文）。
3. 從 **Releases** 下載 zip，把 `3ds` 和 `gm9` 複製到 SD 卡的根目錄。
4. 按住 SELECT 開機，開啟 **Enable game patching** 和 **Enable loading external FIRMs and modules**，然後按 START。
5. 如需 NNID 和 Miiverse：在網站上建立 Pretendo 帳號，安裝 [Nimbus](https://github.com/PretendoNetwork/nimbus) 並啟動一次。
6. 從 Homebrew Launcher 開啟 **3DS KOR Feature Unlock**。如需 NNID 和 Miiverse，請觸碰 **Step 1: Get the system apps**：它會從任天堂更新伺服器下載最多 32 MB 的資料（其中也包括美版主機設定，只會當作檔案存到 SD 卡，用來取得帶有 NNID 按鈕的上螢幕橫幅；它不會被安裝，複製完成後就會刪除該檔案）。如果只需要主題和徽章，可以跳過這一步。
7. 複製一次主機的檔案：按住 START 開機，選擇 GodMode9，按 HOME，然後選擇 **Scripts...** › **kor-feature-unlock**。完成後關閉主機電源。
8. 再次開啟應用程式，選擇 **Turn everything on**，或用 **Themes: Turn on**、**Badges: Turn on** 和 **NNID and Miiverse: Turn on** 按鈕單獨開啟某項功能。然後重新啟動主機。

## 會變更什麼

| 位置 | 內容 | **Remove all patches** 之後 |
|---|---|---|
| SD 卡，`luma/` | HOME 選單、主機設定和 Miiverse 的修補與韓文文字 | 移除，並把你以前的檔案放回原處 |
| SD 卡，`3ds/kor-feature-unlock/source` | GodMode9 腳本製作的主機自身檔案的副本 | 保留。不需要時可以刪除該資料夾 |
| 主機記憶體（NAND），僅在使用 NNID 和 Miiverse 時 | 美版主機的小型系統應用程式，最多七個，未經修改，帶有任天堂簽章 | 保留。不會顯示在任何地方，也沒有害處 |

如果 HOME 選單無法啟動：按住 SELECT 開機，關閉 **Enable game patching**，然後按 START。如果主機連 HOME 選單都進不去，請在電腦上刪除 `luma/sysmodules/0004013000008002.ips`。

## 實機測試環境

| 主機 | 系統版本 | Luma3DS | 測試內容 |
|---|---|---|---|
| 舊款 3DS（韓版） | 11.16.0-42K | 13.5 | 在 SysNAND 上用**這個應用程式本身**測試：Step 1、GodMode9 2.1.1 中的複製步驟和 **Turn everything on**；主題、徽章、使用已有 ID 的 NNID 設定、Miiverse 和手繪（使用 Nimbus 2.2.0 和 GYTB 1.0）。也測試了用各自的按鈕開啟和關閉每個功能，以及 **Remove all patches** |

應用程式畫面的文字在這些測試之後修訂過，新文字只在模擬器中檢查過。

**其他環境都沒有在實機上測試過。** 其中包括：

- EmuNAND、從其他地區改為韓版的主機，以及在非韓版韌體上停止執行的功能。這三項只在電腦上模擬執行過 GodMode9 腳本
- New 3DS 和 2DS 機型，以及其他版本的系統或 Luma3DS
- 在遊戲中向 Miiverse 發文

請備份 SD 卡，可以的話也請備份 NAND。如果你試用了，請開一個 issue 告訴我們結果。

## 不含任天堂的檔案

這個儲存庫和下載檔案都不包含任天堂的程式、圖片或字型。（螢幕截圖只是為了展示在主機上的樣子。）`data/kit.bin` 中只有我們的韓文文字、我們的程式碼變更，以及要從主機自身檔案中複製哪些部分的清單。每個原始檔案在使用前、每個產生的檔案在製作後都會經過檢查。請不要分享應用程式產生的檔案或 `3ds/kor-feature-unlock/source` 中的副本，也不要把它們附加到 issue 中。

## 運作原理

介紹這些功能為什麼在韓版主機上被隱藏、每個修補改了什麼，以及如何在不附帶任天堂檔案的情況下製作所需檔案。

**[閱讀運作原理](../how-it-works/zh_tw.md)**

## 開發者資訊

請參閱 [docs/BUILD.md](../BUILD.md)（英文）。

| 資料夾 | 內容 |
|---|---|
| `source/` | 應用程式 |
| `data/` | 製作檔案的規則，包括韓文文字 |
| `gm9/` | 複製主機檔案的 GodMode9 腳本，由 `tools/make_gm9.py` 產生 |
| `tools/` | 產生製作規則，打包發布檔案 |
| `tests/` | 在電腦上執行的測試 |

## 授權條款

[MIT License](../../LICENSE)。各個函式庫有自己的授權條款：[THIRD_PARTY.md](../../THIRD_PARTY.md)。

這是非官方的愛好者專案，並非由任天堂或 Pretendo 製作或支援。Nintendo 3DS 和 Miiverse 是任天堂的商標。使用風險請自行承擔，並請做好備份。
