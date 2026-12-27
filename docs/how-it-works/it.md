# Come funziona 3DS KOR Feature Unlock

[English](en.md) · [한국어](ko.md) · [日本語](ja.md) · [简体中文](zh_cn.md) · [繁體中文](zh_tw.md) · [Français](fr.md) · [Deutsch](de.md) · **Italiano** · [Español](es.md) · [Português](pt.md) · [Nederlands](nl.md) · [Русский](ru.md)

Questa pagina spiega che cosa modifica davvero l'app e perché serve ogni modifica. Non ti serve per usare l'app. Per quello c'è la [guida](../tutorial/it.md).

Termini usati qui:

- **Title ID**: il numero di un programma nella console. Quello del menu HOME coreano è `000400300000A902`.
- **RomFS**: i file di dati di un programma, come testi, immagini e disposizione delle schermate.
- **Gli indirizzi** come `0x00280BDC` sono punti del codice del programma (`code.bin`) così come si trova in memoria, dove il codice inizia a `0x00100000`. In un file di patch (`code.ips`) lo stesso punto ha l'indirizzo meno `0x100000`.

## 1. L'idea in breve

Il firmware coreano è stato creato dalla stessa base degli altri. La maggior parte del codice e delle schermate per temi, stemmi (badge), ID Nintendo Network (NNID) e Miiverse è ancora al suo interno. Queste funzioni sono disattivate in tre modi:

1. **Un controllo della regione.** Il numero di regione della Corea è 5. Il codice dice "se la regione è 5, nascondi questo pulsante".
2. **Testi vuoti.** I file di testo coreani hanno le voci per queste funzioni, ma dentro non c'è scritto nulla.
3. **App di sistema mancanti.** Le impostazioni dell'NNID e Miiverse sono programmi separati, mai usciti in Corea.

L'app quindi non aggiunge funzioni nuove. Inverte i controlli, riempie i testi vuoti e installa i programmi mancanti.

## 2. Come si modifica un programma senza scriverci sopra

Il menu HOME e le Impostazioni della console, nella memoria della console (NAND), **non vengono mai modificati**. [Luma3DS](https://github.com/LumaTeam/Luma3DS) applica le modifiche ogni volta che un programma viene caricato:

| File sulla scheda SD | Che cosa ne fa Luma3DS | Impostazione di Luma3DS |
|---|---|---|
| `luma/titles/<title ID>/code.ips` | cambia alcuni byte del codice in memoria | Enable game patching |
| `luma/titles/<title ID>/romfs/...` | dà al programma questo file quando il programma chiede il proprio file con quel nome (LayeredFS) | Enable game patching |
| `luma/sysmodules/<title ID>.ips` | come `code.ips`, ma per un modulo di sistema che si avvia con la console | Enable loading external FIRMs and modules |

Se i file vengono eliminati o l'impostazione viene disattivata, si avvia di nuovo il programma originale.

Una patch va bene per una sola versione di un programma, perché gli indirizzi si spostano a ogni versione. Per questo l'app controlla prima le versioni e si ferma se una è diversa:

| Programma | Title ID | Versione |
|---|---|---|
| Menu HOME | `000400300000A902` | 15361 |
| Impostazioni della console | `0004001000027000` | 7168 |
| la schermata di accesso di Miiverse | `000400300000E302` | 22530 |
| NS, il modulo che avvia i programmi | `0004013000008002` | 23553 |

## 3. Temi

Nel menu HOME vengono cambiate quattro istruzioni.

**Il pulsante.** La finestra delle impostazioni del menu HOME ha un gruppo con il pulsante dei temi. Su una console coreana un'animazione nasconde quel gruppo: il fotogramma 1 significa nascosto, il fotogramma 0 significa visibile. All'indirizzo `0x00280BDC` il numero 1 diventa 0.

**Il posto dei temi.** I temi si trovano sulla scheda SD, in una cartella "ExtData" con un numero. La funzione a `0x00220944` fornisce il numero che corrisponde alla regione: `2CC` per il Giappone, `2CD` per gli USA, `2CE` per l'Europa e 0 per ogni altra regione. Con 0 il menu dei temi funziona, ma usa una cartella che nessun altro programma conosce. Tre istruzioni (`0x00220948`, `0x0022094C`, `0x0022095C`) lo fanno diventare `2CF`. È il numero che [Anemone3DS](https://github.com/astronautlevel2/Anemone3DS) usa per le console coreane, quindi i temi che installi con quell'app compaiono nel menu HOME.

**I testi.** Dei 589 testi del menu HOME coreano, 147 sono vuoti. L'app li riempie con testi in coreano.

## 4. Stemmi

Nel menu HOME coreano la schermata degli stemmi è completa, e il suo pulsante compare quando sulla scheda SD ci sono dati degli stemmi (ExtData `14D1`). A bloccare tutto è un controllo a `0x0026F524`: confronta l'NNID nel file degli stemmi con l'NNID della console. Se sono diversi, **tutti gli stemmi vengono tolti**. Una console senza NNID ha il numero 0, quindi gli stemmi con un altro numero non corrispondono mai.

Viene cambiata una sola istruzione (`0x0026F54C`), in modo che il risultato sia sempre "uguale".

È anche il motivo per cui la guida ti mette in guardia prima di disattivare gli stemmi: il menu HOME originale ripete allora questo controllo e, se i numeri sono diversi, toglie gli stemmi.

## 5. NNID e Miiverse

Questa è la parte più grande. Vengono modificati quattro programmi della console coreana e quattro di quella americana.

### 5.1 Le app di sistema mancanti

A una console coreana mancano sette titoli di sistema. L'app scarica quelli americani dal server di aggiornamento di Nintendo, lo stesso da cui le console ricevono gli aggiornamenti:

| Title ID | Che cos'è | Dimensione |
|---|---|---|
| `000400100002C000` | impostazioni dell'NNID | 5,0 MB |
| `0004001B00018002` | pagine per le impostazioni dell'NNID | 3,1 MB |
| `0004001B00018102` | pagine che Miiverse mostra senza connessione | 0,9 MB |
| `0004001B00018202` | caratteri (font) usati da entrambi | 12,0 MB |
| `000400300000BD02` | Miiverse | 4,9 MB |
| `0004003000008B02` | pubblicazione su Miiverse da un gioco | 1,2 MB |
| `000400300000F602` | la lavagna da disegno | 0,8 MB |

- Vengono installati **senza modifiche**. Sono firmati da Nintendo e la console controlla le firme come fa per un aggiornamento.
- L'app conosce lo SHA-256 dell'elenco dei contenuti (TMD) di ogni titolo. Tutto ciò che è diverso viene rifiutato prima dell'installazione.
- L'app comunica con il server tramite un proprio piccolo codice HTTP, non tramite il servizio HTTP della console. [Nimbus](https://github.com/PretendoNetwork/nimbus) modifica infatti quel servizio in modo che gli indirizzi di Nintendo portino a Pretendo, e il server di aggiornamento non si troverebbe.
- Vengono scaricate anche le Impostazioni della console americane (`0004001000021000`), ma solo salvate come file. Se ne prende un'immagine (vedi 5.3), poi il file viene eliminato. Non vengono mai installate.

### 5.2 Menu HOME: il pulsante di Miiverse

Con tutte le funzioni attive, la patch del menu HOME ha 233 record da 4 byte: 4 per i temi, 1 per gli stemmi e 228 per Miiverse. Ne servono così tanti perché non si tratta solo di un controllo: per la Corea mancano anche piccoli pezzi di codice.

- Il pulsante in basso e quello corrispondente nella finestra sopra un gioco in pausa sono nascosti. Questi controlli vengono invertiti.
- Due tabelle dicono quale programma corrisponde a quale pulsante (`0x002254CC` e `0x0021E0CC`). La colonna coreana riceve i numeri dei programmi americani per Miiverse, pubblicazione e impostazioni dell'NNID.
- Mancava il codice per toccare il pulsante, per premere A quando è selezionato, per raggiungerlo con la croce direzionale e per l'immagine sullo schermo superiore. L'app mette brevi pezzi di codice nuovo al posto di funzioni che nel menu HOME coreano non vengono mai chiamate (tra `0x00221F34` e `0x002222F0`). Lo spazio libero alla fine del programma non si può usare: Luma3DS ci mette il proprio codice.
- Il menu HOME tiene un numero che indica che cosa sta aprendo. Il numero usato per Miiverse (`0xD8`) è usato anche dal collegamento alle **impostazioni della console** nelle impostazioni del menu HOME. Per questo il pulsante Miiverse lascia un segno in memoria, e il codice nuovo viene eseguito solo se il segno è presente. Altrimenti viene eseguito il codice originale, invariato.

### 5.3 Impostazioni della console: il quinto pulsante

Le Impostazioni della console hanno una disposizione con quattro pulsanti e una con cinque. Il file che descrive la prima pagina dice cinque, ma per la Corea il codice riporta il numero a quattro. L'app annulla questo cambiamento:

| Indirizzo | Prima | Dopo |
|---|---|---|
| `0x00231C54` | 4 pulsanti | 5 pulsanti |
| `0x00231D34` | disposizione `Top_D_01` | disposizione `Top_D_02` |
| `0x00270D78` | nessun nome per il quinto pulsante | il suo nome |
| `0x001D0F18` | apre il titolo `2C200`, mai uscito | apre `2C000`, le impostazioni dell'NNID americane |
| `0x0019C058` | richiede condizioni d'uso più recenti | vedi 5.5 |

Lo schermo superiore del menu HOME mostra anche un piccolo modello delle Impostazioni della console con i loro pulsanti. Luma3DS non può sostituire questa immagine (si trova in una parte chiamata ExeFS). Perciò il menu HOME viene modificato in modo che, solo per questo programma, apra `banner_mset.bin` dalla scheda SD. Se il file non c'è, usa l'originale. L'app crea il file dal modello americano con cinque pulsanti e dall'immagine del titolo in coreano della tua console.

### 5.4 NS: avviare il programma giusto

I programmi si richiamano tra loro con un numero breve (AppID), per esempio `117` per Miiverse. All'accensione della console il modulo NS crea una tabella che dice a quale titolo corrisponde ogni numero. Per la Corea i numeri di Miiverse e della pubblicazione portano ai titoli giapponesi, che non ci sono. Quattro istruzioni vengono cambiate per leggere invece la colonna americana (`luma/sysmodules/0004013000008002.ips`).

### 5.5 I programmi americani: la lingua coreana

I programmi americani si aspettano una console americana. Su una coreana cercano file coreani che non hanno. Le loro patch sono piccole:

- **Da dove arrivano le pagine.** Le pagine si trovano in titoli di dati separati, che Luma3DS non può modificare. I programmi vengono quindi modificati per cercarle nella propria RomFS (`file:///rom:/`), dove LayeredFS può aggiungere file. Allo stesso modo viene cambiato un elenco di indirizzi consentiti all'interno del programma. Poi l'app mette le pagine in quella RomFS, con i testi in coreano.
- **Le condizioni d'uso.** I programmi richiedono la versione 1.2 o 1.3 delle condizioni d'uso della rete di Nintendo. Una console coreana può salvare solo "accettata la 1.0". Senza modifiche la richiesta tornerebbe ogni volta e la connessione non avverrebbe. Ora i programmi richiedono la 1.0. Se non hai mai accettato le condizioni, la richiesta compare comunque.
- **Il tipo di tastiera.** Per l'ID e la password i programmi chiedono i tipi di tastiera 4 e 5, che la tastiera coreana rifiuta. Ricevono il tipo 3, quello per gli indirizzi e-mail. I controlli su ID e password restano, e la password è sempre nascosta.
- **La data in alto.** Il font americano non contiene il coreano, quindi il giorno della settimana restava vuoto. Ora i programmi usano il font coreano della tua console.

**Due programmi senza LayeredFS.** Nella lavagna da disegno (`F602`) e nella schermata di accesso (`E302`, già presente nella console coreana) Luma3DS non trova i punti che gli servono per LayeredFS, e questi programmi si bloccano se c'è una cartella `romfs`. Per questi due i testi coreani sono dentro il `code.ips` stesso, con un breve pezzo di codice che li mette al posto di quelli vuoti o in inglese.

### 5.6 Nimbus

Il servizio Miiverse vero e proprio ha chiuso nel 2017. [Pretendo Network](https://pretendo.network), gestito da fan, offre un servizio sostitutivo, e Nimbus vi collega la console. Anche Nimbus ha un `code.ips` per Miiverse, ma Luma3DS ne legge solo uno per ogni titolo. Perciò l'app **unisce** i due:

- I record uguali vengono tenuti una volta sola.
- Se entrambi vogliono cambiare lo stesso punto in modo diverso, l'app si ferma e ti avvisa.
- Il file di Nimbus viene conservato come `nimbus_original.ips` e rimesso al suo posto da **Remove all patches**.
- Se in seguito una versione più recente di Nimbus sovrascrive il file unito, l'app se ne accorge e ti chiede di riattivare la funzione.

### 5.7 Caratteri coreani per le pagine web

Miiverse e le impostazioni dell'NNID sono in parte pagine web, e il loro browser legge solo font TrueType. Il font americano non ha caratteri coreani, e noi non abbiamo il diritto di includerne uno. Il font di sistema coreano della console è fatto di immagini: ogni carattere è una piccola immagine di 24 × 26 punti in 16 tonalità di grigio.

L'app trasforma queste immagini in contorni. Un punto grigio diventa un quadrato riempito in parte, dal lato del vicino più scuro, poi viene tracciato il bordo dell'area riempita. Il risultato è un font TrueType di 1,6 MB. (Le pagine rifiutano i font di oltre 2,6 MB circa.) Tutte le console con lo stesso font di sistema ottengono esattamente lo stesso file, quindi viene controllato anche il suo SHA-256.

## 6. Nessun file di Nintendo: le regole di costruzione

I file finiti contengono testi e disposizioni di schermate di Nintendo, quindi non si possono condividere. Al loro posto l'app ha `data/kit.bin` (149 KB), un elenco di regole di costruzione per 276 file. Ogni regola è una serie di passaggi di due tipi:

```
copia      200 byte dal file A della tua console, a partire da 1000
inserisci  "테마 변경"                                (un testo nostro)
copia      il resto del file A
```

L'app legge l'originale dalla tua console, ne controlla lo SHA-256, segue i passaggi e controlla lo SHA-256 del risultato. Così ogni console ottiene esattamente i file che sono stati provati, oppure un errore chiaro. `tools/make_kit.py` descrive il formato.

## 7. Perché GodMode9 serve una volta

Una console vera permette a un'app di leggere solo i propri file. Se un'app chiede la RomFS del menu HOME, la risposta è l'errore `D9004676`. (Gli emulatori non fanno questo controllo.) [GodMode9](https://github.com/d0k3/GodMode9) si avvia prima del sistema e può leggere tutto.

Per questo lo script `gm9/kor-feature-unlock.gm9` copia circa 7 MB in `3ds/kor-feature-unlock/source/`. Si limita a leggere la NAND e scrive solo in quella cartella. Prima controlla che ci sia il menu HOME coreano.

Una console può avere due sistemi, SysNAND ed EmuNAND. L'app lascia un piccolo file (`emunand`) se è stata avviata in una EmuNAND. Lo script lo cerca e legge lo stesso sistema. Se lì il menu HOME coreano non c'è, lo cerca nell'altro sistema e nelle altre EmuNAND. Non guarda la regione in `SecureInfo_A`: una console passata alla regione coreana vi conserva quella vecchia, e Luma3DS fa leggere al sistema `SecureInfo_C`.

## 8. Ordine delle operazioni

1. Controllare le versioni, lo spazio libero e Nimbus.
2. Installare i titoli di sistema mancanti (solo per NNID e Miiverse).
3. Creare tutti i file in `3ds/kor-feature-unlock/new/` e controllarli uno per uno. Se qui qualcosa non riesce, in `luma/` non è cambiato nulla.
4. Spostare da `luma/` a `3ds/kor-feature-unlock/backup/` ciò che è d'intralcio, poi inserire le nuove cartelle.
5. Se uno spostamento non riesce, togliere ciò che era già stato spostato e rimettere i vecchi file.

Ogni cartella creata dall'app contiene `kor-feature-unlock.txt`. L'unico file fuori da una di queste cartelle, la patch per NS, viene riconosciuto dal contenuto. Solo questi elementi vengono poi rimossi, mai i file di un'altra mod. `log.txt` riporta che cosa è stato fatto.

**Perché il menu HOME ha sette patch.** Un titolo può avere un solo `code.ips`, ma ci sono tre funzioni, ognuna con il proprio pulsante. Perciò l'app contiene una patch pronta per ciascuna delle sette combinazioni.

## 9. Che cosa resta e come tornare indietro

**Remove all patches** toglie da `luma/` tutto ciò che l'app ha creato e rimette quello che c'era prima. I sette titoli americani restano nella NAND, ma non c'è più nulla che porti a loro.

Se il menu HOME non si avvia, tieni premuto SELECT mentre accendi la console e disattiva **Enable game patching**. Le modifiche sono solo sulla scheda SD, quindi i programmi originali tornano subito in funzione.

## 10. Limiti

- Solo per il firmware coreano 11.16.0-42K. Un'altra versione ha altri indirizzi.
- Su una console coreana non si può creare un nuovo NNID. L'app permette solo di collegarne uno che esiste già.
- Che cosa è stato provato su una console vera, e che cosa no, è scritto nel [README](../../README.md#what-has-been-tested).
