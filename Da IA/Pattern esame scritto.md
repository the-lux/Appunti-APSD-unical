#notebooklm
Dall'analisi approfondita di tutti i file d'esame presenti nelle tracce (`Traccia_...`), sono stati individuati i **pattern di esercizi più ricorrenti**, ordinati dal più frequente al meno frequente:

---

### 1. Automi Cellulari in MPI (Scambio di Bordi / Halo Exchange)

È in assoluto il **pattern più frequente e caratteristico** degli esami scritti.

- **Struttura tipica**: Viene fornito lo scheletro di un programma MPI per un automa cellulare 2D o 3D (o sistemi di celle con entità mobile come formiche), partizionato lungo una dimensione (es. colonne/X) o due dimensioni (X e Y).
- **Cosa viene chiesto di implementare**: Le funzioni `exchBord()`, `swap()` e `init()`, gestendo lo scambio dei bordi (celle fantasma / halo) con i vicini di destra/sinistra (o vicinato di Moore/Von Neumann) mediante l'uso di `MPI_Type_vector` con 1 sola operazione di send e recv per bordo.

---

### 2. Scambio Dati e Manipolazione di Matrici in MPI con `MPI_Type_vector`

Un altro **pilastro immancabile**, presente sia come esercizio di codice da scrivere che come quesito teorico.

- **Struttura tipica**: Due nodi MPI (spesso rank 0 e rank 1) ospitano matrici quadrate o rettangolari.
- **Cosa viene chiesto**:
    - Trasferire la **diagonale principale** (o la "diagonalona") del nodo 0 nella **diagonale secondaria** o nelle colonne del nodo 1.
    - Trasferire **celle selezionate a scacchiera** o porzioni sparse tra nodi.
    - Inviare una matrice e riceverla in forma **trasposta**.
    - Trasferire una sottomatrice **posta al centro** da una matrice grande ad una matrice più piccola.
    - Il vincolo è quasi sempre realizzare il trasferimento con il **minor numero possibile di Send/Recv** (spesso esattamente 1 send e 1 recv) definendo opportunamente gli argomenti di `MPI_Type_vector` (count, blocklength, stride).

---

### 3. Programmazione Multithread con POSIX Threads (Pthread)

Gli esercizi dedicati a POSIX Threads coprono la gestione della sincronizzazione e la ripartizione del lavoro tra thread.

- **Struttura tipica e varianti**:
    - **Pool di Task / Chunk**: Ripartire una lista di task o un array tra thread usando l'approccio _Task Pool_ o dividendo l'array in _chunk_ contigui assegnati al primo thread libero.
    - **Sincronizzazione e Barriere Custom**: Implementare meccanismi di barriera (`initBarrier()`, `barrier()`, `destroyBarrier()`) o gestione di timeout/watchdog mediante mutex e condition variables (`pthread_cond_wait`, `pthread_cond_signal`).
    - **Esecuzione con Vincoli e Priorità/Dipendenze**: Gestire job con vincoli di esecuzione in cui un task deve attendere il completamento di altri task di un determinato tipo o livello.
    - **Librerie e Astrazioni personalizzate**: Implementare primitives simulate (es. una libreria "Small MPI" con `MPI_ISend` e `MPI_Wait` non bloccanti basate su thread POSIX).

---

### 4. Calcolo Parallelo/Distribuito su Vettore e Riduzioni in MPI

È la tipologia citata come esempio nel tuo quesito, molto frequente negli appelli scritti.

- **Struttura tipica**: Un vettore di lunghezza \(N\) è partizionato equamente tra `nproc` processi MPI (ogni processo ospita da `rank*N/nproc` a `(rank+1)*N/nproc - 1`).
- **Cosa viene chiesto**:
    - Calcolare una funzione per ogni elemento applicando operazioni modulo o cicliche su elementi distanti (es. \(V(i) = V(i) + V((i + N/2)%N)\) o somme su passi \(k\)) tramite l'implementazione di `createAndInit()` e `compute()`.
    - Calcolare il **massimo o la riduzione** di un insieme di dati distribuiti seguendo uno schema ad **albero binario inverso** tra i processi MPI.

---

### 5. Algoritmi Paralleli Classici (Sorting Parallelo e Prodotto di Matrici a Blocchi)

Presenti prevalentemente nelle prove scritte da 2 ore.

- **Sorting Parallelo**:
    - Implementazione di **MergeSort parallelo** con `pthread` e gestione del limite massimo di thread attivi (`N_THREAD_MAX`).
    - Ordinamento di una sequenza bitonica con **Bitonic Sort** distribuito su ipercubo o griglia di processi MPI.
- **Moltiplicazione di Matrici a Blocchi**:
    - Calcolo del prodotto di matrici \(N \times N\) divise in \(nproc^2\) blocchi gestiti ciascuno da un processo MPI (stile algoritmo di Fox/Cannon), implementando la funzione `computeCij()` e lo scambio delle sottomatrici \(A_{ik}\) e \(B_{kj}\) mancanti.

---

### 6. Domande Teoriche e Quiz Ricorrenti

Nelle sezioni a risposta multipla o nei quesiti da 2-5 punti si ripetono costantemente i seguenti temi:

1. **Efficienza e Scalabilità (\(T_0\) e \(T_s\))**: Calcolare la relazione tra dimensione del problema \(n\) e numero di processori \(p\) affinché l'efficienza \(E\) rimanga costante dati l'overhead \(T_0\) e il tempo seriale \(T_s\).
2. **Problemi di False Sharing**: Analizzare frammenti di codice C/Pthread/OpenMP e determinare se si verificheranno problemi di false sharing in base alla disposizione delle variabili in memoria o alla suddivisione del lavoro.
3. **Deadlock in Pthread e MPI**: Individuare sequenze di `MPI_Send`/`MPI_Recv` o lock su mutex che possono generare situazioni di deadlock.
4. **Routing su Ipercubo e Mesh**: Calcolo di percorsi di messaggi con routing deterministico (E-cube) o stima dei tempi di comunicazione \(T_w\) su topologie a ipercubo o griglie.

---
---
---
In base alla **"Guida ai Pattern MPI e Pthread"**, ecco la classificazione esplicita di ciascun argomento generale, specificando se appartiene a esercizi con **POSIX Threads (Pthread)** o **MPI**:
### 🔹 Esercizi ed Argomenti legati a **MPI** (Message Passing Interface)

1. **Automi Cellulari e Scambio dei Bordi (Halo Exchange / Ghost Cells)** \(\rightarrow\) **MPI**
    - Gestione di griglie 2D/3D partizionate tra processi con scambio di celle fantasma tramite `MPI_Type_vector` e 1 sola coppia send/recv per bordo.
2. **Manipolazione e Trasferimento di Matrici con `MPI_Type_vector`** \(\rightarrow\) **MPI**
    - Trasferimento di diagonali principali/secondarie, sottomatrici centrali, scacchiere o matrici trasposte tra nodi distinti minimizzando le Send/Recv.
3. **Calcolo Parallelo/Distribuito su Vettore e Calcoli Ciclici** \(\rightarrow\) **MPI**
    - Partizionamento di un vettore di lunghezza \(N\) tra `nproc` processi e calcolo di funzioni cicliche/modulo su elementi distanti.
4. **Schema ad Albero Binario Inverso (Inverse Binary Tree)** \(\rightarrow\) **MPI**
    - Riduzioni distribuite per calcolare il massimo o la somma di dati sparsi combinandoli a coppie tra i vari rank dell'applicazione.
5. **Bitonic Sort (Ordinamento Bitonico Distribuito)** \(\rightarrow\) **MPI**
    - Algoritmo di sorting distribuito basato su scambi di sequenze tra processi disposti su topologia a ipercubo o griglia.
6. **Moltiplicazione di Matrici a Blocchi (Algoritmo di Fox/Cannon)** \(\rightarrow\) **MPI**
    - Calcolo del prodotto matriciale \(N \times N\) suddiviso in \(nproc^2\) blocchi gestiti da processi distinti con scambio ciclico delle sottomatrici \(A_{ik}\) e \(B_{kj}\).

---

### 🔸 Esercizi ed Argomenti legati a **POSIX Threads (Pthread)**

1. **Pool di Task (Task Pool) e Divisione in Chunk** \(\rightarrow\) **POSIX Threads (Pthread)**
    - Ripartizione del lavoro in memoria condivisa dividendo vettori/liste in gruppi contigui (_chunk_) presi dinamicamente dai thread.
2. **Sincronizzazione Avanzata e Barriere Custom** \(\rightarrow\) **POSIX Threads (Pthread)**
    - Implementazione manuale di barriere (`initBarrier()`, `barrier()`) o meccanismi temporizzati con timeout e thread **Watchdog** usando mutex e variabili di condizione (`pthread_cond_wait`, `pthread_cond_signal`).
3. **Esecuzione con Vincoli di Dipendenza e Astrazioni Custom** \(\rightarrow\) **POSIX Threads (Pthread)**
    - Coordinamento di thread con precedenze obbligatorie o simulazione di librerie con invii asincroni (es. "Small MPI" implementata sopra Pthread).
4. **MergeSort Parallelo** \(\rightarrow\) **POSIX Threads (Pthread)**
    - Parallelizzazione ricorsiva dell'algoritmo MergeSort coordinando la creazione dei thread entro un limite massimo (`N_THREAD_MAX`).

---

### 🧠 Temi Teorici e Quiz (Distribuiti / Condivisi)

- **False Sharing** \(\rightarrow\) **POSIX Threads / Memoria Condivisa** (problema di contesa sulle linee di cache del processore).
- **Routing E-cube su Ipercubo e Mesh** \(\rightarrow\) **MPI / Rete di Interconnessione** (algoritmi di instradamento per memoria distribuita).
- **Deadlock** \(\rightarrow\) **Sia MPI che POSIX Threads** (stalli causati da Send/Recv sincrone incrociate o da lock errati su mutex).