# 3DS KOR Feature Unlock

[한국어](ko.md) · [English](en.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · **Deutsch** · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

Koreanische 3DS-Systeme haben keine Designs, keine Marken (Badges), keine Nintendo Network ID und kein Miiverse. Diese App schaltet diese Funktionen direkt auf dem System frei, mit koreanischen Texten.

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- **Designs und Marken** im HOME-Menü
- **Einstellungen für die Nintendo Network ID** in den Systemeinstellungen
- **Miiverse** im HOME-Menü, mit Zeichenfunktion. Es verbindet sich mit dem von Fans betriebenen Pretendo Network, nicht mit Nintendo
- Kein PC nötig. Die App baut alles aus den Dateien deines eigenen Systems und holt fehlende System-Apps vom offiziellen Update-Server von Nintendo
- Jede Funktion lässt sich einzeln ein- und ausschalten, und eine Schaltfläche entfernt alle Patches auf einmal

## 1. Was du brauchst

- Einen **koreanischen** 3DS oder 2DS. Systeme anderer Regionen ändert die App nicht
- **Luma3DS 13 oder neuer** (Custom Firmware). Falls noch nicht vorhanden, folge zuerst [3ds.hacks.guide](https://3ds.hacks.guide/)
- **GodMode9** in `luma/payloads`. Wenn du [3ds.hacks.guide](https://3ds.hacks.guide/) gefolgt bist, hast du es bereits
- Die neueste Systemversion (11.16.0-42K)
- 24 MB freien Platz auf der SD Card
- Für NNID und Miiverse zusätzlich: WLAN, etwa 36 MB freien Platz im Systemspeicher, [Nimbus](https://github.com/PretendoNetwork/nimbus/releases) und ein Pretendo-Konto

## 2. Andere HOME-Menü-Mods zuerst entfernen

**Benutzt du [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) oder einen anderen Design-Patch für koreanische Systeme? Entferne ihn, bevor du anfängst.** Beide benutzen denselben Ordner, `luma/titles/000400300000A902`. Zusammen geraten sie in Konflikt, und das HOME-Menü startet dann möglicherweise nicht mehr.

1. Öffne [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) auf der Seite des Projekts.
2. Übliche Methode: Lösche den Ordner `luma/titles/000400300000A902`, den du kopiert hast.
3. Wenn du ihn früher als CIA installiert hast, folge dem CIA-Teil dieser Seite. In diesem Fall kann nur ein GodMode9-Skript das originale HOME-Menü wiederherstellen.

Falls du es vergisst, bemerkt die App die fremden Dateien und warnt dich. Machst du weiter, verschiebt sie diese nach `3ds/kor-feature-unlock/backup` und schaltet den Mod damit ab. Mit **Remove all patches** kommt er zurück.

![Andere HOME-Menü-Mods zuerst entfernen](../images/warning-en.png)

## 3. App kopieren und Luma3DS einstellen

1. Schalte das System aus und stecke die SD Card in den PC. Lade `3ds-kor-feature-unlock-v1.4.zip` von der Releases-Seite herunter, entpacke es und kopiere die Ordner `3ds` und `gm9` in das Hauptverzeichnis der SD Card.
2. Setze die SD Card wieder ein. **Halte SELECT gedrückt**, während du das System einschaltest.
3. Aktiviere im Luma3DS-Menü **Enable game patching** und **Enable loading external FIRMs and modules** und drücke START zum Speichern.

## 4. Beim ersten Mal: System-Apps, dann GodMode9

Ein echtes System lässt Apps nicht die Dateien anderer System-Apps lesen, etwa die des HOME-Menüs. Deshalb kopiert GodMode9 sie einmalig auf die SD Card. Bis dahin zeigt die App nur die Schaltflächen dieses Abschnitts. Wenn du die Schritte in dieser Reihenfolge ausführst, brauchst du GodMode9 nur ein einziges Mal.

![Step 1: Get the system apps](../images/prep-en.png)

1. Öffne den Homebrew Launcher und starte **3DS KOR Feature Unlock**. Für NNID und Miiverse tippe auf **Step 1: Get the system apps** und dann auf **Continue**: Die App lädt bis zu 32 MB System-Apps von Nintendos Server herunter und installiert sie (WLAN nötig). Wenn du nur Designs und Marken willst, kannst du diesen Schritt überspringen.
2. Beende die App. Schalte das System aus. **Halte START gedrückt**, während du es einschaltest, und wähle im Luma3DS-Menü **GodMode9**.
3. Drücke den **HOME-Button** und wähle **Scripts...**, dann **kor-feature-unlock**. Bestätige mit A.
4. Wenn GodMode9 um die Erlaubnis bittet, auf die SD Card zu schreiben, drücke die angezeigten Tasten. Das Skript braucht nie die Erlaubnis, in den Systemspeicher (SysNAND) zu schreiben: Wenn GodMode9 danach fragt, brich ab.
5. Wenn **Done.** erscheint, drücke A. Drücke noch einmal den HOME-Button und wähle **Poweroff system**.
6. Schalte das System ein und starte die App. Jetzt zeigt sie die Schaltflächen der Abschnitte 5 und 6.

![Beim ersten Mal: System-Apps, dann GodMode9](../images/gm9-en.png)

Das Skript liest den Systemspeicher nur aus. Es schreibt etwa 7 MB Kopien nach `3ds/kor-feature-unlock/source` auf der SD Card. Die App vergleicht jede Kopie mit dem Original, bevor sie sie benutzt.

Wenn du die System-Apps überspringst und NNID und Miiverse erst später einschaltest, installiert die App sie zu diesem Zeitpunkt und bittet dich, das Skript noch einmal auszuführen. Nach einem Systemupdate musst du das Skript ebenfalls noch einmal ausführen. 

App und Skript funktionieren nur mit der koreanischen Firmware. Wenn du eine EmuNAND benutzt, starte die App vor dem Skript einmal in der EmuNAND. Dann kopiert das Skript aus der EmuNAND. Eine Konsole, die auf die koreanische Region umgestellt wurde, sollte auch funktionieren. SysNAND und EmuNAND benutzen denselben Ordner `luma`. Halte für NNID und Miiverse auch die SysNAND auf der neuesten Systemversion: Eine ältere startet mit diesen Patches möglicherweise nicht. Die US-Systemeinstellungen werden nicht installiert. Die App speichert sie nur wegen ihres Banners als Datei auf der SD Card und löscht diese Datei nach dem Kopieren.

## 5. Designs und Marken

1. Öffne den Homebrew Launcher und starte **3DS KOR Feature Unlock**.
2. Tippe auf **Themes: Turn on**, dann auf **Continue**. Es dauert ein paar Sekunden. Für Marken gehst du genauso mit **Badges: Turn on** vor.
3. Tippe auf **Restart the console**.
4. Öffne die HOME-Menü-Einstellungen (oben links). Dort gibt es jetzt das Design-Menü.

Der Design-Shop von Nintendo ist geschlossen. Eigene Designs bringst du mit [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) auf das System, eigene Marken mit [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases). GYTB braucht eine verknüpfte Nintendo Network ID.

## 6. Alles einschalten, mit NNID und Miiverse

> **Auf einem koreanischen System kannst du keine neue ID erstellen.** Bei einem Versuch auf einem echten System erschienen die Fehlercodes 022-5432 und 022-2402. Erstelle das Konto auf der Website [pretendo.network](https://pretendo.network/account/register) und verknüpfe es auf dem System nur noch.

1. Erstelle ein Pretendo-Konto auf [pretendo.network](https://pretendo.network/account/register). Mach das selbst und gib dein Passwort niemals weiter.
2. Installiere [Nimbus](https://github.com/PretendoNetwork/nimbus/releases), starte es einmal, wähle **Pretendo** und warte, bis es fertig ist.
3. Starte **3DS KOR Feature Unlock** und tippe auf **Turn everything on**, dann auf **Continue**.
4. Warte. Das dauert ein paar Minuten. Schalte das System nicht aus.
5. Tippe auf **Restart the console**.
6. Öffne die Systemeinstellungen, tippe auf die Schaltfläche für die Nintendo Network ID, wähle `만들어 둔 ID 등록` (vorhandene ID verknüpfen) und gib deine Kontodaten ein.
7. Öffne Miiverse über das grüne Symbol im HOME-Menü.

**Wenn beim Verknüpfen des Kontos oder beim Öffnen von Miiverse der Fehler 022-5432 erscheint,** versuche Folgendes: Wechsle in Nimbus zu **Nintendo** und öffne einmal den Nintendo eShop. Eine Fehlermeldung im eShop spielt keine Rolle. Wechsle dann in Nimbus zurück zu **Pretendo** und melde dich erneut an. Bei einem Nutzer hat das geholfen.

Die Nutzungsvereinbarung, die bei der Einrichtung erscheint, kommt vom Pretendo-Server. Es gibt sie in den Sprachen English, Español und Français, aber noch nicht auf Koreanisch. Nach einem Update von Nimbus meldet die App möglicherweise, dass NNID und Miiverse neu eingeschaltet werden müssen: Tippe dann noch einmal auf **Turn everything on**. Um nur NNID und Miiverse einzuschalten, tippe statt auf **Turn everything on** auf **NNID and Miiverse: Turn on**.

## 7. Funktionen ausschalten oder alle Patches entfernen

Ist eine Funktion eingeschaltet, zeigt ihre Schaltfläche **Turn off**. Tippe darauf, dann auf **Continue**, und starte das System neu: Nur diese Funktion wird ausgeschaltet. **Remove all patches** schaltet alles aus und bringt deine früheren Dateien zurück. Die System-Apps vom Nintendo-Server bleiben im System. Diese Apps werden nirgends angezeigt und schaden nicht.

Wenn die Marken ausgeschaltet sind und die NNID des Systems nicht die ist, mit der die Marken geholt wurden, nimmt das HOME-Menü alle platzierten Marken ab. Sichere vorher die ExtData `14D1` mit Checkpoint, wenn du deine Anordnung behalten willst.

## 8. Wenn etwas nicht klappt

**Das HOME-Menü startet nicht**  
Schalte das System aus. Halte beim Einschalten SELECT gedrückt, schalte Enable game patching aus und drücke START. Das HOME-Menü startet dann ohne Änderungen. Benutze danach Remove all patches in der App.

**Das System kommt nicht einmal bis zum HOME-Menü**  
Stecke die SD Card in einen PC und lösche `luma/sysmodules/0004013000008002.ips`.

**Alles ist eingeschaltet, aber nichts hat sich geändert**  
Prüfe die beiden Einstellungen von Luma3DS aus Abschnitt 3. Die App zeigt auf dem oberen Bildschirm, ob sie eingeschaltet sind.

**Die App meldet, das HOME-Menü sei nicht das Original**  
Ein eigenes HOME-Menü wurde als CIA installiert. Entferne es zuerst (siehe Abschnitt 2).

**Die App meldet, eine kopierte Datei sei nicht das Original**  
Führe das GodMode9-Skript noch einmal aus (Abschnitt 4). Bleibt die Meldung, wurde eine System-App ersetzt, zum Beispiel durch ein eigenes HOME-Menü, das als CIA installiert wurde. Siehe Abschnitt 2.

**Die App meldet, die koreanische Schrift sei nicht das Original**  
Über die koreanische Schrift der Konsole wurde eine andere installiert, zum Beispiel eine kombinierte koreanisch-japanische. **Keep the current font** erstellt die Zeichen für Webseiten aus der vorhandenen Schrift und lässt den Systemspeicher unberührt. **Restore the original font** lädt Nintendos Schrift vom Update-Server und installiert sie darüber (WLAN nötig, Testfunktion). Sichere vorher den NAND und lade die Konsole auf; starte sie danach neu. Meldet die App, dass der Strom nicht ausgeschaltet werden darf, lass die Konsole an und drücke die Schaltfläche, um die Schrift erneut zu installieren.

**Die App meldet, sie habe die originale koreanische Schrift heruntergeladen**  
Die koreanische Schrift der Konsole wurde ersetzt oder ist nicht lesbar. Die App speichert das Original von Nintendos Server auf der SD Card. Die Schrift in der Konsole bleibt, wie sie ist. Führe das GodMode9-Skript noch einmal aus (Abschnitt 4) und tippe in der App wieder auf dieselbe Schaltfläche.

**GodMode9 meldet „Not found in this console“**  
Starte zuerst die App und tippe auf **NNID and Miiverse: Turn on**. Die App installiert dann die fehlenden System-Apps. Führe danach das Skript noch einmal aus.

**Der Download schlägt fehl**  
Prüfe WLAN und freien Speicherplatz und tippe noch einmal auf Turn everything on. Die App macht mit dem weiter, was noch fehlt.

## 9. Getestete Systeme

Getestet wurde nur auf diesen echten Systemen:

| System | Systemversion | Luma3DS | Was getestet wurde |
|---|---|---|---|
| Älterer 3DS (Korea) | 11.16.0-42K | 13.5 | **Mit der App selbst** getestet, einschließlich des Kopierschritts in GodMode9 und Turn everything on: Designs, Marken, NNID-Einstellungen mit vorhandener ID, Miiverse mit Zeichenfunktion. Ebenfalls getestet: jede Funktion einzeln ein- und ausschalten und Remove all patches. Eine EmuNAND wurde auf keinem echten System ausprobiert |

**Alles andere wurde nicht auf einem echten System getestet.** Andere Regionen, Modelle und Versionen wurden höchstens im Emulator oder in einer Simulation ausprobiert. Sichere zuerst die SD Card und berichte uns in einem Issue, wie es gelaufen ist. Die automatische Reparatur aus Version 1.1 wurde nur am PC getestet, nicht auf einem System.
