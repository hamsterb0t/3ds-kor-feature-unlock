# So funktioniert 3DS KOR Feature Unlock

[English](en.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · **Deutsch** · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

Diese Seite erklärt, was die App wirklich ändert und warum jede Änderung nötig ist. Um die App zu benutzen, musst du das nicht wissen. Dafür gibt es die [Anleitung](../tutorial/de.md).

Begriffe auf dieser Seite:

- **Titel-ID**: die Nummer eines Programms im System. Das koreanische HOME-Menü hat die Nummer `000400300000A902`.
- **RomFS**: die Datendateien eines Programms, zum Beispiel Texte, Bilder und Bildschirm-Layouts.
- **Adressen** wie `0x00280BDC` sind Stellen im Code des Programms (`code.bin`), so wie er im Arbeitsspeicher liegt. Dort beginnt er bei `0x00100000`. In einer Patch-Datei (`code.ips`) steht für dieselbe Stelle die Adresse minus `0x100000`.

## 1. Die Idee in Kürze

Die koreanische Firmware wurde aus demselben Quellcode erstellt wie die anderen. Der größte Teil des Codes und der Bildschirme für Designs, Marken, Nintendo Network ID (NNID) und Miiverse ist noch darin enthalten. Abgeschaltet sind sie auf drei Arten:

1. **Eine Prüfung der Region.** Korea hat die Regionsnummer 5. Im Code steht: „Wenn die Region 5 ist, blende diese Schaltfläche aus.“
2. **Leere Texte.** Die koreanischen Textdateien haben Einträge für diese Funktionen, aber es steht nichts darin.
3. **Fehlende System-Apps.** Die NNID-Einstellungen und Miiverse sind eigene Programme, die für Korea nie erschienen sind.

Die App fügt also keine neuen Funktionen hinzu. Sie dreht die Prüfungen um, füllt die leeren Texte aus und installiert die fehlenden Programme.

## 2. Wie ein Programm geändert wird, ohne es zu überschreiben

Das HOME-Menü und die Systemeinstellungen im Systemspeicher (NAND) werden **niemals geändert**. [Luma3DS](https://github.com/LumaTeam/Luma3DS) wendet die Änderungen jedes Mal an, wenn ein Programm geladen wird:

| Datei auf der SD Card | Was Luma3DS damit macht | Einstellung in Luma3DS |
|---|---|---|
| `luma/titles/<Titel-ID>/code.ips` | ändert ein paar Bytes des Codes im Arbeitsspeicher | Enable game patching |
| `luma/titles/<Titel-ID>/romfs/...` | gibt dem Programm diese Datei, wenn es seine eigene Datei mit diesem Namen öffnen will (LayeredFS) | Enable game patching |
| `luma/sysmodules/<Titel-ID>.ips` | dasselbe wie `code.ips`, aber für ein Systemmodul, das mit dem System startet | Enable loading external FIRMs and modules |

Werden die Dateien gelöscht oder wird die Einstellung ausgeschaltet, läuft wieder das Originalprogramm.

Ein Patch passt nur zu einer einzigen Version eines Programms, denn mit jeder Version verschieben sich die Adressen. Deshalb prüft die App zuerst die Versionen und bricht ab, wenn eine davon abweicht:

| Programm | Titel-ID | Version |
|---|---|---|
| HOME-Menü | `000400300000A902` | 15361 |
| Systemeinstellungen | `0004001000027000` | 7168 |
| der Anmeldebildschirm von Miiverse | `000400300000E302` | 22530 |
| NS, das Modul, das Programme startet | `0004013000008002` | 23553 |

## 3. Designs

Im HOME-Menü werden vier Befehle geändert.

**Die Schaltfläche.** Das Fenster mit den HOME-Menü-Einstellungen enthält eine Gruppe mit der Design-Schaltfläche. Auf einem koreanischen System blendet eine Animation diese Gruppe aus: Einzelbild 1 bedeutet ausgeblendet, Einzelbild 0 bedeutet sichtbar. Bei `0x00280BDC` wird aus der 1 eine 0.

**Der Ort für die Designs.** Designs liegen auf der SD Card in einem „ExtData“-Ordner mit einer Nummer. Die Funktion bei `0x00220944` liefert die Nummer der Region: `2CC` für Japan, `2CD` für die USA, `2CE` für Europa und 0 für jede andere Region. Mit 0 funktioniert das Design-Menü zwar, benutzt aber einen Ordner, den kein anderes Programm kennt. Drei Befehle (`0x00220948`, `0x0022094C`, `0x0022095C`) machen daraus `2CF`. Diese Nummer benutzt [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS) für koreanische Systeme. Designs, die du dort installierst, erscheinen deshalb im HOME-Menü.

**Die Texte.** 147 der 589 Texte des koreanischen HOME-Menüs sind leer. Die App setzt koreanische Texte ein.

## 4. Marken

Der Bildschirm für die Marken ist im koreanischen HOME-Menü vollständig vorhanden, und seine Schaltfläche erscheint, wenn auf der SD Card Markendaten liegen (ExtData `14D1`). Das Problem ist eine Prüfung bei `0x0026F524`: Sie vergleicht die NNID in der Markendatei mit der NNID des Systems. Sind sie verschieden, werden **alle Marken abgenommen**. Ein System ohne NNID hat die Nummer 0, also passen Marken mit einer anderen Nummer nie.

Ein Befehl (`0x0026F54C`) wird so geändert, dass das Ergebnis immer „gleich“ lautet.

Deshalb warnt dich auch die Anleitung vor dem Ausschalten der Marken: Das originale HOME-Menü führt diese Prüfung dann wieder durch und nimmt die Marken ab, wenn die Nummern nicht übereinstimmen.

## 5. NNID und Miiverse

Das ist der größte Teil. Geändert werden vier Programme des koreanischen Systems und vier des US-Systems.

### 5.1 Die fehlenden System-Apps

Einem koreanischen System fehlen sieben Systemtitel. Die App holt die US-Versionen vom Update-Server von Nintendo, von dem die Systeme auch ihre Updates bekommen:

| Titel-ID | Was es ist | Größe |
|---|---|---|
| `000400100002C000` | NNID-Einstellungen | 5,0 MB |
| `0004001B00018002` | Seiten für die NNID-Einstellungen | 3,1 MB |
| `0004001B00018102` | Seiten, die Miiverse ohne Verbindung zeigt | 0,9 MB |
| `0004001B00018202` | Schriften, die beide benutzen | 12,0 MB |
| `000400300000BD02` | Miiverse | 4,9 MB |
| `0004003000008B02` | Beiträge aus einem Spiel heraus in Miiverse veröffentlichen | 1,2 MB |
| `000400300000F602` | die Zeichentafel | 0,8 MB |

- Sie werden **unverändert** installiert. Sie sind von Nintendo signiert, und das System prüft die Signaturen wie bei einem Update.
- Die App kennt den SHA-256-Wert der Inhaltsliste (TMD) jedes Titels. Alles andere wird abgelehnt, bevor es installiert wird.
- Die App spricht mit dem Server über ihren eigenen kleinen HTTP-Code und nicht über den HTTP-Dienst des Systems. [Nimbus](https://github.com/PretendoNetwork/nimbus) ändert diesen Dienst nämlich so, dass Nintendos Adressen zu Pretendo führen. Der Update-Server würde dann nicht gefunden.
- Auch die US-Systemeinstellungen (`0004001000021000`) werden heruntergeladen, aber nur als Datei gespeichert. Die App entnimmt ihnen ein Bild (siehe 5.3) und löscht die Datei danach. Installiert werden sie nie.

### 5.2 HOME-Menü: die Miiverse-Schaltfläche

Sind alle Funktionen eingeschaltet, hat der Patch für das HOME-Menü 233 Einträge zu je 4 Byte: 4 für Designs, 1 für Marken und 228 für Miiverse. Es sind so viele, weil für Korea nicht nur eine Prüfung im Weg steht, sondern auch kleine Stücke Code fehlen:

- Die Schaltfläche am unteren Rand und ihr Gegenstück im Fenster über einem angehaltenen Spiel sind ausgeblendet. Diese Prüfungen werden umgedreht.
- Zwei Tabellen legen fest, welches Programm zu welcher Schaltfläche gehört (`0x002254CC` und `0x0021E0CC`). In die koreanische Spalte kommen die Nummern der US-Programme für Miiverse, für Beiträge und für die NNID-Einstellungen.
- Für das Antippen der Schaltfläche, das Drücken von A, das Ansteuern mit dem Steuerkreuz und das Bild auf dem oberen Bildschirm gab es keinen Code. Die App schreibt kurze neue Codestücke über Funktionen, die im koreanischen HOME-Menü nie aufgerufen werden (zwischen `0x00221F34` und `0x002222F0`). Der freie Platz am Ende des Programms lässt sich nicht nutzen: Dort legt Luma3DS seinen eigenen Code ab.
- Das HOME-Menü merkt sich mit einer Nummer, was es gerade öffnet. Die Nummer für Miiverse (`0xD8`) wird auch von der Verknüpfung zu den **Systemeinstellungen** in den Einstellungen des HOME-Menüs verwendet. Deshalb hinterlässt die Miiverse-Schaltfläche eine Markierung im Speicher, und der neue Code läuft nur, wenn sie vorhanden ist. Ohne Markierung läuft der Originalcode unverändert.

### 5.3 Systemeinstellungen: die fünfte Schaltfläche

Die Systemeinstellungen haben ein Layout mit vier und eines mit fünf Schaltflächen. In der Datei, die die erste Seite beschreibt, steht fünf, aber für Korea ändert der Code das wieder auf vier. Die App macht das rückgängig:

| Adresse | Vorher | Nachher |
|---|---|---|
| `0x00231C54` | 4 Schaltflächen | 5 Schaltflächen |
| `0x00231D34` | Layout `Top_D_01` | Layout `Top_D_02` |
| `0x00270D78` | kein Name für die fünfte Schaltfläche | ihr Name |
| `0x001D0F18` | öffnet den Titel `2C200`, der nie erschienen ist | öffnet `2C000`, die US-NNID-Einstellungen |
| `0x0019C058` | verlangt eine neuere Nutzungsvereinbarung | siehe 5.5 |

Auf dem oberen Bildschirm des HOME-Menüs ist außerdem ein kleines Modell der Systemeinstellungen mit seinen Schaltflächen zu sehen. Dieses Bild kann Luma3DS nicht ersetzen, denn es liegt in einem Teil namens ExeFS. Deshalb wird das HOME-Menü so geändert, dass es nur für dieses eine Programm `banner_mset.bin` von der SD Card öffnet. Fehlt die Datei, benutzt es das Original. Die App erstellt die Datei aus dem US-Modell mit fünf Schaltflächen und dem koreanischen Titelbild deines eigenen Systems.

### 5.4 NS: das richtige Programm starten

Programme rufen einander über eine kurze Nummer auf (AppID), zum Beispiel `117` für Miiverse. Beim Start des Systems legt das Modul NS eine Tabelle an, in der steht, welche Nummer zu welchem Titel gehört. Für Korea führen die Nummern für Miiverse und für Beiträge zu den japanischen Titeln, die nicht vorhanden sind. Vier Befehle werden geändert, damit stattdessen die US-Spalte gelesen wird (`luma/sysmodules/0004013000008002.ips`).

### 5.5 Die US-Programme: Koreanisch

Die US-Programme erwarten ein US-System. Auf einem koreanischen System suchen sie nach koreanischen Dateien, die sie nicht haben. Ihre Patches sind klein:

- **Woher die Seiten kommen.** Die Seiten liegen in eigenen Datentiteln, die Luma3DS nicht ändern kann. Die Programme werden deshalb angewiesen, in ihrem eigenen RomFS (`file:///rom:/`) zu suchen, denn dort kann LayeredFS Dateien hinzufügen. Eine Liste erlaubter Adressen im Programm wird genauso geändert. Danach legt die App die Seiten mit koreanischen Texten dort ab.
- **Die Nutzungsvereinbarung.** Die Programme verlangen die Zustimmung zu Version 1.2 oder 1.3 der Nutzungsvereinbarung für Nintendos Netzwerk. Ein koreanisches System kann nur „1.0 zugestimmt“ speichern. Ohne Änderung würden sie jedes Mal neu fragen und keine Verbindung herstellen. Jetzt verlangen die Programme 1.0. Wenn du noch nie zugestimmt hast, wirst du weiterhin gefragt.
- **Die Art der Tastatur.** Für eine ID und ein Passwort fordern die Programme die Tastaturtypen 4 und 5 an, die die koreanische Tastatur ablehnt. Sie bekommen Typ 3, den für E-Mail-Adressen. Die Prüfungen von ID und Passwort bleiben erhalten, und das Passwort wird weiterhin verdeckt.
- **Das Datum oben.** Die US-Schrift enthält kein Koreanisch, deshalb blieb der Wochentag leer. Die Programme benutzen jetzt die koreanische Schrift deines Systems.

**Zwei Programme ohne LayeredFS.** In der Zeichentafel (`F602`) und im Anmeldebildschirm (`E302`, auf dem koreanischen System schon vorhanden) findet Luma3DS die Stellen nicht, die es für LayeredFS braucht. Gibt es dort einen Ordner `romfs`, bleiben diese Programme stehen. Bei diesen beiden stecken die koreanischen Texte deshalb direkt in `code.ips`, zusammen mit einem kurzen Stück Code, das sie an die Stelle der leeren oder englischen Texte setzt.

### 5.6 Nimbus

Miiverse selbst wurde 2017 geschlossen. Das von Fans betriebene [Pretendo Network](https://pretendo.network) bietet einen Ersatz, und Nimbus sorgt dafür, dass sich das System damit verbindet. Auch Nimbus hat eine `code.ips` für Miiverse, aber Luma3DS liest pro Titel nur eine. Deshalb **vereint** die App beide:

- Gleiche Einträge werden nur einmal behalten.
- Wollen beide dieselbe Stelle unterschiedlich ändern, bricht die App ab und sagt es dir.
- Die Datei von Nimbus wird als `nimbus_original.ips` aufbewahrt und von **Remove all patches** zurückgebracht.
- Überschreibt ein späteres Nimbus die vereinte Datei, bemerkt die App das und bittet dich, die Funktion noch einmal einzuschalten.

### 5.7 Koreanische Schriftzeichen für Webseiten

Miiverse und die NNID-Einstellungen bestehen zum Teil aus Webseiten, und ihr Browser liest nur TrueType-Schriften. Die US-Schrift hat keine koreanischen Zeichen, und wir dürfen keine Schrift beilegen. Die koreanische Systemschrift des 3DS besteht aus Bildern: Jedes Zeichen ist ein kleines Bild aus 24 × 26 Punkten in 16 Graustufen.

Die App macht aus diesen Bildern Umrisse. Ein grauer Punkt wird zu einem teilweise gefüllten Quadrat, gefüllt auf der Seite seines dunkelsten Nachbarn. Dann wird der Rand der gefüllten Fläche nachgezeichnet. Das Ergebnis ist eine TrueType-Schrift von 1,6 MB. (Schriften von mehr als etwa 2,6 MB lehnen die Seiten ab.) Auf jedem System mit derselben Systemschrift entsteht genau dieselbe Datei, deshalb wird auch ihr SHA-256-Wert geprüft.

## 6. Keine Nintendo-Dateien: die Bauregeln

Die fertigen Dateien enthalten Texte und Layouts von Nintendo und dürfen deshalb nicht weitergegeben werden. Stattdessen enthält die App `data/kit.bin` (149 KB), eine Liste mit Bauregeln für 276 Dateien. Jede Regel ist eine Folge von Schritten, und davon gibt es zwei Arten:

```
kopieren  200 Byte aus Datei A deines Systems, ab Position 1000
einfügen  "테마 변경"                         (unser eigener Text)
kopieren  den Rest von Datei A
```

Die App liest das Original von deinem System, prüft seinen SHA-256-Wert, führt die Schritte aus und prüft den SHA-256-Wert des Ergebnisses. So bekommt jedes System genau die Dateien, die getestet wurden, oder eine klare Fehlermeldung. `tools/make_kit.py` beschreibt das Format.

## 7. Warum GodMode9 einmal nötig ist

Ein echtes System lässt eine App nur ihre eigenen Dateien lesen. Will eine App das RomFS des HOME-Menüs lesen, lautet die Antwort Fehler `D9004676`. (Emulatoren prüfen das nicht.) [GodMode9](https://github.com/d0k3/GodMode9) läuft, bevor das Betriebssystem startet, und darf alles lesen.

Deshalb kopiert das Skript `gm9/kor-feature-unlock.gm9` etwa 7 MB nach `3ds/kor-feature-unlock/source/`. Den NAND liest es nur, und es schreibt nur in diesen Ordner. Vorher prüft es, ob das koreanische HOME-Menü vorhanden ist.

Auf einem 3DS kann es zwei Systeme geben, SysNAND und EmuNAND. Wurde die App in einer EmuNAND gestartet, hinterlässt sie eine kleine Datei (`emunand`). Das Skript sucht danach und liest aus demselben System. Fehlt dort das koreanische HOME-Menü, sucht es im anderen System und in weiteren EmuNANDs. Die Region in `SecureInfo_A` beachtet es nicht: Eine auf Korea umgestellte Konsole behält dort ihre alte Region, und Luma3DS lässt das System stattdessen `SecureInfo_C` lesen.

## 8. Ablauf der Arbeit

1. Versionen, freien Platz und Nimbus prüfen.
2. Fehlende Systemtitel installieren (nur für NNID und Miiverse).
3. Alle Dateien in `3ds/kor-feature-unlock/new/` erstellen und jede einzelne prüfen. Geht hier etwas schief, hat sich in `luma/` noch nichts geändert.
4. Alles, was in `luma/` im Weg ist, nach `3ds/kor-feature-unlock/backup/` verschieben und dann die neuen Ordner an ihren Platz verschieben.
5. Schlägt ein Verschieben fehl, das bereits Verschobene wieder herausnehmen und die alten Dateien zurücklegen.

Jeder Ordner, den die App anlegt, enthält `kor-feature-unlock.txt`. Die einzige Datei außerhalb eines solchen Ordners, der Patch für NS, wird an ihrem Inhalt erkannt. Nur diese Dinge werden wieder entfernt, niemals die Dateien eines anderen Mods. In `log.txt` steht, was gemacht wurde.

**Warum es für das HOME-Menü sieben Patches gibt.** Ein Titel kann nur eine `code.ips` haben, es gibt aber drei Funktionen mit jeweils eigener Schaltfläche. Deshalb liegt für jede der sieben Kombinationen ein fertiger Patch bei.

## 9. Was bleibt und wie du zurückkommst

**Remove all patches** entfernt alles, was die App in `luma/` angelegt hat, und bringt zurück, was vorher dort war. Die sieben US-Titel bleiben im NAND, aber nichts führt mehr zu ihnen.

Wenn das HOME-Menü nicht startet, halte beim Einschalten des Systems SELECT gedrückt und schalte **Enable game patching** aus. Die Änderungen liegen nur auf der SD Card, deshalb laufen die Originalprogramme sofort wieder.

## 10. Grenzen

- Nur für die koreanische Firmware 11.16.0-42K. Eine andere Version hat andere Adressen.
- Auf einem koreanischen System lässt sich keine neue NNID erstellen. Mit der App kannst du nur eine vorhandene verknüpfen.
- Was auf einem echten System getestet wurde und was nicht, steht in der [README](../../README.md#what-has-been-tested).
