Sulla base delle tracce d'esame e dei materiali didattici, ecco i pattern comuni e gli argomenti ricorrenti suddivisi per le due prove.

### 1. Prova Preliminare (Pretest)

Questa prova consiste in domande a risposta multipla su teoria e piccoli frammenti di codice, con una durata di circa 45 minuti.

- **Reti di Interconnessione:**
    - **Ipercubo:** Calcolo del percorso di routing tra due nodi (distanza di Hamming), identificazione dei nodi vicini e calcolo del tempo medio di comunicazione ($T_w$).
    - **Reti Omega:** Identificazione di situazioni di **congestione o blocco** tra i vari stadi della rete.
- **Analisi delle Performance:**
    - **Speedup e Legge di Amdahl:** Calcolo dello speedup massimo data una frazione seriale del codice.
    - **Isoefficienza:** Determinazione della relazione tra dimensione del problema ($n$) e numero di processori ($p$) per mantenere l'efficienza costante.
    - **Overhead parallelo ($T_o$):** Calcolo dell'overhead in base a latenza e ampiezza di banda.
- **Algoritmi di Sorting:**
    - **Bitonic Sort:** Complessità asintotica dell'algoritmo parallelo e tempi delle operazioni di **compare-exchange** e **compare-split**.
- **Analisi di Codice (Snippet):**
    - **POSIX Threads:** Previsione dell'output di programmi con thread concorrenti, identificazione di **race condition** o **deadlock** nell'uso dei mutex.
    - **MPI:** Analisi di comunicazioni point-to-point per rilevare potenziali deadlock e conteggio dei **Type Vector** necessari per scambi di dati complessi (es. celle specifiche di una matrice).
    - **False Sharing:** Riconoscimento di problemi di performance legati alla coerenza della cache.

### 2. Prova Scritta (Esercizi di Programmazione)

La prova prevede solitamente due esercizi (uno MPI e uno POSIX) di durata variabile tra 1,5 e 2,5 ore.

#### Pattern POSIX Threads

- **Sincronizzazione Avanzata:**
    - **Barriere personalizzate:** Implementazione di una barriera (reutilizzabile o con timeout) utilizzando esclusivamente **Mutex e Variabili di Condizione**.
    - **Esecuzione Asincrona:** Conversione di funzioni sincrone in asincrone con gestione dell'attesa (wait) e dei timeout.
- **Modelli di Decomposizione:**
    - **Pool of Tasks / Chunking:** Suddivisione di un array in "chunk" assegnati dinamicamente ai thread disponibili per bilanciare il carico.
- **Algoritmi Paralleli:** Implementazione di versioni parallele di algoritmi classici, come il **MergeSort**.

#### Pattern MPI

- **Automi Cellulari e Griglie:**
    - **Scambio dei Bordi (Ghost Cells):** Utilizzo di `MPI_Type_vector` per scambiare righe e colonne tra processi vicini in una sottomatrice (fondamentale per Game of Life o simili).
- **Operazioni su Matrici:**
    - **Moltiplicazione a Blocchi:** Implementazione del prodotto tra matrici distribuite tra $nproc^2$ processi.
- **Algoritmi Collettivi Personalizzati:**
    - **Albero Binario Inverso:** Calcolo del massimo (o somma) tra elementi distribuiti simulando un'operazione di riduzione tramite comunicazione point-to-point.
    - **Bitonic Sort:** Implementazione delle fasi di ordinamento bitonico locale e merge tra processi.
- **Datatype Derivati:** Definizione di tipi complessi per inviare porzioni specifiche di matrici (es. tutto tranne la diagonale o matrici a scacchiera) in un'unica operazione.