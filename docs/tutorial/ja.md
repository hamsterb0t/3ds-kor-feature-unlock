# 3DS KOR Feature Unlock

[한국어](ko.md) · [English](en.md) · **日本語** · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

韓国版の3DSには、テーマ、バッジ、ニンテンドーネットワークID(NNID)、Miiverseがありません。このアプリは、本体だけでこれらの機能を韓国語で使えるようにします。

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- HOMEメニューの**テーマとバッジ**
- 本体設定の中の**ニンテンドーネットワークID設定**
- HOMEメニューの**Miiverse**(手書きも可)。任天堂ではなく、ファンが運営するPretendo Networkにつながります
- PCは不要。本体にあるファイルからすべて作り、足りないシステムアプリは任天堂の公式更新サーバーから受け取ります
- 機能ごとにオン・オフでき、ボタンひとつですべてのパッチを削除できます

## 1. 必要なもの

- **韓国版**の3DSまたは2DS。ほかの地域の本体では、アプリは何も変更しません
- **Luma3DS 13以降**(カスタムファームウェア)。まだの場合は先に [3ds.hacks.guide](https://3ds.hacks.guide/) の手順で導入してください
- **GodMode9**(`luma/payloads` の中)。[3ds.hacks.guide](https://3ds.hacks.guide/) の手順で導入していれば、すでに入っています
- 最新の本体バージョン(11.16.0-42K)
- SDカードの空き容量 24 MB
- NNIDとMiiverseも使う場合: Wi-Fi、本体保存メモリーの空き 約36 MB、[Nimbus](https://github.com/PretendoNetwork/nimbus/releases)、Pretendoのアカウント

## 2. ほかのHOMEメニュー改造を先に取りのぞく

**[Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) やほかの韓国版用テーマパッチを使っていますか。始める前に取りのぞいてください。** それらもこのアプリも、同じフォルダー `luma/titles/000400300000A902` を使います。いっしょに使うと競合して、HOMEメニューが起動しなくなることがあります。

1. そのプロジェクトのページの [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) を開きます。
2. 通常の方法: 自分でコピーした `luma/titles/000400300000A902` フォルダーを削除します。
3. 以前CIAでインストールした場合は、そのページのCIAの手順に従います。この場合、元のHOMEメニューに戻せるのはGodMode9のスクリプトだけです。

取りのぞくのを忘れても、アプリがほかの改造のファイルを見つけて知らせます。そのまま続けると、アプリはそのファイルを `3ds/kor-feature-unlock/backup` に移し、その改造をオフにします。**Remove all patches** をタッチすると、その改造も元に戻ります。

![ほかのHOMEメニュー改造を先に取りのぞく](../images/warning-en.png)

## 3. アプリのコピーとLuma3DSの設定

1. 本体の電源を切り、SDカードをPCに入れます。Releasesページから `3ds-kor-feature-unlock-v1.4.zip` をダウンロードして解凍し、`3ds` フォルダーと `gm9` フォルダーをSDカードの一番上(ルート)にコピーします。
2. SDカードを本体に戻し、**SELECTを押したまま**電源を入れます。
3. Luma3DSのメニューで **Enable game patching** と **Enable loading external FIRMs and modules** をオンにし、STARTで保存します。

## 4. 最初に一度だけ: システムアプリを受け取り、次にGodMode9

実機では、アプリがHOMEメニューなどほかのシステムアプリのファイルを読むことはできません。そこで、GodMode9を使ってこれらのファイルをSDカードに一度だけコピーします。コピーが終わるまで、アプリにはこの項目のボタンだけが表示されます。次の手順を順番どおりに進めれば、GodMode9の起動は一度だけで済みます。

![Step 1: Get the system apps](../images/prep-en.png)

1. Homebrew Launcherを開き、**3DS KOR Feature Unlock** を起動します。NNIDとMiiverseも使う場合は **Step 1: Get the system apps**、続けて **Continue** をタッチします。アプリが任天堂のサーバーからシステムアプリを最大32 MB受け取ってインストールします(Wi-Fiが必要)。テーマとバッジだけなら、この手順は飛ばしてかまいません。
2. アプリを終了します。電源を切ります。**STARTを押したまま**電源を入れ、Luma3DSのメニューで **GodMode9** を選びます。
3. **HOMEボタン**を押し、**Scripts...**、**kor-feature-unlock** の順に選んでAで確定します。
4. GodMode9がSDカードへの書きこみ許可を求めてきたら、画面に表示されるボタンを順に押します。このスクリプトに、本体メモリー(SysNAND)への書きこみ許可は必要ありません。それを求められた場合はキャンセルしてください。
5. **Done.** と出たらAを押します。もう一度HOMEボタンを押し、**Poweroff system** を選んで電源を切ります。
6. 電源を入れてアプリを起動します。これで、5番と6番の項目のボタンが表示されます。

![最初に一度だけ: システムアプリを受け取り、次にGodMode9](../images/gm9-en.png)

スクリプトは本体メモリーを読むだけです。コピー(約7 MB)は、SDカードの `3ds/kor-feature-unlock/source` に書きこまれます。アプリは、コピーされたファイルを使う前に、ひとつずつオリジナルと同じかどうかを確認します。

手順1のシステムアプリの受け取りを飛ばした場合は、あとでNNIDとMiiverseをオンにするときに、アプリがシステムアプリをインストールします。そのあと、スクリプトをもう一度実行するよう求められます。本体を更新したときも、スクリプトをもう一度実行してください。

アプリとスクリプトは、韓国版のファームウェアでのみ動作します。EmuNANDを使っている場合は、スクリプトを実行する前に、EmuNAND上でアプリを一度起動してください。そうすると、スクリプトはEmuNANDからコピーします。ほかの地域から韓国版に変更した本体でも動作する見込みです。SysNANDとEmuNANDは同じ `luma` フォルダーを使います。NNIDとMiiverseを使う場合は、SysNANDも最新のシステムバージョンにしておいてください。古いバージョンだと、このパッチのためにSysNANDが起動しないことがあります。アメリカ版の本体設定はインストールしません。アプリはバナーのためだけにそれをファイルとしてSDカードに保存し、コピーが終わるとそのファイルを削除します。

## 5. テーマとバッジをオンにする

1. Homebrew Launcherを開き、**3DS KOR Feature Unlock** を起動します。
2. **Themes: Turn on** をタッチし、**Continue** をタッチします。数秒で終わります。バッジも **Badges: Turn on** で同じようにオンにします。
3. **Restart the console** をタッチします。
4. HOMEメニュー左上の設定を開くと、テーマのメニューが追加されています。

任天堂のテーマショップは終了しています。テーマは [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) で、バッジは [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases) で、自分で入れてください。GYTBを使うには、本体にニンテンドーネットワークIDが登録されている必要があります。

## 6. NNIDとMiiverseもすべてオンにする

> **韓国版の本体では新しいIDを作れません。** 実機で試したところ、エラーコード022-5432と022-2402が出て失敗しました。アカウントはウェブサイト [pretendo.network](https://pretendo.network/account/register) で作り、本体では登録だけを行ってください。

1. [pretendo.network](https://pretendo.network/account/register) でPretendoのアカウントを作ります。必ず自分で作り、パスワードはだれにも教えないでください。
2. [Nimbus](https://github.com/PretendoNetwork/nimbus/releases) をインストールして一度起動し、**Pretendo** を選んで、処理が終わるまで待ちます。
3. **3DS KOR Feature Unlock** を起動し、**Turn everything on**、**Continue** の順にタッチします。
4. 待ちます。数分かかります。電源を切らないでください。
5. **Restart the console** をタッチします。
6. 本体設定を開いてニンテンドーネットワークIDのボタンをタッチし、`만들어 둔 ID 등록`(作成済みのIDを登録)を選んで自分のアカウントを入力します。
7. HOMEメニューの緑色のアイコンからMiiverseを開きます。

**アカウントを登録するときやMiiverseを開くときにエラー022-5432が出る場合**は、次の方法を試してください。Nimbusで**Nintendo**に切り替え、ニンテンドーeショップを一度開きます。eショップでエラーが出てもかまいません。そのあとNimbusで**Pretendo**に戻し、もう一度ログインします。この方法で解決した人がいます。

設定中に表示される利用規約は、Pretendoのサーバーから送られてきます。言語はEnglish、Español、Françaisだけで、韓国語版はまだありません。Nimbusを更新したあと、アプリにNNIDとMiiverseをもう一度オンにするよう表示されたら、**Turn everything on** をもう一度タッチしてください。NNIDとMiiverseだけをオンにするときは、**Turn everything on** の代わりに **NNID and Miiverse: Turn on** をタッチします。

## 7. 機能をオフにする・すべてのパッチを削除する

オンになっている機能のボタンには **Turn off** と表示されます。そのボタンをタッチしてから **Continue** をタッチし、本体を再起動すると、その機能だけがオフになります。**Remove all patches** をタッチすると、すべての機能がオフになり、以前のファイルが元に戻ります。任天堂のサーバーから受け取ったシステムアプリは本体に残りますが、画面には表示されず、害もありません。

バッジをオフにしたとき、本体のNNIDがバッジを受け取ったNNIDと違うと、HOMEメニューは貼ってあるバッジをすべてはがします。配置を残したい場合は、先にCheckpointでExtData `14D1` をバックアップしてください。

## 8. うまくいかないとき

**HOMEメニューが起動しない**  
電源を切ります。SELECTを押したまま電源を入れ、Enable game patching をオフにしてSTARTを押すと、元のHOMEメニューが起動します。そのあと、アプリで Remove all patches をタッチしてください。

**本体がHOMEメニューまでたどり着かない**  
SDカードをPCに入れ、`luma/sysmodules/0004013000008002.ips` を削除してください。

**オンにしたのに何も変わらない**  
Luma3DSの2つの設定(3番)がオンになっているか確認してください。設定の状態はアプリの上画面に表示されます。

**HOMEメニューがオリジナルではないと表示される**  
カスタムHOMEメニューがCIAで入っています。2番の項目を見て、先に取りのぞいてください。

**コピーしたファイルがオリジナルではないと表示される**  
GodMode9のスクリプトをもう一度実行してください(4番)。それでも表示される場合は、本体のシステムアプリが置きかえられています(たとえば、CIAで入れたカスタムHOMEメニュー)。2番を見てください。

**韓国語フォントがオリジナルではないと表示される**  
韓国語と日本語を合わせたフォントなど、別のフォントが本体の韓国語フォントに上書きされています。**Keep the current font** は、今あるフォントからWebページ用の文字を作ります。本体メモリーには書きこみません。**Restore the original font** は、任天堂の更新サーバーからオリジナルをダウンロードして上書きします(Wi-Fiが必要、試験的な機能)。その前にNANDをバックアップして充電し、終わったら本体を再起動してください。電源を切らないようにと表示されたら、電源を入れたままボタンを押して、フォントをもう一度インストールしてください。

**オリジナルの韓国語フォントをダウンロードしたと表示される**  
本体の韓国語フォントが置きかえられているか、読みこめません。アプリが任天堂のサーバーからオリジナルをSDカードに保存します。本体のフォントは変わりません。GodMode9のスクリプトをもう一度実行し(4番)、アプリで同じボタンをもう一度タッチしてください。

**GodMode9に Not found in this console と出る**  
まずアプリを起動して **NNID and Miiverse: Turn on** をタッチします。足りないシステムアプリがインストールされます。そのあと、スクリプトをもう一度実行してください。

**ダウンロードに失敗する**  
Wi-Fiと空き容量を確認し、Turn everything on をもう一度タッチしてください。足りない分から続きを受け取ります。

## 9. 実機テストの環境

実機でのテストは次の環境だけで行いました。

| 本体 | 本体バージョン | Luma3DS | 確認した内容 |
|---|---|---|---|
| 旧型3DS(韓国版) | 11.16.0-42K | 13.5 | **このアプリ自体で**、GodMode9のコピー手順と Turn everything on を経て確認: テーマ、バッジ、作成済みのIDを使うNNID設定、Miiverseと手書き。機能ごとにオン・オフする操作と Remove all patches も確認しました。EmuNANDは実機で試していません |

**これ以外の環境は実機でテストしていません。** ほかの地域・機種・バージョンは、エミュレーターやシミュレーションで試しただけか、未確認です。先にSDカードをバックアップしてください。使ってみた結果は、issueで教えてください。バージョン1.1で追加した自動修復は、PCでのみテストしました。実機ではまだテストしていません。
