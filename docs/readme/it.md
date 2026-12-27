[English](../../README.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · **Italiano** · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

# 3DS KOR Feature Unlock

Sui 3DS coreani mancano temi, stemmi (badge), ID Nintendo Network e Miiverse. Questa app li attiva direttamente sulla console, con i testi in coreano.

**[Guida passo passo](../tutorial/it.md)**: installazione e uso, con immagini. L'app è in coreano e in inglese.

| Pagina principale | Fatto |
|---|---|
| ![Main page](../images/main-en.png) | ![Done](../images/done-en.png) |

Schermate di un vero 3DS coreano. L'ID e il nickname sono coperti:

| Miiverse nel menu HOME | Impostazioni di temi e stemmi | Avvio di Miiverse |
|---|---|---|
| ![Miiverse in the HOME Menu](../images/real-home.png) | ![Themes and badges](../images/real-home-settings.png) | ![Miiverse](../images/real-miiverse.png) |
| **Pulsante NNID nelle Impostazioni della console** | **Impostazioni NNID** | **Community di Miiverse** |
| ![System Settings](../images/real-settings.png) | ![NNID settings](../images/real-nnid.png) | ![Miiverse communities](../images/real-miiverse-communities.png) |

> [!IMPORTANT]
> **Rimuovi prima [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) e le altre mod del menu HOME o patch dei temi.** Usano la stessa cartella (`luma/titles/000400300000A902`), quindi entrano in conflitto e il menu HOME potrebbe non avviarsi più. Segui [le istruzioni di disinstallazione di quel progetto](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-), anche se in passato l'avevi installato come CIA.

> [!IMPORTANT]
> **Su una console coreana non si può creare un nuovo ID.** Sulla nostra console sono comparsi gli errori 022-5432 e 022-2402. Crea prima un account Pretendo su [pretendo.network](https://pretendo.network/account/register), poi collegalo sulla console.

> [!NOTE]
> **All'inizio serve usare GodMode9, una volta sola.** Su una console vera le app non possono leggere i file di altre app di sistema, come il menu HOME. Per questo l'app inizia con due passaggi: **Step 1: Get the system apps** (per NNID e Miiverse) e **Step 2: GodMode9**, che mostra come copiare i file con lo script incluso. Lo script legge soltanto la memoria della console e scrive le copie sulla scheda SD. In quest'ordine GodMode9 serve una volta sola. Vedi la sezione 4 della guida.

## Cosa fa

- **Temi e stemmi** nel menu HOME
- **Impostazioni dell'ID Nintendo Network** nelle Impostazioni della console
- **Miiverse** nel menu HOME, con i disegni a mano. Si collega a [Pretendo Network](https://pretendo.network), gestito da fan, e non a Nintendo
- Tutto viene creato sulla tua console a partire dai suoi stessi file, copiati una volta con GodMode9. Le app di sistema mancanti arrivano direttamente dal server di aggiornamento ufficiale di Nintendo
- Ogni funzione ha il suo pulsante per attivarla e disattivarla: **Themes**, **Badges**, **NNID and Miiverse**. **Turn everything on** le attiva tutte e tre
- **Remove all patches** rimuove tutte le patch con un solo pulsante. Se un'altra mod era d'intralcio, viene conservata in una cartella di backup e in quel momento rimessa al suo posto

## Installazione in breve

1. Serve una console **coreana** con il firmware coreano 11.16.0-42K, [Luma3DS](https://github.com/LumaTeam/Luma3DS) 13 o successivo e [GodMode9](https://github.com/d0k3/GodMode9) 2.1.1 o successivo. (SysNAND o una EmuNAND di Luma3DS: l'app e lo script di GodMode9 usano la NAND su cui l'app è stata avviata l'ultima volta e si fermano con qualsiasi altro firmware. Dovrebbe funzionare anche una console passata alla regione coreana.)
2. Rimuovi le altre mod del menu HOME (vedi sopra).
3. Scarica lo zip da **Releases** e copia `3ds` e `gm9` nella cartella principale della scheda SD.
4. Accendi la console tenendo premuto SELECT, attiva **Enable game patching** e **Enable loading external FIRMs and modules** e premi START.
5. Per NNID e Miiverse: crea un account Pretendo sul sito, installa [Nimbus](https://github.com/PretendoNetwork/nimbus) e avvialo una volta.
6. Apri **3DS KOR Feature Unlock** dall'Homebrew Launcher. Per NNID e Miiverse tocca **Step 1: Get the system apps**: l'app scarica fino a 32 MB dal server di aggiornamento di Nintendo (compresa la versione americana delle Impostazioni della console, salvata solo come file sulla scheda SD per il suo banner dello schermo superiore con il pulsante NNID: non viene mai installata e il file viene eliminato dopo la copia). Se vuoi solo temi e stemmi, salta questo passaggio.
7. Copia una volta i file della console: accendila tenendo premuto START, scegli GodMode9, premi HOME, poi **Scripts...** › **kor-feature-unlock**. Spegni la console.
8. Riapri l'app e scegli **Turn everything on**, oppure attiva le singole funzioni con i pulsanti **Themes: Turn on**, **Badges: Turn on** e **NNID and Miiverse: Turn on**. Poi riavvia la console.

## Cosa viene modificato

| Dove | Cosa | Dopo **Remove all patches** |
|---|---|---|
| Scheda SD, `luma/` | patch e testi coreani per il menu HOME, le Impostazioni della console e Miiverse | rimossi; i tuoi file precedenti tornano al loro posto |
| Scheda SD, `3ds/kor-feature-unlock/source` | copie dei file della console, fatte dallo script di GodMode9 | restano. Se vuoi, puoi eliminare la cartella |
| Memoria della console (NAND), solo con NNID e Miiverse | fino a sette piccole app di sistema della console americana, non modificate e firmate da Nintendo | restano. Non compaiono da nessuna parte e non fanno danni |

Se il menu HOME non si avvia: accendi la console tenendo premuto SELECT, disattiva **Enable game patching** e premi START. Se la console non arriva nemmeno al menu HOME, elimina `luma/sysmodules/0004013000008002.ips` da un PC.

## Console provate

| Console | Versione del sistema | Luma3DS | Cosa è stato provato |
|---|---|---|---|
| 3DS vecchio modello (Corea) | 11.16.0-42K | 13.5 | **L'app stessa** sulla SysNAND: Step 1, la copia con GodMode9 2.1.1 e **Turn everything on**; temi, stemmi, impostazioni dell'NNID con un ID esistente, Miiverse con i disegni a mano (con Nimbus 2.2.0 e GYTB 1.0). Provati anche l'attivazione e la disattivazione di ogni funzione con il suo pulsante e **Remove all patches** |

I testi dell'app sono stati rivisti dopo queste prove. I nuovi testi sono stati controllati solo in un emulatore.

**Nient'altro è stato provato su una console vera.** In particolare:

- una EmuNAND, una console passata alla regione coreana e l'arresto con un firmware non coreano. Per questi tre casi è stato eseguito solo lo script di GodMode9, in una simulazione su PC
- i modelli New 3DS e 2DS e altre versioni del sistema o di Luma3DS
- la pubblicazione su Miiverse dall'interno di un gioco

Fai un backup della scheda SD e, se puoi, anche della NAND. Se provi l'app, facci sapere com'è andata aprendo una issue.

## Nessun file di Nintendo

Né questo repository né il download contengono programmi, immagini o caratteri di Nintendo. (Le schermate mostrano solo l'aspetto su una console.) `data/kit.bin` contiene i nostri testi coreani, le nostre modifiche al codice e un elenco delle parti da copiare dai file della console. Ogni file originale viene controllato prima dell'uso e ogni risultato dopo. Non condividere i file creati dall'app né le copie in `3ds/kor-feature-unlock/source`, e non allegarli alle issue.

## Come funziona

Perché queste funzioni sono nascoste sulle console coreane, cosa cambia ogni patch e come vengono creati i file senza includere quelli di Nintendo.

**[Leggi come funziona](../how-it-works/it.md)**

## Per gli sviluppatori

Vedi [docs/BUILD.md](../BUILD.md) (in inglese).

| Cartella | Contenuto |
|---|---|
| `source/` | l'app |
| `data/` | le regole per creare i file, con i testi coreani |
| `gm9/` | lo script di GodMode9 che copia i file della console, creato da `tools/make_gm9.py` |
| `tools/` | crea le regole e prepara il pacchetto da pubblicare |
| `tests/` | test da eseguire su PC |

## Licenza

[MIT License](../../LICENSE). Le librerie hanno le proprie licenze: [THIRD_PARTY.md](../../THIRD_PARTY.md).

Questo è un progetto non ufficiale creato da fan. Non è prodotto né supportato da Nintendo o Pretendo. Nintendo 3DS e Miiverse sono marchi di Nintendo. Usalo a tuo rischio e conserva un backup.
