# Hoe 3DS KOR Feature Unlock werkt

[English](en.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · **Nederlands** · [Русский](ru.md)

Deze pagina legt uit wat de app echt verandert en waarom elke verandering nodig is. Om de app te gebruiken hoef je dit niet te weten. Daarvoor is er de [handleiding](../tutorial/nl.md).

Woorden die we hier gebruiken:

- **Titel-ID**: het nummer van een programma in het systeem. Het Koreaanse HOME-menu is `000400300000A902`.
- **RomFS**: de gegevensbestanden van een programma, zoals teksten, afbeeldingen en schermindelingen.
- **Adressen** zoals `0x00280BDC` zijn plekken in de code van het programma (`code.bin`), zoals die in het werkgeheugen staat. Daar begint de code op `0x00100000`. In een patchbestand (`code.ips`) heeft dezelfde plek het adres min `0x100000`.

## 1. Het idee in het kort

De Koreaanse firmware is gemaakt van dezelfde broncode als de andere. De meeste code en de schermen voor thema's, badges, Nintendo Network ID (NNID) en Miiverse zitten er nog in. Ze zijn op drie manieren uitgezet:

1. **Een controle van de regio.** Korea heeft regionummer 5. In de code staat: "als de regio 5 is, verberg dan deze knop".
2. **Lege teksten.** In de Koreaanse tekstbestanden staan de regels voor deze functies wel, maar er is niets ingevuld.
3. **Ontbrekende systeemapps.** De NNID-instellingen en Miiverse zijn aparte programma's die nooit voor Korea zijn uitgebracht.

De app voegt dus geen nieuwe functies toe. Hij draait de controles om, vult de lege teksten in en installeert de ontbrekende programma's.

## 2. Hoe een programma verandert zonder dat erin wordt geschreven

Het HOME-menu en de Systeeminstellingen in het systeemgeheugen (NAND) worden **nooit veranderd**. [Luma3DS](https://github.com/LumaTeam/Luma3DS) past de wijzigingen toe telkens als een programma wordt geladen:

| Bestand op de SD-kaart | Wat Luma3DS ermee doet | Instelling in Luma3DS |
|---|---|---|
| `luma/titles/<titel-ID>/code.ips` | verandert een paar bytes van de code in het werkgeheugen | Enable game patching |
| `luma/titles/<titel-ID>/romfs/...` | geeft het programma dit bestand als het om zijn eigen bestand met die naam vraagt (LayeredFS) | Enable game patching |
| `luma/sysmodules/<titel-ID>.ips` | hetzelfde als `code.ips`, maar voor een systeemmodule die samen met het systeem start | Enable loading external FIRMs and modules |

Worden de bestanden verwijderd of wordt de instelling uitgezet, dan draait weer het originele programma.

Een patch past maar bij één versie van een programma, omdat de adressen bij elke versie verschuiven. Daarom controleert de app eerst de versies en stopt hij als er een afwijkt:

| Programma | Titel-ID | Versie |
|---|---|---|
| HOME-menu | `000400300000A902` | 15361 |
| Systeeminstellingen | `0004001000027000` | 7168 |
| het inlogscherm van Miiverse | `000400300000E302` | 22530 |
| NS, de module die programma's start | `0004013000008002` | 23553 |

## 3. Thema's

In het HOME-menu worden vier instructies veranderd.

**De knop.** In het venster met de instellingen van het HOME-menu zit een groep met de themaknop. Op een Koreaans systeem verbergt een animatie die groep: beeld 1 betekent verborgen, beeld 0 betekent zichtbaar. Op `0x00280BDC` wordt de 1 een 0.

**De plek voor de thema's.** Thema's staan op de SD-kaart in een "ExtData"-map met een nummer. De functie op `0x00220944` geeft het nummer van de regio: `2CC` voor Japan, `2CD` voor de VS, `2CE` voor Europa en 0 voor elke andere regio. Met 0 werkt het themamenu wel, maar het gebruikt dan een map die geen enkel ander programma kent. Drie instructies (`0x00220948`, `0x0022094C`, `0x0022095C`) maken er `2CF` van. Dat nummer gebruikt [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS) voor Koreaanse systemen. Thema's die je daarmee installeert, verschijnen dus in het HOME-menu.

**De teksten.** 147 van de 589 teksten van het Koreaanse HOME-menu zijn leeg. De app vult Koreaanse teksten in.

## 4. Badges

Het badgescherm is compleet aanwezig in het Koreaanse HOME-menu, en de knop ervan verschijnt als er badgegegevens op de SD-kaart staan (ExtData `14D1`). Het gaat mis bij een controle op `0x0026F524`: die vergelijkt de NNID in het badgebestand met de NNID van het systeem. Zijn ze verschillend, dan worden **alle badges weggehaald**. Een systeem zonder NNID heeft nummer 0, dus badges met een ander nummer passen nooit.

Eén instructie (`0x0026F54C`) wordt veranderd, zodat de uitkomst altijd "hetzelfde" is.

Daarom waarschuwt de handleiding je ook voor het uitzetten van badges: het originele HOME-menu doet deze controle dan weer en haalt de badges weg als de nummers verschillen.

## 5. NNID en Miiverse

Dit is het grootste deel. Vier programma's van het Koreaanse systeem en vier van het Amerikaanse systeem worden veranderd.

### 5.1 De ontbrekende systeemapps

Een Koreaans systeem mist zeven systeemtitels. De app haalt de Amerikaanse versies van de updateserver van Nintendo, waar systemen ook hun updates vandaan halen:

| Titel-ID | Wat het is | Grootte |
|---|---|---|
| `000400100002C000` | NNID-instellingen | 5,0 MB |
| `0004001B00018002` | pagina's voor de NNID-instellingen | 3,1 MB |
| `0004001B00018102` | pagina's die Miiverse toont zonder verbinding | 0,9 MB |
| `0004001B00018202` | lettertypen die beide gebruiken | 12,0 MB |
| `000400300000BD02` | Miiverse | 4,9 MB |
| `0004003000008B02` | vanuit een spel berichten op Miiverse plaatsen | 1,2 MB |
| `000400300000F602` | het tekenbord | 0,8 MB |

- Ze worden **ongewijzigd** geïnstalleerd. Ze zijn door Nintendo ondertekend, en het systeem controleert de handtekeningen net als bij een update.
- De app kent de SHA-256 van de inhoudslijst (TMD) van elke titel. Al het andere wordt geweigerd voordat het wordt geïnstalleerd.
- De app praat met de server via zijn eigen kleine stuk HTTP-code en niet via de HTTP-dienst van het systeem. [Nimbus](https://github.com/PretendoNetwork/nimbus) verandert die dienst namelijk zo dat de adressen van Nintendo naar Pretendo leiden. De updateserver zou dan niet worden gevonden.
- De Amerikaanse Systeeminstellingen (`0004001000021000`) worden ook gedownload, maar alleen als bestand opgeslagen. De app haalt er één afbeelding uit (zie 5.3) en verwijdert het bestand daarna. Ze worden nooit geïnstalleerd.

### 5.2 HOME-menu: de Miiverse-knop

Staan alle functies aan, dan heeft de patch van het HOME-menu 233 records van 4 bytes: 4 voor thema's, 1 voor badges en 228 voor Miiverse. Het zijn er zo veel omdat er voor Korea niet alleen een controle in de weg zit, maar ook kleine stukjes code ontbreken:

- De knop onderaan en zijn tegenhanger in het venster over een gepauzeerd spel zijn verborgen. Deze controles worden omgedraaid.
- Twee tabellen geven aan welk programma bij welke knop hoort (`0x002254CC` en `0x0021E0CC`). In de Koreaanse kolom komen de nummers van de Amerikaanse programma's voor Miiverse, voor berichten plaatsen en voor de NNID-instellingen.
- Er was geen code voor het aantikken van de knop, voor het drukken op A, voor het verplaatsen naar de knop met het kruis en voor de afbeelding op het bovenste scherm. De app zet korte stukjes nieuwe code over functies heen die in het Koreaanse HOME-menu nooit worden aangeroepen (tussen `0x00221F34` en `0x002222F0`). De vrije ruimte aan het einde van het programma is niet bruikbaar: daar zet Luma3DS zijn eigen code neer.
- Het HOME-menu onthoudt met een nummer wat het aan het openen is. Het nummer voor Miiverse (`0xD8`) wordt ook gebruikt door de snelkoppeling naar de **systeeminstellingen** in de instellingen van het HOME-menu. Daarom laat de Miiverse-knop een markering in het geheugen achter en wordt de nieuwe code alleen uitgevoerd als die er is. Zonder markering wordt de originele code ongewijzigd uitgevoerd.

### 5.3 Systeeminstellingen: de vijfde knop

De Systeeminstellingen hebben een indeling met vier knoppen en een met vijf. In het bestand dat de eerste pagina beschrijft staat vijf, maar voor Korea maakt de code er weer vier van. De app draait dat terug:

| Adres | Eerst | Daarna |
|---|---|---|
| `0x00231C54` | 4 knoppen | 5 knoppen |
| `0x00231D34` | indeling `Top_D_01` | indeling `Top_D_02` |
| `0x00270D78` | geen naam voor de vijfde knop | zijn naam |
| `0x001D0F18` | opent titel `2C200`, die nooit is uitgebracht | opent `2C000`, de Amerikaanse NNID-instellingen |
| `0x0019C058` | vereist een nieuwere overeenkomst | zie 5.5 |

Op het bovenste scherm van het HOME-menu staat ook een klein model van de instellingen met de knoppen ervan. Die afbeelding kan Luma3DS niet vervangen, want ze zit in een deel dat ExeFS heet. Daarom wordt het HOME-menu zo veranderd dat het alleen voor dit ene programma `banner_mset.bin` van de SD-kaart opent. Is dat bestand er niet, dan gebruikt het HOME-menu het origineel. De app maakt het bestand uit het Amerikaanse model met vijf knoppen en de Koreaanse titelafbeelding van je eigen systeem.

### 5.4 NS: het juiste programma starten

Programma's roepen elkaar op met een kort nummer (AppID), bijvoorbeeld `117` voor Miiverse. Bij het aanzetten van het systeem maakt de module NS een tabel waarin staat welk nummer bij welke titel hoort. Voor Korea leiden de nummers voor Miiverse en voor berichten plaatsen naar de Japanse titels, en die zijn er niet. Vier instructies worden veranderd, zodat in plaats daarvan de Amerikaanse kolom wordt gelezen (`luma/sysmodules/0004013000008002.ips`).

### 5.5 De Amerikaanse programma's in het Koreaans

De Amerikaanse programma's verwachten een Amerikaans systeem. Op een Koreaans systeem zoeken ze naar Koreaanse bestanden die ze niet hebben. Hun patches zijn klein:

- **Waar de pagina's vandaan komen.** De pagina's zitten in aparte gegevenstitels die Luma3DS niet kan veranderen. Daarom krijgen de programma's de opdracht om in hun eigen RomFS (`file:///rom:/`) te zoeken, want daar kan LayeredFS bestanden toevoegen. Een lijst met toegestane adressen in het programma wordt op dezelfde manier veranderd. De app zet de pagina's daarna daar neer, met Koreaanse teksten.
- **De overeenkomst.** De programma's vragen om versie 1.2 of 1.3 van de gebruikersovereenkomst voor het netwerk van Nintendo. Een Koreaans systeem kan alleen "akkoord met 1.0" opslaan. Zonder wijziging zouden ze het elke keer opnieuw vragen en geen verbinding maken. De programma's vragen nu om 1.0. Ben je nooit akkoord gegaan, dan wordt het je nog steeds gevraagd.
- **Het soort toetsenbord.** Voor een ID en een wachtwoord vragen de programma's om toetsenbordtypen 4 en 5, en die weigert het Koreaanse toetsenbord. Ze krijgen type 3, het type voor e-mailadressen. De controles van de ID en het wachtwoord blijven, en het wachtwoord wordt nog steeds verborgen.
- **De datum bovenaan.** Het Amerikaanse lettertype bevat geen Koreaans, dus de dag van de week was leeg. De programma's gebruiken nu het Koreaanse lettertype van je systeem.

**Twee programma's zonder LayeredFS.** In het tekenbord (`F602`) en het inlogscherm (`E302`, al aanwezig in het Koreaanse systeem) kan Luma3DS de plekken die het voor LayeredFS nodig heeft niet vinden. Deze programma's lopen vast als er een map `romfs` is. Voor deze twee zitten de Koreaanse teksten daarom in `code.ips` zelf, met een kort stukje code dat ze op de plaats van de lege of Engelse teksten zet.

### 5.6 Nimbus

Miiverse zelf is in 2017 gesloten. Het door fans beheerde [Pretendo Network](https://pretendo.network) biedt een vervanging, en Nimbus zorgt dat het systeem daarmee verbinding maakt. Nimbus heeft ook een `code.ips` voor Miiverse, maar Luma3DS leest er per titel maar één. Daarom **voegt** de app ze **samen**:

- Records die hetzelfde zijn, worden één keer bewaard.
- Willen beide dezelfde plek op een andere manier veranderen, dan stopt de app en meldt hij dat.
- Het bestand van Nimbus wordt bewaard als `nimbus_original.ips` en door **Remove all patches** teruggezet.
- Overschrijft een latere Nimbus het samengevoegde bestand, dan merkt de app dat en vraagt hij je de functie opnieuw aan te zetten.

### 5.7 Koreaanse letters voor webpagina's

Miiverse en de NNID-instellingen bestaan deels uit webpagina's, en hun browser leest alleen TrueType-lettertypen. Het Amerikaanse lettertype heeft geen Koreaanse letters, en wij mogen geen lettertype meeleveren. Het Koreaanse systeemlettertype van de 3DS bestaat uit afbeeldingen: elke letter is een kleine afbeelding van 24 × 26 punten in 16 grijstinten.

De app maakt van deze afbeeldingen omtrekken. Een grijze punt wordt een gedeeltelijk gevuld vierkantje, gevuld aan de kant van zijn donkerste buur. Daarna wordt de rand van het gevulde gebied overgetrokken. Het resultaat is een TrueType-lettertype van 1,6 MB. (De pagina's weigeren lettertypen van meer dan ongeveer 2,6 MB.) Elk systeem met hetzelfde systeemlettertype krijgt precies hetzelfde bestand, dus ook daarvan wordt de SHA-256 gecontroleerd.

## 6. Geen bestanden van Nintendo: de bouwregels

De voltooide bestanden bevatten teksten en indelingen van Nintendo en mogen daarom niet worden verspreid. In plaats daarvan heeft de app `data/kit.bin` (149 KB), een lijst met bouwregels voor 276 bestanden. Elke regel is een reeks stappen van twee soorten:

```
kopieer  200 bytes uit bestand A van je systeem, vanaf positie 1000
voeg in  "테마 변경"                          (onze eigen tekst)
kopieer  de rest van bestand A
```

De app leest het origineel van je systeem, controleert de SHA-256 ervan, voert de stappen uit en controleert de SHA-256 van het resultaat. Zo krijgt elk systeem precies de bestanden die zijn getest, of een duidelijke foutmelding. `tools/make_kit.py` beschrijft het formaat.

## 7. Waarom GodMode9 één keer nodig is

Een echt systeem laat een app alleen zijn eigen bestanden lezen. Vraagt een app om de RomFS van het HOME-menu, dan krijgt die foutcode `D9004676`. (Emulators controleren dit niet.) [GodMode9](https://github.com/d0k3/GodMode9) draait voordat het besturingssysteem start en mag alles lezen.

Daarom kopieert het script `gm9/kor-feature-unlock.gm9` ongeveer 7 MB naar `3ds/kor-feature-unlock/source/`. Het leest de NAND alleen uit en schrijft alleen naar die map. Vooraf controleert het of het Koreaanse HOME-menu aanwezig is.

Een 3DS kan twee systemen hebben, SysNAND en EmuNAND. Is de app in een EmuNAND gestart, dan laat hij een klein bestand achter (`emunand`). Het script zoekt dat bestand en leest uit hetzelfde systeem. Staat het Koreaanse HOME-menu daar niet, dan zoekt het in het andere systeem en in de overige EmuNANDs. Het kijkt niet naar de regio in `SecureInfo_A`: een naar Korea omgezet systeem houdt daar zijn oude regio, en Luma3DS laat het systeem `SecureInfo_C` lezen.

## 8. Volgorde van het werk

1. De versies, de vrije ruimte en Nimbus controleren.
2. Ontbrekende systeemtitels installeren (alleen voor NNID en Miiverse).
3. Alle bestanden in `3ds/kor-feature-unlock/new/` maken en ze een voor een controleren. Gaat hier iets mis, dan is er in `luma/` nog niets veranderd.
4. Alles wat in `luma/` in de weg staat naar `3ds/kor-feature-unlock/backup/` verplaatsen en daarna de nieuwe mappen op hun plek zetten.
5. Mislukt een verplaatsing, dan weghalen wat al verplaatst was en de oude bestanden terugzetten.

In elke map die de app maakt, staat `kor-feature-unlock.txt`. Het enige bestand buiten zo'n map, de patch voor NS, wordt herkend aan zijn inhoud. Alleen deze worden weer verwijderd, nooit de bestanden van een andere mod. In `log.txt` staat wat er is gedaan.

**Waarom het HOME-menu zeven patches heeft.** Een titel kan maar één `code.ips` hebben, maar er zijn drie functies met elk een eigen knop. Daarom zit er voor elk van de zeven combinaties een kant-en-klare patch bij.

## 9. Wat blijft, en hoe je teruggaat

**Remove all patches** haalt alles weg wat de app in `luma/` heeft gemaakt en zet terug wat er eerst stond. De zeven Amerikaanse titels blijven in de NAND, maar niets leidt er nog naartoe.

Start het HOME-menu niet, houd dan SELECT ingedrukt terwijl je het systeem aanzet en zet **Enable game patching** uit. De wijzigingen staan alleen op de SD-kaart, dus de originele programma's draaien meteen weer.

## 10. Beperkingen

- Alleen voor de Koreaanse firmware 11.16.0-42K. Een andere versie heeft andere adressen.
- Op een Koreaans systeem kun je geen nieuwe NNID maken. Met de app kun je alleen een bestaande koppelen.
- Wat op een echt systeem is getest en wat niet, staat in de [README](../../README.md#what-has-been-tested).
