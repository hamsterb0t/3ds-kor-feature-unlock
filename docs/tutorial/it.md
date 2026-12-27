# 3DS KOR Feature Unlock

[한국어](ko.md) · [English](en.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · **Italiano** · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

Sui 3DS coreani mancano temi, stemmi (badge), ID Nintendo Network e Miiverse. Questa app li attiva direttamente sulla console, con i testi in coreano.

![Turn everything on](../images/main-en.png) ![Done](../images/done-en.png)

- **Temi e stemmi** nel menu HOME
- **Impostazioni dell'ID Nintendo Network** nelle Impostazioni della console
- **Miiverse** nel menu HOME, con i disegni a mano. Si collega a Pretendo Network, un servizio gestito da fan, non a Nintendo
- Non serve un PC. L'app crea tutto dai file della tua console e scarica le app di sistema mancanti dal server di aggiornamento ufficiale di Nintendo
- Ogni funzione si attiva e si disattiva separatamente, e un solo pulsante rimuove tutte le patch

## 1. Cosa serve

- Un 3DS o 2DS **coreano**. Sulle console di altre regioni l'app non modifica nulla
- **Luma3DS 13 o successivo** (custom firmware). Se non ce l'hai ancora, segui prima [3ds.hacks.guide](https://3ds.hacks.guide/)
- **GodMode9** in `luma/payloads`. Ce l'hai già se hai seguito [3ds.hacks.guide](https://3ds.hacks.guide/)
- L'ultima versione del sistema (11.16.0-42K)
- 24 MB liberi sulla scheda SD
- Per NNID e Miiverse servono anche: Wi-Fi, circa 36 MB liberi nella memoria della console, [Nimbus](https://github.com/PretendoNetwork/nimbus/releases) e un account Pretendo

## 2. Rimuovi prima altre mod del menu HOME

**Usi [Coool Custom Homemenu](https://github.com/cooolgamer/Custom-Homemenu-3DS) o un'altra patch dei temi per console coreane? Rimuovila prima di iniziare.** Quella patch e questa app usano la stessa cartella, `luma/titles/000400300000A902`. Insieme entrano in conflitto e il menu HOME potrebbe non avviarsi più.

1. Apri la parte [How to uninstall ?](https://github.com/cooolgamer/Custom-Homemenu-3DS#how-to-uninstall-) nella pagina di quel progetto.
2. Metodo abituale: elimina la cartella che avevi copiato, `luma/titles/000400300000A902`.
3. Se in passato l'hai installata come CIA, segui la parte sui CIA di quella pagina. In questo caso il menu HOME originale si può ripristinare solo con uno script di GodMode9.

Se te ne dimentichi, l'app trova gli altri file e ti avvisa. Se continui, li sposta in `3ds/kor-feature-unlock/backup` e disattiva quella mod. Con **Remove all patches** la mod torna come prima.

![Rimuovi prima altre mod del menu HOME](../images/warning-en.png)

## 3. Copia l'app e imposta Luma3DS

1. Spegni la console e inserisci la scheda SD nel PC. Scarica `3ds-kor-feature-unlock-v1.4.zip` dalla pagina Releases, estrailo e copia le cartelle `3ds` e `gm9` nella cartella principale (root) della scheda SD.
2. Rimetti la scheda SD nella console. **Tieni premuto SELECT** mentre la accendi.
3. Nel menu di Luma3DS attiva **Enable game patching** e **Enable loading external FIRMs and modules**, poi premi START per salvare.

## 4. La prima volta: app di sistema, poi GodMode9

Una console vera non permette alle app di leggere i file di altre app di sistema, come il menu HOME. Per questo GodMode9 li copia una volta sulla scheda SD. Finché non lo fai, l'app mostra solo i pulsanti di questa sezione. Segui i passaggi in quest'ordine: così dovrai usare GodMode9 una volta sola.

![Step 1: Get the system apps](../images/prep-en.png)

1. Apri l'Homebrew Launcher e avvia **3DS KOR Feature Unlock**. Se vuoi anche NNID e Miiverse, tocca **Step 1: Get the system apps** e poi **Continue**: l'app scarica dal server di Nintendo fino a 32 MB di app di sistema e le installa (serve il Wi-Fi). Se ti servono solo temi e stemmi, puoi saltare questo passaggio.
2. Chiudi l'app. Spegni la console. **Tieni premuto START** mentre la accendi e scegli **GodMode9** nel menu di Luma3DS.
3. Premi il **pulsante HOME** e scegli **Scripts...**, poi **kor-feature-unlock**. Conferma con A.
4. Se GodMode9 chiede il permesso di scrivere sulla scheda SD, premi i pulsanti che ti indica sullo schermo. Lo script non ha mai bisogno di scrivere nella memoria della console (SysNAND): se GodMode9 chiede questo permesso, annulla.
5. Quando compare **Done.**, premi A. Premi di nuovo il pulsante HOME e scegli **Poweroff system** per spegnere la console.
6. Accendi la console e avvia l'app. Ora mostra i pulsanti delle sezioni 5 e 6.

![La prima volta: app di sistema, poi GodMode9](../images/gm9-en.png)

Lo script si limita a leggere la memoria della console. Scrive sulla scheda SD circa 7 MB di copie, in `3ds/kor-feature-unlock/source`. Prima di usare ogni copia, l'app la confronta con l'originale.

Se salti il download delle app di sistema e attivi NNID e Miiverse più tardi, l'app le installa in quel momento e ti chiede di eseguire di nuovo lo script. Esegui di nuovo lo script anche dopo ogni aggiornamento di sistema. 

L'app e lo script funzionano solo con il firmware coreano. Se usi una EmuNAND, prima di eseguire lo script avvia una volta l'app nella EmuNAND: così lo script copierà i file dalla EmuNAND. Dovrebbe funzionare anche una console passata alla regione coreana. SysNAND ed EmuNAND usano la stessa cartella `luma`. Per NNID e Miiverse tieni anche la SysNAND all'ultima versione di sistema: una più vecchia potrebbe non avviarsi con queste patch. La versione americana delle Impostazioni della console non viene installata: l'app la salva solo come file sulla scheda SD per usarne il banner, e cancella il file al termine della copia.

## 5. Temi e stemmi

1. Apri l'Homebrew Launcher e avvia **3DS KOR Feature Unlock**.
2. Tocca **Themes: Turn on**, poi **Continue**. Ci vogliono pochi secondi. Per gli stemmi fai lo stesso con **Badges: Turn on**.
3. Tocca **Restart the console**.
4. Apri le impostazioni del menu HOME (in alto a sinistra). Ora c'è il menu dei temi.

Il negozio dei temi di Nintendo ha chiuso. Puoi aggiungere temi tuoi con [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS/releases) e stemmi tuoi con [GYTB](https://github.com/MechanicalDragon0687/GYTB/releases). GYTB richiede un ID Nintendo Network collegato.

## 6. Tutto, con NNID e Miiverse

> **Su una console coreana non si può creare un nuovo ID.** L'abbiamo provato su una console vera e sono comparsi gli errori 022-5432 e 022-2402. Crea l'account sul sito [pretendo.network](https://pretendo.network/account/register) e sulla console limitati a collegarlo.

1. Crea un account Pretendo su [pretendo.network](https://pretendo.network/account/register). Crealo tu stesso e non dare mai la password a nessuno.
2. Installa [Nimbus](https://github.com/PretendoNetwork/nimbus/releases), avvialo una volta, scegli **Pretendo** e attendi che finisca.
3. Avvia **3DS KOR Feature Unlock** e tocca **Turn everything on**, poi **Continue**.
4. Attendi. Ci vuole qualche minuto. Non spegnere la console.
5. Tocca **Restart the console**.
6. Apri le Impostazioni della console, tocca il pulsante ID Nintendo Network, scegli `만들어 둔 ID 등록` (collega un ID esistente) e inserisci i dati del tuo account.
7. Apri Miiverse dalla sua icona verde nel menu HOME.

**Se compare l'errore 022-5432 quando colleghi l'account o apri Miiverse,** prova così: in Nimbus passa a **Nintendo** e apri una volta il Nintendo eShop. Se l'eShop mostra un errore, non importa. Poi in Nimbus torna a **Pretendo** e accedi di nuovo. Un utente ha risolto in questo modo.

Le condizioni d'uso mostrate durante la configurazione arrivano dal server di Pretendo. Sono disponibili in English, Español e Français, ma non ancora in coreano. Dopo un aggiornamento di Nimbus l'app potrebbe chiederti di riattivare NNID e Miiverse: tocca di nuovo **Turn everything on**. Per attivare solo NNID e Miiverse, tocca **NNID and Miiverse: Turn on** invece di **Turn everything on**.

## 7. Disattivare le funzioni o rimuovere tutte le patch

Quando una funzione è attiva, il suo pulsante mostra **Turn off**. Toccalo, poi tocca **Continue** e riavvia la console: si disattiva solo quella funzione. **Remove all patches** disattiva tutto e rimette al loro posto i file di prima. Le app di sistema scaricate dal server di Nintendo restano nella console, ma non si vedono e non fanno danni.

Se disattivi gli stemmi e l'NNID della console non è quello con cui sono stati ottenuti, il menu HOME toglie tutti gli stemmi che avevi sistemato. Se vuoi conservarne la disposizione, prima fai un backup dell'ExtData `14D1` con Checkpoint.

## 8. Se qualcosa non va

**Il menu HOME non si avvia**  
Spegni la console. Riaccendila tenendo premuto SELECT, disattiva Enable game patching e premi START: si avvia il menu HOME originale. Poi usa Remove all patches nell'app.

**La console non arriva nemmeno al menu HOME**  
Metti la scheda SD in un PC ed elimina `luma/sysmodules/0004013000008002.ips`.

**È tutto attivo, ma non è cambiato nulla**  
Controlla le due impostazioni di Luma3DS: l'app mostra sullo schermo superiore se sono attive.

**L'app dice che il menu HOME non è l'originale**  
Un menu HOME personalizzato è stato installato come CIA. Rimuovilo prima (vedi la sezione 2).

**L'app dice che un file copiato non è l'originale**  
Esegui di nuovo lo script di GodMode9 (sezione 4). Se il messaggio resta, un'app di sistema della console è stata sostituita, per esempio da un menu HOME personalizzato installato come CIA. Vedi la sezione 2.

**L'app dice che il font coreano non è l'originale**  
Sopra il font coreano della console ne è stato installato un altro, per esempio uno combinato coreano e giapponese. **Keep the current font** crea le lettere per le pagine web dal font presente e non tocca la memoria della console. **Restore the original font** scarica il font di Nintendo dal server di aggiornamento e lo installa al posto dell'altro (serve il Wi-Fi, funzione di prova). Prima fai un backup della NAND e carica la console; dopo, riavviala. Se l'app dice di non spegnere, lascia la console accesa e premi il pulsante per installare di nuovo il font.

**L'app dice di aver scaricato il font coreano originale**  
Il font coreano della console è stato sostituito o non è leggibile. L'app salva quello originale, dal server di Nintendo, sulla scheda SD. Il font della console non viene modificato. Esegui di nuovo lo script di GodMode9 (sezione 4), poi tocca lo stesso pulsante nell'app.

**GodMode9 mostra Not found in this console**  
Prima avvia l'app e tocca **NNID and Miiverse: Turn on**: installa le app di sistema mancanti. Poi esegui di nuovo lo script.

**Il download non riesce**  
Controlla il Wi-Fi e lo spazio libero, poi tocca di nuovo Turn everything on. Il download riprende dalla parte mancante.

## 9. Console provate

Per le prove sono state usate solo queste console vere:

| Console | Versione del sistema | Luma3DS | Cosa è stato provato |
|---|---|---|---|
| 3DS vecchio modello (Corea) | 11.16.0-42K | 13.5 | **L'app stessa**, passando per la copia con GodMode9 e per Turn everything on: temi, stemmi, impostazioni dell'NNID con un ID esistente, Miiverse con i disegni a mano. Provati anche: l'attivazione e la disattivazione di ogni funzione con il suo pulsante e Remove all patches. La EmuNAND non è stata provata su una console vera |

**Nient'altro è stato provato su una console vera.** Altre regioni, modelli e versioni sono stati provati al massimo in un emulatore o con una simulazione. Fai prima una copia di backup della scheda SD e facci sapere com'è andata aprendo una issue. La riparazione automatica aggiunta nella versione 1.1 è stata provata solo su PC, non su una console.
