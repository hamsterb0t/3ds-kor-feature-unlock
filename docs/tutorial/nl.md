# 3DS KOR Feature Unlock

[한국어](ko.md) · [English](en.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · [Italiano](it.md) · [Español](es.md) · [Português](pt.md) · **Nederlands** · [Русский](ru.md)

Koreaanse 3DS-systemen hebben geen thema's, badges, Nintendo Network ID of Miiverse. Deze app zet die functies aan, met Koreaanse tekst, direct op het systeem zelf.

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- **Thema's en badges** in het HOME-menu
- **Nintendo Network ID-instellingen** in de Systeeminstellingen
- **Miiverse** in het HOME-menu, inclusief tekenen. Miiverse maakt verbinding met het door fans beheerde Pretendo Network, niet met Nintendo
- Geen pc nodig. De app maakt alles uit de bestanden van je eigen systeem en haalt ontbrekende systeemapps van de officiële updateserver van Nintendo
- Elke functie apart aan- en uitzetten, of alle patches verwijderen met één knop

## 1. Wat je nodig hebt

- Een **Koreaanse** 3DS of 2DS. Systemen uit andere regio's verandert de app niet
- **Luma3DS 13 of nieuwer** (custom firmware). Heb je dat nog niet, volg dan eerst [3ds.hacks.guide](https://3ds.hacks.guide/)
- **GodMode9** in `luma/payloads`. Je hebt het al als je [3ds.hacks.guide](https://3ds.hacks.guide/) hebt gevolgd
- De nieuwste systeemversie (11.16.0-42K)
- 24 MB vrije ruimte op de SD-kaart
- Voor NNID en Miiverse ook: wifi, ongeveer 36 MB vrije ruimte in het systeemgeheugen, [Nimbus](https://github.com/PretendoNetwork/nimbus/releases) en een Pretendo-account

## 2. Verwijder eerst andere mods voor het HOME-menu

**Gebruik je [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) of een andere themapatch voor Koreaanse systemen? Verwijder die voordat je begint.** Zo'n mod en deze app gebruiken dezelfde map, `luma/titles/000400300000A902`. Samen geven ze conflicten, en dan start het HOME-menu misschien niet meer.

1. Open [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) op de pagina van dat project.
2. Gebruikelijke manier: verwijder de map die je destijds hebt gekopieerd, `luma/titles/000400300000A902`.
3. Heb je hem ooit als CIA geïnstalleerd, volg dan het CIA-deel van die pagina. In dat geval kan alleen een GodMode9-script het originele HOME-menu terugzetten.

Vergeet je dat, dan ziet de app de andere bestanden en waarschuwt hij je. Ga je toch door, dan verplaatst de app ze naar `3ds/kor-feature-unlock/backup` en zet hij die mod daarmee uit. Met **Remove all patches** komt die mod weer terug.

![Verwijder eerst andere mods voor het HOME-menu](../images/warning-en.png)

## 3. Kopieer de app en stel Luma3DS in

1. Zet het systeem uit en plaats de SD-kaart in je pc. Download `3ds-kor-feature-unlock-v1.4.zip` van de pagina Releases, pak het uit en kopieer de mappen `3ds` en `gm9` naar de hoofdmap van de SD-kaart.
2. Plaats de SD-kaart weer in het systeem. **Houd SELECT ingedrukt** terwijl je het systeem aanzet.
3. Zet in het Luma3DS-menu **Enable game patching** en **Enable loading external FIRMs and modules** aan en druk op START om op te slaan.

## 4. De eerste keer: systeemapps downloaden, daarna GodMode9

Een echt systeem laat apps de bestanden van andere systeemapps, zoals het HOME-menu, niet lezen. Daarom kopieert GodMode9 ze één keer naar de SD-kaart. Tot die tijd toont de app alleen de knoppen van dit deel. Volg de stappen hieronder in deze volgorde, dan hoef je GodMode9 maar één keer te openen.

![Step 1: Get the system apps](../images/prep-en.png)

1. Open de Homebrew Launcher en start **3DS KOR Feature Unlock**. Voor NNID en Miiverse tik je op **Step 1: Get the system apps** en dan op **Continue**: de app downloadt tot 32 MB aan systeemapps van de server van Nintendo en installeert ze (wifi nodig). Wil je alleen thema's en badges, dan kun je deze stap overslaan.
2. Sluit de app. Zet het systeem uit. **Houd START ingedrukt** terwijl je het aanzet en kies **GodMode9** in het menu van Luma3DS.
3. Druk op de **HOME-knop** en kies **Scripts...** en daarna **kor-feature-unlock**. Bevestig met A.
4. Vraagt GodMode9 om toestemming om naar de SD-kaart te schrijven, druk dan op de knoppen die op het scherm staan. Het script hoeft nooit naar het systeemgeheugen (SysNAND) te schrijven: vraagt GodMode9 daar toestemming voor, annuleer dan.
5. Verschijnt **Done.**, druk dan op A. Druk daarna nog eens op de HOME-knop en kies **Poweroff system**.
6. Zet het systeem aan en start de app. Nu toont de app de knoppen van deel 5 en 6.

![De eerste keer: systeemapps downloaden, daarna GodMode9](../images/gm9-en.png)

Het script leest het systeemgeheugen alleen uit. Het schrijft ongeveer 7 MB aan kopieën naar `3ds/kor-feature-unlock/source` op de SD-kaart. De app vergelijkt elke kopie met het origineel voordat hij die gebruikt.

Sla je de systeemapps over en zet je NNID en Miiverse later aan, dan installeert de app ze op dat moment en vraagt hij je het script nog een keer uit te voeren. Na een systeemupdate moet je het script opnieuw uitvoeren. 

De app en het script werken alleen op de Koreaanse firmware. Gebruik je een EmuNAND, start de app dan één keer in de EmuNAND vóór het script. Het script kopieert dan uit de EmuNAND. Een systeem dat naar de Koreaanse regio is omgezet, zou ook moeten werken. SysNAND en EmuNAND gebruiken dezelfde map `luma`. Houd voor NNID en Miiverse ook de SysNAND op de nieuwste systeemversie: een oudere start met deze patches mogelijk niet op. De Amerikaanse Systeeminstellingen worden niet geïnstalleerd. De app slaat ze alleen als bestand op de SD-kaart op, om de banner ervan te gebruiken, en verwijdert dat bestand na het kopiëren.

## 5. Thema's en badges

1. Open de Homebrew Launcher en start **3DS KOR Feature Unlock**.
2. Tik op **Themes: Turn on** en dan op **Continue**. Het duurt een paar seconden. Doe voor badges hetzelfde met **Badges: Turn on**.
3. Tik op **Restart the console**.
4. Open de instellingen van het HOME-menu (linksboven). Daar staat nu het themamenu.

De themawinkel van Nintendo is gesloten. Zet je eigen thema's erop met [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) en je eigen badges met [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases). GYTB heeft een gekoppelde Nintendo Network ID nodig.

## 6. Alles, met NNID en Miiverse

> **Op een Koreaans systeem kun je geen nieuwe ID maken.** We hebben het op een echt systeem geprobeerd en kregen de fouten 022-5432 en 022-2402. Maak het account aan op de website [pretendo.network](https://pretendo.network/account/register); op het systeem koppel je het alleen.

1. Maak een Pretendo-account aan op [pretendo.network](https://pretendo.network/account/register). Doe dit zelf en geef je wachtwoord aan niemand.
2. Installeer [Nimbus](https://github.com/PretendoNetwork/nimbus/releases), start het één keer, kies **Pretendo** en wacht tot het klaar is.
3. Start **3DS KOR Feature Unlock** en tik op **Turn everything on** en dan op **Continue**.
4. Wacht. Dat duurt een paar minuten. Zet het systeem niet uit.
5. Tik op **Restart the console**.
6. Open de Systeeminstellingen, tik op de knop Nintendo Network ID, kies `만들어 둔 ID 등록` (een bestaande ID koppelen) en voer je accountgegevens in.
7. Open Miiverse met het groene pictogram in het HOME-menu.

**Verschijnt fout 022-5432 bij het koppelen van het account of bij het openen van Miiverse,** probeer dan dit: schakel in Nimbus over naar **Nintendo** en open één keer de Nintendo eShop. Een fout in de eShop maakt niet uit. Schakel daarna in Nimbus terug naar **Pretendo** en meld je opnieuw aan. Bij één gebruiker was het daarmee opgelost.

De gebruikersovereenkomst tijdens het instellen komt van de server van Pretendo. Die is er in English, Español en Français, maar nog niet in het Koreaans. Na een update van Nimbus kan de app melden dat NNID en Miiverse opnieuw aan moeten: tik dan nog een keer op **Turn everything on**. Alleen NNID en Miiverse aanzetten? Tik dan op **NNID and Miiverse: Turn on** in plaats van **Turn everything on**.

## 7. Functies uitzetten of alle patches verwijderen

Staat een functie aan, dan staat er op de knop ervan **Turn off**. Tik erop, dan op **Continue**, en start het systeem opnieuw op: alleen die functie gaat uit. **Remove all patches** zet alles uit en zet je eerdere bestanden terug. De systeemapps van Nintendo's server blijven in het systeem. Je ziet ze niet en ze doen geen kwaad.

Als badges uit staan en de NNID van het systeem niet die is waarmee ze zijn verkregen, haalt het HOME-menu alle geplaatste badges weg. Maak eerst met Checkpoint een back-up van ExtData `14D1` als je je indeling wilt bewaren.

## 8. Als er iets misgaat

**Het HOME-menu start niet**  
Zet het systeem uit. Houd SELECT ingedrukt terwijl je het aanzet, zet Enable game patching uit en druk op START. Het HOME-menu start dan zonder wijzigingen. Tik daarna in de app op Remove all patches.

**Het systeem komt niet eens bij het HOME-menu**  
Plaats de SD-kaart in een pc en verwijder `luma/sysmodules/0004013000008002.ips`.

**Alles staat aan, maar er is niets veranderd**  
Controleer de twee instellingen van Luma3DS. De app toont ze op het bovenste scherm.

**De app zegt dat het HOME-menu niet het origineel is**  
Er is een aangepast HOME-menu als CIA geïnstalleerd. Verwijder dat eerst, zie deel 2.

**De app zegt dat een gekopieerd bestand niet het origineel is**  
Voer het GodMode9-script opnieuw uit (deel 4). Blijft de melding, dan is een systeemapp vervangen, bijvoorbeeld door een aangepast HOME-menu dat als CIA is geïnstalleerd. Zie deel 2.

**De app zegt dat het Koreaanse lettertype niet het origineel is**  
Er is een ander lettertype over het Koreaanse lettertype van de console geïnstalleerd, bijvoorbeeld een gecombineerd Koreaans en Japans lettertype. **Keep the current font** maakt de letters voor webpagina's uit het aanwezige lettertype en laat het systeemgeheugen met rust. **Restore the original font** downloadt het lettertype van Nintendo's updateserver en installeert het eroverheen (wifi nodig, testfunctie). Maak eerst een back-up van de NAND en laad de console op; start hem daarna opnieuw op. Zegt de app dat de stroom niet uit mag, laat de console dan aan en druk op de knop om het lettertype opnieuw te installeren.

**De app zegt dat het originele Koreaanse lettertype is gedownload**  
Het Koreaanse lettertype van de console is vervangen of kan niet worden gelezen. De app bewaart het origineel van Nintendo's server op de SD-kaart. Het lettertype in de console blijft zoals het is. Voer het GodMode9-script nog een keer uit (deel 4) en tik in de app opnieuw op dezelfde knop.

**GodMode9 toont Not found in this console**  
Start eerst de app en tik op **NNID and Miiverse: Turn on**: die installeert de ontbrekende systeemapps. Voer daarna het script opnieuw uit.

**De download mislukt**  
Controleer de wifi en de vrije ruimte en tik nog een keer op Turn everything on. De app gaat verder met wat nog ontbreekt.

## 9. Geteste systemen

Op echte systemen is alleen hiermee getest:

| Systeem | Systeemversie | Luma3DS | Wat er getest is |
|---|---|---|---|
| Oudere 3DS (Korea) | 11.16.0-42K | 13.5 | **Met deze app zelf** getest, via de kopieerstap in GodMode9 en Turn everything on: thema's, badges, NNID-instellingen met een bestaande ID, Miiverse inclusief tekenen. Ook getest: elke functie apart aan- en uitzetten met de eigen knop, en Remove all patches. Een EmuNAND is niet op een echt systeem geprobeerd |

**Verder is er niets op een echt systeem getest.** Andere regio's, modellen en versies zijn hooguit in een emulator of simulatie geprobeerd. Maak eerst een back-up van de SD-kaart en laat ons in een issue weten hoe het ging. De automatische reparatie uit versie 1.1 is alleen op een pc getest, niet op een systeem.
