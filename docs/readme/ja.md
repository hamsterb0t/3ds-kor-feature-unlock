[English](../../README.md) · [한국어](ko.md) · **日本語** · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

# 3DS KOR Feature Unlock

韓国版の3DSには、テーマ、バッジ、ニンテンドーネットワークID(NNID)、Miiverseがありません。このアプリは、本体だけでこれらの機能を韓国語で使えるようにします。

**[手順つきガイド](../tutorial/ja.md)**: インストールと使いかたを画像つきで説明しています。アプリの表示は韓国語と英語です。

| メイン画面 | 完了 |
|---|---|
| ![Main page](../images/main-en.png) | ![Done](../images/done-en.png) |

韓国版3DSの実機で撮った画面です。IDとニックネームは隠してあります。

| HOMEメニューのMiiverse | テーマとバッジの設定 | Miiverseの起動画面 |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **本体設定のNNIDボタン** | **NNID設定** | **Miiverseのコミュニティ** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **[Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) やほかのHOMEメニュー改造、テーマパッチを先に取りのぞいてください。** 同じフォルダー(`luma/titles/000400300000A902`)を使うため競合し、HOMEメニューが起動しなくなることがあります。[そのプロジェクトのアンインストール手順](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-)に従ってください。以前にCIAでインストールしたことがある場合も同じです。

> [!IMPORTANT]
> **韓国版の本体では新しいIDを作れません。** 実機で試したところ、エラーコード022-5432と022-2402が出て失敗しました。先に [pretendo.network](https://pretendo.network/account/register) でPretendoのアカウントを作り、本体ではそのアカウントを登録してください。

> [!NOTE]
> **最初に一度だけGodMode9が必要です。** 実機では、アプリからHOMEメニューなど、ほかのシステムアプリのファイルを読み取れません。そのため、アプリは2つの手順から始まります。**Step 1: Get the system apps**(NNIDとMiiverse用)と、付属のスクリプトでファイルをコピーする方法を案内する **Step 2: GodMode9** です。スクリプトは本体メモリーを読み取るだけで、コピーはSDカードに書きこみます。この順番なら、GodMode9を使うのは一度だけです。くわしくはガイドの4番の項目をご覧ください。

## できること

- HOMEメニューの**テーマとバッジ**
- 本体設定の中の**ニンテンドーネットワークID設定**
- HOMEメニューの **Miiverse**(手書きもできます)。任天堂ではなく、ファンが運営する [Pretendo Network](https://pretendo.network) に接続します
- 必要なファイルは、GodMode9で一度コピーした自分の本体のファイルから、すべて本体上で作ります。足りないシステムアプリは、任天堂の公式更新サーバーから直接受け取ります
- 機能ごとにオン・オフのボタンがあります: **Themes**、**Badges**、**NNID and Miiverse**。**Turn everything on** で3つともオンになります
- **Remove all patches** のボタンひとつで、すべてのパッチを削除できます。先に別の改造が入っていた場合は、バックアップ用フォルダーに保管しておき、元に戻します

## インストールの流れ

1. 韓国版ファームウェア11.16.0-42Kの**韓国版**本体と、[Luma3DS](https://github.com/LumaTeam/Luma3DS) 13以降、[GodMode9](https://github.com/d0k3/GodMode9) 2.1.1以降が必要です。(SysNANDとLuma3DSのEmuNANDのどちらでもかまいません。アプリとGodMode9のスクリプトは、アプリを最後に起動したほうのNANDを使い、ほかのファームウェアでは停止します。ほかの地域から韓国版に変更した本体でも動作する見込みです。)
2. ほかのHOMEメニュー改造を取りのぞきます(上の注意をご覧ください)。
3. **Releases** からzipをダウンロードし、`3ds` と `gm9` をSDカードのルート(いちばん上)にコピーします。
4. SELECTを押しながら電源を入れ、**Enable game patching** と **Enable loading external FIRMs and modules** をオンにしてSTARTを押します。
5. NNIDとMiiverseを使う場合: ウェブサイトでPretendoのアカウントを作り、[Nimbus](https://github.com/PretendoNetwork/nimbus) をインストールして一度起動します。
6. Homebrew Launcherから **3DS KOR Feature Unlock** を開きます。NNIDとMiiverseを使う場合は **Step 1: Get the system apps** をタッチします。任天堂の更新サーバーから最大32 MBをダウンロードします。(アメリカ版の本体設定も受け取りますが、NNIDボタンのある上画面のバナーを使うためにSDカードへファイルとして保存するだけです。インストールはせず、コピーが終わるとファイルは削除されます。)テーマとバッジだけなら、この手順は不要です。
7. 本体のファイルを一度コピーします。STARTを押しながら電源を入れてGodMode9を選び、HOMEを押してから **Scripts...** › **kor-feature-unlock** を選びます。終わったら電源を切ります。
8. もう一度アプリを開き、**Turn everything on** を選びます。**Themes: Turn on**、**Badges: Turn on**、**NNID and Miiverse: Turn on** のボタンで、機能をひとつずつオンにすることもできます。そのあと本体を再起動します。

## 変更される内容

| 場所 | 内容 | **Remove all patches** のあと |
|---|---|---|
| SDカード、`luma/` | HOMEメニュー、本体設定、Miiverse用のパッチと韓国語の文章 | 削除され、以前のファイルが元に戻る |
| SDカード、`3ds/kor-feature-unlock/source` | GodMode9のスクリプトが作った、本体のファイルのコピー | 残る。不要ならフォルダーを削除してもよい |
| 本体メモリー(NAND)、NNIDとMiiverseを使う場合のみ | アメリカ版本体の小さなシステムアプリ最大7個。任天堂の署名つきで、無改造 | 残る。画面には表示されず、害もない |

HOMEメニューが起動しないときは、SELECTを押しながら電源を入れ、**Enable game patching** をオフにしてSTARTを押してください。本体がHOMEメニューまでたどり着かないときは、PCで `luma/sysmodules/0004013000008002.ips` を削除してください。

## 実機テストの環境

| 本体 | 本体バージョン | Luma3DS | 確認した内容 |
|---|---|---|---|
| 旧型3DS(韓国版) | 11.16.0-42K | 13.5 | SysNAND上の**このアプリ自体**で確認: Step 1、GodMode9 2.1.1でのコピー手順、**Turn everything on**。テーマ、バッジ、作成済みのIDを使うNNID設定、Miiverseと手書き(Nimbus 2.2.0、GYTB 1.0を使用)。機能ごとのボタンでのオン・オフと **Remove all patches** も確認しました |

アプリの画面の文章は、このテストのあとに見直しました。新しい文章はエミュレーターでのみ確認しています。

**これ以外の環境は実機でテストしていません。** たとえば次のものです。

- EmuNAND、ほかの地域から韓国版に変更した本体、韓国版ではないファームウェアで停止する動作。この3つは、GodMode9のスクリプトだけをPC上のシミュレーションで動かしました
- New 3DSと2DSの各機種、ほかの本体バージョンやLuma3DSのバージョン
- ゲームの中からのMiiverseへの投稿

SDカードをバックアップし、できればNANDもバックアップしてください。使ってみた結果は、issueで教えてください。

## 任天堂のファイルは含まれていません

このリポジトリにも配布ファイルにも、任天堂のプログラム、画像、フォントは入っていません。(画面写真は、本体での見えかたを示すためのものです。)`data/kit.bin` に入っているのは、自作の韓国語の文章とコードの変更、そして本体のファイルのどの部分をコピーするかの一覧です。元のファイルは使う前に、作ったファイルは作ったあとに、すべて検査します。アプリが作ったファイルや `3ds/kor-feature-unlock/source` のコピーを配布したり、issueに添付したりしないでください。

## しくみ

韓国版の本体でこれらの機能が隠れている理由、それぞれのパッチが変える部分、任天堂のファイルを含めずにファイルを作る方法を説明しています。

**[しくみを読む](../how-it-works/ja.md)**

## 開発者向け

[docs/BUILD.md](../BUILD.md)(英語)をご覧ください。

| フォルダー | 内容 |
|---|---|
| `source/` | アプリ |
| `data/` | ファイルを作るためのルールと韓国語の文章 |
| `gm9/` | 本体のファイルをコピーするGodMode9用スクリプト。`tools/make_gm9.py` で作成 |
| `tools/` | ルールの作成、配布ファイルの作成 |
| `tests/` | PCで動かすテスト |

## ライセンス

[MIT License](../../LICENSE)。ライブラリにはそれぞれのライセンスがあります: [THIRD_PARTY.md](../../THIRD_PARTY.md)。

非公式のファンプロジェクトです。任天堂やPretendoが制作・サポートするものではありません。ニンテンドー3DSとMiiverseは任天堂の商標です。自己責任で使い、バックアップを取っておいてください。
