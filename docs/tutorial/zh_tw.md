# 3DS KOR Feature Unlock

[한국어](ko.md) · [English](en.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · **繁體中文** · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

韓版 3DS 原本沒有主題、徽章、Nintendo Network ID 和 Miiverse。這個應用程式能直接在主機上開啟這些功能，並以韓文顯示。

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- HOME 選單的**主題和徽章**
- 主機設定中的 **Nintendo Network ID 設定**
- HOME 選單中的 **Miiverse**，可以手繪。它連線的不是任天堂，而是由愛好者營運的 Pretendo Network
- 不需要電腦。應用程式用你主機裡的檔案製作所有內容，缺少的系統應用程式則從任天堂官方更新伺服器下載
- 每個功能都能單獨開啟或關閉，也能用一個按鈕移除所有修補

## 1. 需要準備

- **韓版** 3DS 或 2DS。在其他地區的主機上，應用程式不會做任何變更
- **Luma3DS 13 或更新版本**（自製韌體）。如果還沒有，請先依照 [3ds.hacks.guide](https://3ds.hacks.guide/) 安裝
- **GodMode9**（位於 `luma/payloads`）。如果是依照 [3ds.hacks.guide](https://3ds.hacks.guide/) 安裝的，就已經有了
- 最新的系統版本（11.16.0-42K）
- SD 卡需要 24 MB 的可用空間
- 如果還要使用 NNID 和 Miiverse：Wi-Fi、主機內約 36 MB 的可用空間、[Nimbus](https://github.com/PretendoNetwork/nimbus/releases)、Pretendo 帳號

## 2. 先移除其他 HOME 選單改造

**你是否正在使用 [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) 或其他韓版主機用的主題修補？請在開始前移除**。兩者使用同一個資料夾 `luma/titles/000400300000A902`。同時使用會發生衝突，HOME 選單可能無法啟動。

1. 開啟該專案頁面上的 [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) 部分。
2. 一般方法：刪除你當初複製進去的 `luma/titles/000400300000A902` 資料夾。
3. 如果以前是用 CIA 安裝的，請依照該頁面上的 CIA 部分操作。這種情況只能用 GodMode9 腳本恢復原本的 HOME 選單。

即使忘了移除，應用程式也會發現其他檔案並提醒你。如果繼續，它會把那些檔案移到 `3ds/kor-feature-unlock/backup`，並停用那個改造。觸碰 **Remove all patches** 就會放回來。

![先移除其他 HOME 選單改造](../images/warning-en.png)

## 3. 複製應用程式並設定 Luma3DS

1. 關閉主機電源，把 SD 卡插入電腦。從 Releases 頁面下載 `3ds-kor-feature-unlock-v1.4.zip` 並解壓縮，然後把 `3ds` 和 `gm9` 兩個資料夾複製到 SD 卡根目錄。
2. 把 SD 卡放回主機，**按住 SELECT** 開機。
3. 在 Luma3DS 選單中開啟 **Enable game patching** 和 **Enable loading external FIRMs and modules**，然後按 START 儲存。

## 4. 首次使用：先取得系統應用程式，再進入 GodMode9

實機不允許應用程式讀取 HOME 選單等其他系統應用程式的檔案。因此要用 GodMode9 把這些檔案複製到 SD 卡，只需做一次。在那之前，應用程式只會顯示本節的按鈕。依照以下順序操作，就只需要進入 GodMode9 一次。

![Step 1: Get the system apps](../images/prep-en.png)

1. 開啟 Homebrew Launcher，啟動 **3DS KOR Feature Unlock**。如果還要使用 NNID 和 Miiverse，請觸碰 **Step 1: Get the system apps**，再觸碰 **Continue**：應用程式會從任天堂伺服器下載最多 32 MB 的系統應用程式並安裝（需要 Wi-Fi）。如果只用主題和徽章，可以跳過這一步。
2. 關閉應用程式。關閉電源。**按住 START** 開機，在 Luma3DS 選單中選擇 **GodMode9**。
3. 按 **HOME 鍵**，依序選擇 **Scripts...** 和 **kor-feature-unlock**，再按 A 確認。
4. 如果 GodMode9 要求 SD 卡的寫入權限，請依序按下畫面上顯示的按鍵。這個腳本完全不需要主機記憶體（SysNAND）的寫入權限；如果它要求這個權限，請取消。
5. 出現 **Done.** 後按 A。再按一次 HOME 鍵，選擇 **Poweroff system** 關機。
6. 開機並啟動應用程式。現在會顯示第 5、6 節的按鈕。

![首次使用：先取得系統應用程式，再進入 GodMode9](../images/gm9-en.png)

腳本只會讀取主機記憶體。它會把約 7 MB 的副本寫入 SD 卡的 `3ds/kor-feature-unlock/source`。應用程式在使用每個副本前，都會檢查它是否與原版相同。

如果跳過了系統應用程式，之後才開啟 NNID 和 Miiverse，應用程式會在那時安裝它們，並要求你再執行一次腳本。系統更新後，請再執行一次腳本。

應用程式和腳本只能在韓版韌體上運作。如果使用 EmuNAND，請在執行腳本前，先在 EmuNAND 上啟動一次應用程式，這樣腳本就會從 EmuNAND 複製。從其他地區改為韓版的主機應該也可以使用。SysNAND 和 EmuNAND 共用同一個 `luma` 資料夾。要使用 NNID 和 Miiverse，請把 SysNAND 也保持在最新系統版本：版本較舊時，SysNAND 可能會因為這些修補而無法啟動。美版主機設定不會被安裝。應用程式只是為了使用它的橫幅，把它當作檔案存到 SD 卡，複製完成後就會刪除這個檔案。

## 5. 開啟主題和徽章

1. 開啟 Homebrew Launcher，啟動 **3DS KOR Feature Unlock**。
2. 觸碰 **Themes: Turn on**，再觸碰 **Continue**。幾秒鐘就會完成。徽章也同樣用 **Badges: Turn on** 開啟。
3. 觸碰 **Restart the console**。
4. 開啟 HOME 選單左上角的設定，現在裡面就有主題選單了。

任天堂的主題商店已經關閉。請用 [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) 加入自己的主題，用 [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases) 加入自己的徽章。GYTB 需要已連結的 Nintendo Network ID。

## 6. 全部開啟（包括 NNID 和 Miiverse）

> **韓版主機上無法建立新的 ID**。我們在實機上試過，出現了 022-5432 和 022-2402 錯誤。請在網站 [pretendo.network](https://pretendo.network/account/register) 上建立帳號，在主機上只進行連結。

1. 在 [pretendo.network](https://pretendo.network/account/register) 建立 Pretendo 帳號。請自己建立，不要把密碼告訴任何人。
2. 安裝 [Nimbus](https://github.com/PretendoNetwork/nimbus/releases)，啟動一次，選擇 **Pretendo** 並等待完成。
3. 啟動 **3DS KOR Feature Unlock**，觸碰 **Turn everything on**，再觸碰 **Continue**。
4. 請稍候，這需要幾分鐘。請不要關閉電源。
5. 觸碰 **Restart the console**。
6. 開啟主機設定，觸碰 Nintendo Network ID 按鈕，選擇 `만들어 둔 ID 등록`（連結已有的 ID），然後輸入你的帳號。
7. 用 HOME 選單中的綠色圖示開啟 Miiverse。

**如果在連結帳號或開啟 Miiverse 時出現 022-5432 錯誤，**請試試這個方法：在 Nimbus 中切換到 **Nintendo**，開啟一次任天堂 eShop。eShop 出現錯誤也沒關係。然後在 Nimbus 中切換回 **Pretendo**，重新登入。有一位使用者這樣解決了問題。

設定過程中出現的使用條款來自 Pretendo 伺服器，只有 English、Español 和 Français，還沒有韓文版。更新 Nimbus 後，如果應用程式提示需要重新開啟 NNID 和 Miiverse，請再觸碰一次 **Turn everything on**。如果只想開啟 NNID 和 Miiverse，請觸碰 **NNID and Miiverse: Turn on**，而不是 **Turn everything on**。

## 7. 關閉功能或移除所有修補

功能開啟後，它的按鈕會顯示 **Turn off**。觸碰它，再觸碰 **Continue**，然後重新啟動主機，就只會關閉這個功能。**Remove all patches** 會關閉所有功能，並把原本的檔案放回去。從任天堂伺服器下載的系統應用程式會留在主機裡，不會顯示出來，也沒有害處。

關閉徽章後，如果主機目前的 NNID 和取得這些徽章時的 NNID 不同，HOME 選單會把已擺放的徽章全部取下。想保留擺放位置的話，請先用 Checkpoint 備份 ExtData `14D1`。

## 8. 遇到問題時

**HOME 選單無法啟動**  
關閉電源。按住 SELECT 開機，關閉 Enable game patching 並按 START，就會啟動未經修改的 HOME 選單。然後在應用程式中使用 Remove all patches。

**連 HOME 選單都進不去**  
把 SD 卡插入電腦，刪除 `luma/sysmodules/0004013000008002.ips`。

**全部開啟了，卻沒有任何變化**  
請檢查 Luma3DS 的那兩個設定（第 3 節）。應用程式的上螢幕會顯示它們是否已開啟。

**應用程式說 HOME 選單不是原版**  
自訂 HOME 選單是用 CIA 安裝的。請先依照第 2 節移除。

**應用程式說複製的檔案不是原版**  
請再執行一次 GodMode9 腳本（第 4 節）。如果仍然出現這個訊息，表示主機的系統應用程式已被替換，例如用 CIA 安裝的自訂 HOME 選單。請參閱第 2 節。

**應用程式說韓文字型不是原版**  
主機的韓文字型被其他字型覆蓋了，例如韓日合併字型。**Keep the current font** 會用現有字型製作網頁所需的文字，不會更動主機記憶體。**Restore the original font** 會從任天堂更新伺服器下載原版字型並覆蓋安裝（需要 Wi-Fi，測試功能）。還原前請備份 NAND 並充電，完成後請重新啟動主機。如果應用程式提示不要關閉電源，請保持開機並按下按鈕重新安裝字型。

**應用程式說已下載原版韓文字型**  
主機的韓文字型已被替換或無法讀取。應用程式會從任天堂伺服器把原版字型儲存到 SD 卡，不會更改主機內的字型。請再執行一次 GodMode9 腳本（第 4 節），然後在應用程式中再次觸碰同一個按鈕。

**GodMode9 顯示 Not found in this console**  
先啟動應用程式並觸碰 **NNID and Miiverse: Turn on**：它會安裝缺少的系統應用程式。然後再執行一次腳本。

**下載失敗**  
請檢查 Wi-Fi 和可用空間，再觸碰一次 Turn everything on。會從缺少的部分接著下載。

## 9. 實機測試環境

只在以下實機上測試過：

| 主機 | 系統版本 | Luma3DS | 測試內容 |
|---|---|---|---|
| 舊款 3DS（韓版） | 11.16.0-42K | 13.5 | **用這個應用程式本身**，經過 GodMode9 複製步驟和 Turn everything on 確認：主題、徽章、使用已有 ID 的 NNID 設定、Miiverse 和手繪。也確認了單獨開啟和關閉每個功能，以及 Remove all patches。EmuNAND 尚未在實機上測試 |

**其他環境都沒有在實機上測試過**。其他地區、機型和版本最多只在模擬器或模擬執行中試過。請先備份 SD 卡，並開一個 issue 告訴我們結果。1.1 版新增的自動修復只在電腦上測試過，還沒有在實機上測試。
