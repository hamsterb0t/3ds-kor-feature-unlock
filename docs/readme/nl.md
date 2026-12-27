[English](../../README.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · **Nederlands** · [Русский](ru.md)

# 3DS KOR Feature Unlock

Koreaanse 3DS-systemen hebben geen thema's, badges, Nintendo Network ID of Miiverse. Deze app zet die functies aan, met Koreaanse tekst, direct op het systeem zelf.

**[Stap-voor-staphandleiding](../tutorial/nl.md)**: installatie en gebruik, met afbeeldingen. De app zelf is in het Koreaans en Engels.

| Hoofdpagina | Klaar |
|---|---|
| ![Main page](../images/main-en.png) | ![Done](../images/done-en.png) |

Gemaakt op een echte Koreaanse 3DS. De ID en de bijnaam zijn afgedekt:

| Miiverse in het HOME-menu | Instellingen voor thema's en badges | Miiverse start op |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **NNID-knop in de Systeeminstellingen** | **NNID-instellingen** | **Miiverse-community's** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **Verwijder eerst [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) en andere mods voor het HOME-menu of themapatches.** Ze gebruiken dezelfde map (`luma/titles/000400300000A902`). Daardoor geven ze conflicten en start het HOME-menu misschien niet meer. Volg [de verwijderinstructies van dat project](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-), ook als je het ooit als CIA hebt geïnstalleerd.

> [!IMPORTANT]
> **Op een Koreaans systeem kun je geen nieuwe ID maken.** Op ons systeem kregen we de fouten 022-5432 en 022-2402. Maak eerst een Pretendo-account aan op [pretendo.network](https://pretendo.network/account/register) en koppel het daarna op het systeem.

> [!NOTE]
> **De eerste keer heb je één keer GodMode9 nodig.** Op een echt systeem kunnen apps de bestanden van andere systeemapps, zoals het HOME-menu, niet lezen. Daarom begint de app met twee stappen: **Step 1: Get the system apps** (voor NNID en Miiverse) en **Step 2: GodMode9**, waar staat hoe je de bestanden met het meegeleverde script kopieert. Het script leest het systeemgeheugen alleen uit en schrijft de kopieën naar de SD-kaart. In deze volgorde heb je GodMode9 maar één keer nodig. Zie deel 4 van de handleiding.

## Functies

- **Thema's en badges** in het HOME-menu
- **Nintendo Network ID-instellingen** in de Systeeminstellingen
- **Miiverse** in het HOME-menu, inclusief tekenen. Het maakt verbinding met het door fans beheerde [Pretendo Network](https://pretendo.network), niet met Nintendo
- Alles wordt op je eigen systeem gemaakt uit de bestanden van dat systeem, die je één keer met GodMode9 kopieert. Ontbrekende systeemapps komen rechtstreeks van de officiële updateserver van Nintendo
- Elke functie heeft een eigen knop om hem aan of uit te zetten: **Themes**, **Badges**, **NNID and Miiverse**. **Turn everything on** zet ze alle drie aan
- **Remove all patches** verwijdert alle patches met één knop. Zat een andere mod in de weg, dan wordt die in een back-upmap bewaard en op dat moment teruggezet

## Installatie in het kort

1. Je hebt een **Koreaans** systeem nodig met de Koreaanse firmware 11.16.0-42K, [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 of nieuwer en [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 of nieuwer. (SysNAND of een EmuNAND van Luma3DS: de app en het GodMode9-script gebruiken de NAND waarop de app het laatst is gestart, en stoppen bij elke andere firmware. Een systeem dat naar de Koreaanse regio is omgezet, zou ook moeten werken.)
2. Verwijder andere mods voor het HOME-menu (zie hierboven).
3. Download de zip bij **Releases** en kopieer `3ds` en `gm9` naar de hoofdmap van de SD-kaart.
4. Houd SELECT ingedrukt terwijl je het systeem aanzet, zet **Enable game patching** en **Enable loading external FIRMs and modules** aan en druk op START.
5. Voor NNID en Miiverse: maak op de website een Pretendo-account aan, installeer [Nimbus](https://github.com/PretendoNetwork/nimbus) en start het één keer.
6. Open **3DS KOR Feature Unlock** in de Homebrew Launcher. Tik voor NNID en Miiverse op **Step 1: Get the system apps**: de app downloadt tot 32 MB van de updateserver van Nintendo (ook de Amerikaanse Systeeminstellingen, die alleen als bestand op de SD-kaart worden gezet vanwege hun banner op het bovenste scherm met de NNID-knop: ze worden nooit geïnstalleerd en het bestand wordt na het kopiëren verwijderd). Wil je alleen thema's en badges, sla deze stap dan over.
7. Kopieer één keer de bestanden van het systeem: houd START ingedrukt terwijl je het systeem aanzet, kies GodMode9, druk op HOME en kies dan **Scripts...** › **kor-feature-unlock**. Zet het systeem uit.
8. Open de app weer en kies **Turn everything on**, of zet losse functies aan met de knoppen **Themes: Turn on**, **Badges: Turn on** en **NNID and Miiverse: Turn on**. Start het systeem daarna opnieuw op.

## Wat er verandert

| Waar | Wat | Na **Remove all patches** |
|---|---|---|
| SD-kaart, `luma/` | patches en Koreaanse teksten voor het HOME-menu, de Systeeminstellingen en Miiverse | verwijderd; je eerdere bestanden worden teruggezet |
| SD-kaart, `3ds/kor-feature-unlock/source` | kopieën van de eigen bestanden van het systeem, gemaakt door het GodMode9-script | blijven staan. Je mag de map verwijderen |
| Systeemgeheugen (NAND), alleen met NNID en Miiverse | tot zeven kleine systeemapps van het Amerikaanse systeem, ongewijzigd en ondertekend door Nintendo | blijven staan. Je ziet ze nergens en ze kunnen geen kwaad |

Start het HOME-menu niet op? Houd dan SELECT ingedrukt terwijl je het systeem aanzet, zet **Enable game patching** uit en druk op START. Komt het systeem niet eens bij het HOME-menu, verwijder dan op een pc `luma/sysmodules/0004013000008002.ips`.

## Geteste systemen

| Systeem | Systeemversie | Luma3DS | Wat er getest is |
|---|---|---|---|
| Oudere 3DS (Korea) | 11.16.0-42K | 13.5 | **Deze app zelf** op de SysNAND: Step 1, de kopieerstap in GodMode9 2.1.1 en **Turn everything on**; thema's, badges, NNID-instellingen met een bestaande ID, Miiverse inclusief tekenen (met Nimbus 2.2.0 en GYTB 1.0). Ook elke functie apart aan- en uitzetten met de eigen knop, en **Remove all patches** |

De teksten van de app zijn na deze tests herzien. De nieuwe teksten zijn alleen in een emulator gecontroleerd.

**Verder is er niets op een echt systeem getest.** Dat geldt ook voor:

- een EmuNAND, een systeem dat naar de Koreaanse regio is omgezet, en het stoppen bij firmware die niet Koreaans is. Hiervoor is alleen het GodMode9-script uitgevoerd, in een simulatie op een pc
- New 3DS- en 2DS-modellen en andere versies van het systeem of van Luma3DS
- vanuit een spel een bericht op Miiverse plaatsen

Maak een back-up van de SD-kaart en, als dat kan, ook van de NAND. Probeer je de app uit, laat ons dan in een issue weten hoe het ging.

## Geen bestanden van Nintendo

Deze repository en de download bevatten geen programma's, afbeeldingen of lettertypen van Nintendo. (De schermafbeeldingen laten alleen zien hoe het er op een systeem uitziet.) `data/kit.bin` bevat onze Koreaanse teksten, onze codewijzigingen en een lijst van de delen die uit de eigen bestanden van het systeem worden gekopieerd. Elk origineel bestand wordt vóór gebruik gecontroleerd, en elk resultaat daarna. Deel de bestanden die de app maakt en de kopieën in `3ds/kor-feature-unlock/source` niet met anderen, en voeg ze niet toe aan issues.

## Hoe het werkt

Waarom deze functies op Koreaanse systemen verborgen zijn, wat elke patch verandert en hoe de bestanden worden gemaakt zonder die van Nintendo mee te leveren.

**[Lees hoe het werkt](../how-it-works/nl.md)**

## Voor ontwikkelaars

Zie [docs/BUILD.md](../BUILD.md) (in het Engels).

| Map | Inhoud |
|---|---|
| `source/` | de app |
| `data/` | de regels om de bestanden te maken, met de Koreaanse teksten |
| `gm9/` | het GodMode9-script dat de bestanden van het systeem kopieert, gemaakt met `tools/make_gm9.py` |
| `tools/` | maakt de regels en pakt de download in |
| `tests/` | tests die op een pc draaien |

## Licentie

[MIT License](../../LICENSE). Bibliotheken hebben hun eigen licenties: [THIRD_PARTY.md](../../THIRD_PARTY.md).

Dit is een onofficieel fanproject. Het wordt niet gemaakt of ondersteund door Nintendo of Pretendo. Nintendo 3DS en Miiverse zijn handelsmerken van Nintendo. Gebruik op eigen risico en maak een back-up.
