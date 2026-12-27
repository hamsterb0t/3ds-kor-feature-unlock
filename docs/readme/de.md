[English](../../README.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · **Deutsch** · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

# 3DS KOR Feature Unlock

Koreanische 3DS-Systeme haben keine Designs, keine Marken (Badges), keine Nintendo Network ID und kein Miiverse. Diese App schaltet diese Funktionen direkt auf dem System frei, mit koreanischen Texten.

**[Schritt-für-Schritt-Anleitung](../tutorial/de.md)**: Installation und Benutzung, mit Bildern. Die App selbst gibt es auf Koreanisch und Englisch.

| Hauptseite | Fertig |
|---|---|
| ![Main page](../images/main-en.png) | ![Done](../images/done-en.png) |

Aufgenommen auf einem echten koreanischen 3DS. ID und Nickname sind verdeckt:

| Miiverse im HOME-Menü | Einstellungen für Designs und Marken | Miiverse beim Start |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **NNID-Schaltfläche in den Systemeinstellungen** | **NNID-Einstellungen** | **Miiverse-Communitys** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **Entferne zuerst [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) und andere HOME-Menü-Mods oder Design-Patches.** Sie benutzen denselben Ordner (`luma/titles/000400300000A902`). Dadurch geraten sie in Konflikt, und das HOME-Menü startet möglicherweise nicht mehr. Folge der [Deinstallationsanleitung dieses Projekts](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-), auch wenn du es früher einmal als CIA installiert hast.

> [!IMPORTANT]
> **Auf einem koreanischen System kannst du keine neue ID erstellen.** Auf unserem System erschienen dabei die Fehlercodes 022-5432 und 022-2402. Erstelle zuerst ein Pretendo-Konto auf [pretendo.network](https://pretendo.network/account/register) und verknüpfe es dann auf dem System.

> [!NOTE]
> **Beim ersten Mal brauchst du einmal GodMode9.** Auf einem echten System können Apps die Dateien anderer System-Apps wie des HOME-Menüs nicht lesen. Deshalb beginnt die App mit zwei Schritten: **Step 1: Get the system apps** (für NNID und Miiverse) und **Step 2: GodMode9**, wo gezeigt wird, wie du die Dateien mit dem beiliegenden Skript kopierst. Das Skript liest den Systemspeicher nur aus und schreibt die Kopien auf die SD Card. In dieser Reihenfolge brauchst du GodMode9 nur einmal. Siehe Abschnitt 4 der Anleitung.

## Funktionen

- **Designs und Marken** im HOME-Menü
- **Einstellungen für die Nintendo Network ID** in den Systemeinstellungen
- **Miiverse** im HOME-Menü, mit Zeichenfunktion. Es verbindet sich mit dem von Fans betriebenen [Pretendo Network](https://pretendo.network), nicht mit Nintendo
- Alles wird auf deinem System aus dessen eigenen Dateien erstellt, die du einmal mit GodMode9 kopierst. Fehlende System-Apps kommen direkt vom offiziellen Update-Server von Nintendo
- Jede Funktion hat ihre eigene Schaltfläche zum Ein- und Ausschalten: **Themes**, **Badges**, **NNID and Miiverse**. **Turn everything on** schaltet alle drei ein
- **Remove all patches** entfernt alle Patches mit einer Schaltfläche. War ein anderer Mod im Weg, wird er in einem Sicherungsordner aufbewahrt und dabei wiederhergestellt

## Installation in Kürze

1. Du brauchst ein **koreanisches** System mit der koreanischen Firmware 11.16.0-42K, [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 oder neuer und [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 oder neuer. (SysNAND oder eine EmuNAND von Luma3DS: App und GodMode9-Skript benutzen die NAND, auf der die App zuletzt gestartet wurde, und brechen bei jeder anderen Firmware ab. Eine Konsole, die auf die koreanische Region umgestellt wurde, sollte auch funktionieren.)
2. Entferne andere HOME-Menü-Mods (siehe oben).
3. Lade die Zip-Datei unter **Releases** herunter und kopiere `3ds` und `gm9` ins Hauptverzeichnis der SD Card.
4. Halte beim Einschalten SELECT gedrückt, aktiviere **Enable game patching** und **Enable loading external FIRMs and modules** und drücke START.
5. Für NNID und Miiverse: Erstelle auf der Website ein Pretendo-Konto, installiere [Nimbus](https://github.com/PretendoNetwork/nimbus) und starte es einmal.
6. Öffne **3DS KOR Feature Unlock** im Homebrew Launcher. Für NNID und Miiverse tippe auf **Step 1: Get the system apps**: Die App lädt bis zu 32 MB vom Update-Server von Nintendo herunter (auch die US-Systemeinstellungen. Sie werden wegen ihres Banners mit der NNID-Schaltfläche auf dem oberen Bildschirm nur als Datei auf der SD Card gespeichert, nie installiert und nach dem Kopieren gelöscht). Wenn du nur Designs und Marken willst, überspringe diesen Schritt.
7. Kopiere einmal die Dateien des Systems: Halte beim Einschalten START gedrückt, wähle GodMode9, drücke HOME und wähle dann **Scripts...** › **kor-feature-unlock**. Schalte das System danach aus.
8. Öffne die App wieder und wähle **Turn everything on**, oder schalte einzelne Funktionen mit **Themes: Turn on**, **Badges: Turn on** und **NNID and Miiverse: Turn on** ein. Starte das System danach neu.

## Was geändert wird

| Ort | Inhalt | Nach **Remove all patches** |
|---|---|---|
| SD Card, `luma/` | Patches und koreanische Texte für HOME-Menü, Systemeinstellungen und Miiverse | werden entfernt, deine früheren Dateien werden wiederhergestellt |
| SD Card, `3ds/kor-feature-unlock/source` | Kopien der eigenen Dateien des Systems, erstellt vom GodMode9-Skript | bleiben. Du kannst den Ordner löschen |
| Systemspeicher (NAND), nur mit NNID und Miiverse | bis zu sieben kleine System-Apps des US-Systems, unverändert und von Nintendo signiert | bleiben. Sie werden nirgends angezeigt und schaden nicht |

Wenn das HOME-Menü nicht startet: Halte beim Einschalten SELECT gedrückt, schalte **Enable game patching** aus und drücke START. Kommt das System nicht einmal bis zum HOME-Menü, lösche am PC `luma/sysmodules/0004013000008002.ips`.

## Testumgebung

| System | Systemversion | Luma3DS | Was getestet wurde |
|---|---|---|---|
| Älterer 3DS (Korea) | 11.16.0-42K | 13.5 | **Die App selbst** auf der SysNAND: Step 1, der Kopierschritt in GodMode9 2.1.1 und **Turn everything on**; Designs, Marken, NNID-Einstellungen mit vorhandener ID, Miiverse mit Zeichenfunktion (mit Nimbus 2.2.0 und GYTB 1.0). Außerdem jede Funktion einzeln über ihre Schaltfläche ein- und ausschalten und **Remove all patches** |

Die Texte der App wurden nach diesen Tests überarbeitet. Die neuen Texte wurden nur in einem Emulator geprüft.

**Alles andere wurde nicht auf einem echten System getestet.** Dazu gehören:

- eine EmuNAND, eine auf die koreanische Region umgestellte Konsole und der Abbruch bei einer nicht koreanischen Firmware. Dafür lief nur das GodMode9-Skript in einer Simulation am PC
- New 3DS- und 2DS-Modelle sowie andere Versionen des Systems oder von Luma3DS
- Miiverse-Beiträge aus einem Spiel heraus

Sichere die SD Card und möglichst auch die NAND. Wenn du die App ausprobierst, berichte uns bitte in einem Issue, wie es gelaufen ist.

## Keine Dateien von Nintendo

Weder dieses Repository noch der Download enthält Programme, Bilder oder Schriften von Nintendo. (Die Screenshots zeigen nur, wie es auf einem System aussieht.) `data/kit.bin` enthält unsere koreanischen Texte, unsere Codeänderungen und eine Liste, welche Teile aus den eigenen Dateien des Systems kopiert werden. Jede Originaldatei wird vor der Verwendung geprüft, jedes Ergebnis danach. Bitte gib die von der App erstellten Dateien und die Kopien in `3ds/kor-feature-unlock/source` nicht weiter und hänge sie nicht an Issues an.

## Wie es funktioniert

Warum diese Funktionen auf koreanischen Systemen verborgen sind, was jeder Patch ändert und wie die Dateien entstehen, ohne dass welche von Nintendo beiliegen.

**[Funktionsweise lesen](../how-it-works/de.md)**

## Für Entwickler

Siehe [docs/BUILD.md](../BUILD.md) (auf Englisch).

| Ordner | Inhalt |
|---|---|
| `source/` | die App |
| `data/` | die Regeln zum Erstellen der Dateien, mit den koreanischen Texten |
| `gm9/` | das GodMode9-Skript, das die Dateien des Systems kopiert, erstellt mit `tools/make_gm9.py` |
| `tools/` | erstellt die Regeln und packt den Download |
| `tests/` | Tests, die am PC laufen |

## Lizenz

[MIT License](../../LICENSE). Bibliotheken haben ihre eigenen Lizenzen: [THIRD_PARTY.md](../../THIRD_PARTY.md).

Dies ist ein inoffizielles Fanprojekt. Es wird weder von Nintendo noch von Pretendo hergestellt oder unterstützt. Nintendo 3DS und Miiverse sind Marken von Nintendo. Benutzung auf eigene Gefahr; mach vorher eine Sicherung.
