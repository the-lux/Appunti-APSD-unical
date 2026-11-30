## Capitolo 2 – Dal Calcolo Sequenziale al Calcolo Parallelo

**Calcolo sequenziale**: un unico processore esegue le istruzioni in sequenza (modello Von Neumann). Per sommare 8 numeri servono 7 operazioni.

**Calcolo parallelo**: più processori eseguono istruzioni contemporaneamente. Con 4 CPU la stessa somma richiede solo 3 passi (log₂ n), ma introduce problemi di comunicazione e sincronizzazione.

**Problemi fondamentali del parallelo:**
- *Partizionamento dei task*: come dividere il lavoro equamente tra i processori.
- *Partizionamento dei dati*: come distribuire i dati riducendo le interazioni.
- *Comunicazione e arbitrato*: come far comunicare i processori e gestire i conflitti.

**Perché parallelizzare?** Per velocizzare i calcoli, usare risorse distribuite (es. SETI@home, Folding@home), superare i limiti fisici del calcolo seriale (velocità trasmissione, miniaturizzazione, costo). Le metriche principali sono i **flops** (operazioni floating-point per secondo).

**Legge di Amdahl**: il guadagno massimo di velocità è limitato dalla frazione seriale del codice. Se il 5% del codice è inevitabilmente seriale, lo speedup massimo è 20×, qualunque sia il numero di processori.

**Legge di Moore**: il numero di transistor su un chip raddoppia ogni 18 mesi. Ha portato alla nascita dei processori multi-core, dato che aumentare la frequenza di clock ha raggiunto limiti fisici e termici.

---

## Capitolo 3 – Introduzione al Calcolo Parallelo: Terminologia

Approfondimento dei concetti teorici e terminologici.

**Limiti fisici del calcolo seriale**: a 1 Tflop/s, ogni byte di memoria dovrebbe occupare meno di 3 Å², ovvero la dimensione di un singolo atomo. È impossibile fisicamente.

**Parallelismo automatico nelle macchine moderne**: già presente a livello hardware (bit, pipeline, ILP – Instruction Level Parallelism, thread del SO), ma non basta. Il programmatore deve gestire esplicitamente il parallelismo.

**Gerarchia della memoria**: la differenza di velocità tra CPU e RAM è cresciuta enormemente (da 1:1 nel 1986 a 100:1 nel 2002), rendendo critica l'ottimizzazione dell'accesso alla memoria.

**Classificazione di Flynn (1966):**
- **SISD**: un'istruzione, un dato → computer classico sequenziale.
- **SIMD**: una stessa istruzione su molti dati → GPU, elaborazione vettoriale.
- **MISD**: più istruzioni su un dato → raro, es. crittografia multipla.
- **MIMD**: più istruzioni su più dati → il tipo più comune di parallel computer.

**Memoria condivisa vs. distribuita:**
- *Condivisa (SM)*: tutti i processori accedono alla stessa memoria. Semplice da programmare ma poco scalabile (max ~32–128 processori).
- *Distribuita (DM)*: ogni processore ha la propria memoria locale; la comunicazione avviene tramite scambio di messaggi (Message Passing). Più scalabile.

**Terminologia chiave**: task, task parallelo, granularità (coarse/fine-grain), overhead parallelo, scalabilità, strong/weak scaling.

---

## Capitolo 4 – Modelli e Architetture

**Architettura Von Neumann**: CPU + memoria + bus. Modello base di ogni computer.

**Tassonomia di Flynn** (approfondimento): SISD è il PC classico; SIMD include GPU e array di processori; MIMD è il tipo dominante oggi (cluster, multiprocessori, notebook multi-core).

**Modelli SPMD e MPMD:**
- *SPMD* (Single Program Multiple Data): tutti i processi eseguono lo stesso programma su dati diversi. Base di MPI.
- *MPMD* (Multiple Program Multiple Data): processi diversi eseguono programmi diversi.

**Memoria condivisa – UMA e NUMA:**
- *UMA* (Uniform Memory Access): tutti i processori accedono alla memoria in modo uniforme → macchine SMP.
- *NUMA* (Non-Uniform Memory Access): l'accesso alla memoria di un altro processore è più lento → richiede algoritmi "local-aware".

**Coerenza della cache**: nei sistemi multiprocessore, se un dato è replicato in più cache, le modifiche devono essere propagate. Si usano protocolli di *invalidazione* (la copia viene marcata invalida) o *aggiornamento*.

**False Sharing**: fenomeno in cui due processori accedono a variabili diverse che però cadono nella stessa linea di cache. Ogni scrittura invalida l'intera riga per tutti gli altri, degradando le prestazioni. Si risolve con *padding*.

**Architetture ibride**: combinano memoria condivisa (SMP locale) e distribuita (tra nodi diversi). Richiedono l'uso combinato di OpenMP (per la parte condivisa) e MPI (per la parte distribuita).

**Modelli di programmazione parallela**: Message Passing (MPI), Shared Memory (OpenMP), Thread (Pthreads), Data Parallel (SPMD), Ibrido (OpenMP+MPI).

**Sincronizzazione**: barriere (tutti aspettano prima di procedere), semafori/lock (accesso esclusivo a sezioni critiche), operazioni atomiche.

---

## Capitolo 5 – Modelli: Esempi Pratici

Esempi concreti di parallelizzazione.

**Elaborazione di array** – caso "imbarazzantemente parallelo": il calcolo di ogni elemento è indipendente dagli altri, quindi non serve comunicazione tra i task. Ideale per la parallelizzazione.

**Paradigma Master-Slave**: il processo Master distribuisce porzioni di lavoro ai Worker, raccoglie i risultati. Adatto quando il lavoro è divisibile in blocchi.

**Pool di task (Task Pool)**: i Worker richiedono lavoro dinamicamente al Master. Bilancia meglio il carico quando i task hanno tempi di esecuzione variabili (bilanciamento dinamico del carico).

**Calcolo di π (PI-GRECO)** con metodo Monte Carlo: si generano punti casuali in un quadrato e si conta quanti cadono in un cerchio inscritto. π ≈ 4 × (punti nel cerchio / punti totali). Ottimo esempio di parallelismo imbarazzante.

**Automi Cellulari (CA)**: sistemi discreti (es. Game of Life) dove lo stato di ogni cella dipende dai vicini. La parallelizzazione richiede lo scambio di *celle fantasma/halo* ai bordi delle partizioni (comunicazione ai confini).

**Equazione del calore**: esempio di problema con dipendenze tra celle adiacenti. La soluzione parallela richiede comunicazione ai confini e può sovrapporre comunicazione e calcolo.

---

## Capitoli 6, 7, 8 – LABORATORIO: OpenMP (parti 1, 2, 3)

OpenMP è l'API standard per la programmazione parallela su sistemi a **memoria condivisa** (multi-core). Usa direttive del preprocessore (`#pragma omp ...`) inserite nel codice C/C++/Fortran.

**Modello Fork/Join**: un thread master crea un team di thread all'inizio di una regione parallela (`#pragma omp parallel`) e li ricongiunge al termine.

**Variabili shared e private**: di default, le variabili sono condivise tra i thread. La clausola `private(x)` crea una copia locale per ogni thread.

**Work-sharing – `#pragma omp for`**: distribuisce le iterazioni di un ciclo tra i thread.

**Scheduling delle iterazioni:**
- *Static*: le iterazioni sono assegnate ai thread in blocchi prefissati prima dell'esecuzione.
- *Dynamic*: le iterazioni vengono assegnate man mano che i thread si liberano. Utile quando i tempi variano.
- *Guided/Runtime*: varianti intermedie.

**Sezioni critiche e Atomic:**
- `#pragma omp critical`: un solo thread alla volta esegue il blocco (costoso, da usare con parsimonia).
- `#pragma omp atomic`: protezione leggera per un singolo aggiornamento di memoria.

**Clausola `reduction`**: OpenMP gestisce automaticamente la somma/prodotto di variabili parziali sui thread, combinando i risultati alla fine. Evita la necessità di sezioni critiche manuali.

**False Sharing in OpenMP**: quando si usano array condivisi per accumulare somme parziali, elementi adiacenti cadono sulla stessa linea di cache. Soluzione: usare *variabili scalari locali* a ogni thread e combinarle solo alla fine.

**Parallelismo funzionale**: `#pragma omp sections` permette di eseguire blocchi di codice diversi su thread diversi (es. alpha e beta in parallelo).

**Costrutto `task`** (da OpenMP 3.0): unità di lavoro indipendenti assegnate dinamicamente ai thread. Migliora la gestione del parallelismo ricorsivo (es. Fibonacci) rispetto a `sections`.

---

## Capitolo 9 – Progettazione di Programmi Paralleli

Come si progetta un algoritmo parallelo da zero.

**Decomposizione dei dati**: si dividono i dati e si assegnano porzioni a processori diversi. Ogni processore lavora sulla propria parte.

**Decomposizione dei task**: si dividono le operazioni indipendenti tra i processori.

**Dipendenze dei dati**: un ciclo non può essere parallelizzato se ogni iterazione dipende dal risultato della precedente (es. Fibonacci). Le dipendenze *loop-independent* permettono invece la parallelizzazione.

**Grafo dei task**: rappresenta le dipendenze tra task. Il *percorso critico* determina il tempo minimo parallelo e i *limiti di performance*.

**Granularità**: rapporto calcolo/comunicazione. Grana grossa → poca comunicazione, più efficiente. Grana fine → molta comunicazione, meno efficiente.

**Metodi di decomposizione:**
- *Ricorsiva*: si divide il problema a metà ricorsivamente (es. QuickSort).
- *Esplorativa*: si esplorano spazi di stato (es. puzzle 15-pezzi).
- *Ibrida*: combinazione di più tipi.

**Mappatura dei task sui processori:**
- *Statica*: assegnazione fissa prima dell'esecuzione. Distribuzioni a blocchi, cicliche, o casuali a blocchi.
- *Dinamica*: i task vengono assegnati durante l'esecuzione in base alla disponibilità dei processori (Dynamic Load Balancing). Utile quando i task hanno costi variabili.

---

## Capitoli 10, 11, 12, 13 – LABORATORIO: MPI (parti 1, 2, esercitazione, 3)

MPI (Message Passing Interface) è lo standard de-facto per la programmazione parallela su sistemi a **memoria distribuita** (cluster). Si basa sul paradigma SPMD.

**Concetti base MPI:**
- Ogni processo ha un *rank* (identificatore numerico 0..n-1).
- Il comunicatore `MPI_COMM_WORLD` include tutti i processi.
- Le 6 funzioni fondamentali: `MPI_Init`, `MPI_Finalize`, `MPI_Comm_size`, `MPI_Comm_rank`, `MPI_Send`, `MPI_Recv`.

**Comunicazione punto a punto:**
- `MPI_Send(buf, count, type, dest, tag, comm)`: invia dati al processo `dest`.
- `MPI_Recv(buf, count, type, source, tag, comm, status)`: riceve dati dal processo `source`.
- I messaggi sono identificati da mittente, destinatario, tag e comunicatore. Il tipo dei dati deve corrispondere.
- Wildcards: `MPI_ANY_SOURCE` e `MPI_ANY_TAG` per ricevere da qualsiasi mittente/tag.

**Comunicazione bloccante vs. non bloccante:**
- *Bloccante*: la funzione ritorna solo quando la comunicazione è completata. Può causare *deadlock* se due processi si aspettano a vicenda.
- *Non bloccante*: `MPI_Isend`/`MPI_Irecv` ritornano immediatamente; il completamento si verifica con `MPI_Wait`/`MPI_Test`. Permette di *sovrapporre comunicazione e calcolo*.

**Modalità di comunicazione:** Standard (MPI_Send), Sincrono (MPI_Ssend), Bufferizzato (MPI_Bsend), Ready (MPI_Rsend). Ognuna ha diversi trade-off tra latenza, larghezza di banda e rischio di deadlock.

**Comunicazioni collettive** (tutti i processi devono chiamarle):
- `MPI_Barrier`: sincronizzazione a barriera.
- `MPI_Bcast`: uno invia, tutti ricevono.
- `MPI_Scatter`: uno distribuisce porzioni di un array a tutti.
- `MPI_Gather`: tutti inviano porzioni, uno le raccoglie.
- `MPI_Allgather`: come Gather, ma il risultato va a tutti.
- `MPI_Reduce` / `MPI_Allreduce`: operazione globale (somma, max, ecc.) su dati distribuiti.

**Deadlock**: si verifica se due processi si aspettano a vicenda in modo ciclico. Si previene usando comunicazioni non bloccanti o cambiando l'ordine delle operazioni.

---

## Capitolo 14 – Performance (parte 1)

**Fonti di overhead parallelo**: comunicazione, sincronizzazione, idle time (processori inattivi), contesa delle risorse.

**Speedup (S)**: rapporto tra tempo sequenziale e tempo parallelo con p processori. S = ts / tp. Lo speedup *superlineare* (S > p) è possibile ma raro (effetti di cache).

**Efficienza (E)**: E = S / p. Indica quanto bene si usa ogni processore. E = 1 è ottimale, E < 1 indica overhead.

**Costo di un sistema parallelo**: C = p × tp. Ottimale se C = ts (costo uguale all'algoritmo sequenziale).

**Effetto della granularità**: con granularità troppo fine, l'overhead di comunicazione supera il guadagno. Trovare il bilanciamento giusto è fondamentale.

---

## Capitoli 15, 16 – LABORATORIO: MPI (parti 4 e 5)

**Comunicazioni non bloccanti** (approfondimento): `MPI_Isend`/`MPI_Irecv` permettono al programma di continuare mentre la comunicazione è in corso. Si usano `MPI_Wait`/`MPI_Test` per sincronizzare. Varianti: `MPI_Waitall`, `MPI_Waitany`, `MPI_Waitsome`.

**Persistent Communication**: quando si ripete la stessa comunicazione (es. scambio di bordi in automi cellulari), si può creare una *richiesta persistente* (`MPI_Send_init`) per ridurre l'overhead.

**Comunicatori e gruppi**: un comunicatore definisce un sottoinsieme di processi che possono comunicare. Si crea con `MPI_Comm_create` o `MPI_Comm_split`. Utile per operazioni su sottoinsiemi di processi (es. righe/colonne di una matrice).

**Topologie virtuali**: MPI permette di assegnare ai processi strutture logiche come griglie cartesiane (`MPI_Cart_create`) o grafi. Non corrispondono necessariamente alla topologia fisica, ma MPI cerca di ottimizzare la mappatura. Utile per automi cellulari e problemi a griglia. `MPI_Cart_shift` trova i "vicini" in una topologia cartesiana.

---

## Capitolo 17 – Reti di Calcolatori

**Reti di interconnessione**: trasportano dati tra processori e memoria. Classificate in *statiche* (connessioni fisse, dirette) e *dinamiche* (usano switch, indirette).

**Metriche di valutazione delle reti**: diametro (distanza massima tra due nodi), connettività (archi da rimuovere per disconnettere), larghezza di banda di bisezione, costo.

**Reti dinamiche:**
- *Bus*: semplice, economico, ma il bus condiviso è un bottleneck. Max qualche decina di nodi.
- *Crossbar*: connette p ingressi a p uscite in modo non bloccante. Prestazioni eccellenti ma costo O(p²).
- *Reti multistadio* (es. rete Omega): compromesso tra bus e crossbar. Costo O(p log p) ma può avere blocchi.

**Reti statiche:**
- *Completamente interconnesse*: ogni nodo connesso a tutti. Ottimo ma costo O(p²).
- *Stella*: ogni nodo connesso a un centro. Bottleneck sul nodo centrale.
- *Mesh e tori*: array n-dimensionali. L'ipercubo è un caso speciale (d = log p).
- *Ipercubo*: due nodi sono vicini se differiscono di un solo bit. Distanza massima = log p. Ottimo per ordinamento bitonico.
- *Albero (fat-tree)*: adatto per comunicazioni molti-a-uno, ma i collegamenti alti sono più congestionati.

**Costo di comunicazione** (modello semplificato):
t_comm = ts + tw × m
dove ts è il tempo di avvio e tw × m è il tempo proporzionale alla dimensione del messaggio. Meglio aggregare messaggi grandi anziché tanti piccoli.

**Tecniche di routing**: store-and-forward (lento), packet routing (Internet), cut-through (più veloce, divide in flits). Per gli ipercubi si usa il routing E-cube per evitare deadlock.

**Mappatura di topologie**: tecniche per mappare algoritmi progettati per una topologia (es. mesh) su un'altra (es. ipercubo), minimizzando congestione e dilatazione. Si usa il codice di Gray per mappare array lineari su ipercubi.

---

## Capitoli 18 e 19 – Sorting Parallelo

**Obiettivo**: ordinare n numeri distribuiti tra p processori. Il limite inferiore sequenziale è O(n log n); con p processori si punta a O(n/p log n) (sorting locale) + overhead di comunicazione.

**Operazione base – Compare-and-Swap**: due processori si scambiano i dati e mantengono uno il minimo e l'altro il massimo. Con blocchi di dati diventa *Compare-and-Split*.

**Sorting Networks (reti di comparatori)**: reti hardware/logiche con comparatori. La "profondità" determina il tempo parallelo.

**Bitonic Sort** – algoritmo principale:
- Una *sequenza bitonica* prima cresce e poi decresce (o viceversa).
- L'algoritmo trasforma ricorsivamente la sequenza: si dividono a metà, si confrontano elementi a distanza n/2, ottenendo due sottosequenze bitoniche entrambe più piccole/grandi dell'altra.
- Complessità: O(log² n) passi.
- Ideale per **ipercubi**: ogni compare-and-swap avviene tra nodi che differiscono di un bit, mappando perfettamente sulla topologia ipercubo.
- Su **mesh**: mappatura leggermente meno efficiente, si usa la mappatura "mescolata riga-maggiore".

**Strategia generale di ordinamento parallelo**:
1. Fase 1 (local sort): ogni processore ordina il proprio blocco locale con quicksort.
2. Fase 2 (merging): si applica il Bitonic Sort generale per ottenere il vettore globalmente ordinato.

**Bubble Sort e varianti**: il Bubble Sort è O(n²) sequenziale. La versione parallela usa la *trasposizione pari-dispari* (Odd-Even Transposition): i processori con rank pari fanno compare-and-swap con il vicino a destra, poi quelli con rank dispari fanno lo stesso, alternando per n passi.

---

## Capitolo 20 – LABORATORIO: MPI (parte 6) – Tipi di Dati Derivati

Quando si comunicano strutture dati non omogenee o non contigue in memoria, è inefficiente copiarle manualmente. MPI offre **tipi di dati derivati** per descrivere layout di memoria complessi.

**Principali costruttori:**
- `MPI_Type_contiguous`: n copie contigue di un tipo base.
- `MPI_Type_vector`: n blocchi separati da un gap fisso (es. colonne di una matrice C in row-major).
- `MPI_Type_indexed`: blocchi di dimensione e offset arbitrari.
- `MPI_Type_struct`: composizione di tipi diversi (come una struct C).

Prima di usarli bisogna *committare* il tipo con `MPI_Type_commit`; al termine si libera con `MPI_Type_free`.

**Pack/Unpack** (`MPI_Pack`/`MPI_Unpack`): alternativa manuale per impacchettare dati non contigui in un buffer di byte prima di inviarli.

---

## Capitolo 21 – Performance (parte 2)

Analisi approfondita della scalabilità.

**Legge di Amdahl (ripresa)**: se f è la frazione seriale del codice, lo speedup massimo è 1/f, indipendentemente dal numero di processori. Con f = 5%, lo speedup massimo è 20×.

**Speedup di calcolo**: distingue tra overhead che rimane fisso e overhead che cresce con p. Lo speedup reale è quasi sempre inferiore a quello teorico per via dell'overhead.

**Scalabilità forte (Strong Scaling)**: la dimensione del problema è fissa, si aumentano i processori → si vuole ridurre il tempo. Limitata dalla legge di Amdahl.

**Scalabilità debole (Weak Scaling)**: la dimensione del problema cresce proporzionalmente al numero di processori → il tempo dovrebbe restare costante. Più facile da ottenere.

**Isoefficienza**: funzione che indica di quanto deve crescere il problema al crescere dei processori per mantenere l'efficienza costante. Un sistema è *scalabile* se questa funzione cresce in modo polinomiale. Se cresce esponenzialmente, il sistema non è scalabile.

Formalmente: W(p) = K × T_overhead(W, p), dove W è la dimensione del problema e K è una costante. Si cerca la funzione W(p) minima.

L'isoefficienza misura la scalabilità in modo più preciso rispetto alla sola legge di Amdahl, perché considera sia la crescita del problema sia la crescita dell'overhead al variare di p.
