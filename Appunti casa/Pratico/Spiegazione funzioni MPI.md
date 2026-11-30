Le funzioni con ❌ non sono utilizzabili al esame 
# ==Signature  iniziali==
### `MPI_Init (&argc, &argv)`

- **A cosa serve:** Inizializza l'ambiente di esecuzione MPI. Deve essere la prima routine MPI chiamata in qualsiasi programma e può essere invocata **una sola volta**.
- **Tipi di variabili:**
    - `int *argc`: Puntatore al numero di argomenti passati da riga di comando.
    - `char ***argv`: Puntatore al vettore degli argomenti (array di stringhe).
- **Esempio:**
    ```
    MPI_Init(&argc, &argv);
    ```
### `MPI_Comm_size (comm, &size)`

- **A cosa serve:** Determina il numero totale di processi associati a un determinato comunicatore.
- **Tipi di variabili:**
    - `MPI_Comm comm`: Il comunicatore da interrogare (es. `MPI_COMM_WORLD`).
    - `int *size`: Puntatore a un intero dove la funzione memorizzerà il numero totale di processi (output).
- **Esempio:**
    ```
    int nproc;
    MPI_Comm_size(MPI_COMM_WORLD, &nproc);
    ```

### `MPI_Comm_rank (comm, &rank)`

- **A cosa serve:** Determina l'identificativo unico (**rank**) del processo chiamante all'interno del comunicatore specificato. I rank sono consecutivi e partono da 0.
- **Tipi di variabili:**
    - `MPI_Comm comm`: Il comunicatore di riferimento.
    - `int *rank`: Puntatore a un intero dove verrà memorizzato il rank del processo corrente (output).
- **Esempio:**
    ```
    int myid;
    MPI_Comm_rank(MPI_COMM_WORLD, &myid);
    ```

### `MPI_Finalize ()`

- **A cosa serve:** Termina l'ambiente di esecuzione MPI e libera le strutture dati interne. Nessun'altra chiamata MPI è consentita dopo questa funzione.
- **Tipi di variabili:** Nessuna variabile richiesta in C.
- **Esempio:**
    ```c
    MPI_Finalize();
    ```

# ==Signature Invia/Ricevi== 
## Bloccante
### `int MPI_Send( ... )`

```c
int MPI_Send( void *buf, int count, MPI_Datatype datatype, int dest, int tag, MPI_Comm comm )
```
- **A cosa serve:** Esegue un'operazione di **invio bloccante** di un messaggio. La funzione non ritorna finché il buffer di invio non può essere riutilizzato dal programma.
- **Tipi di variabili:**
    - `void *buf`: Indirizzo di memoria dove iniziano i dati da inviare.
    - `int count`: Quante istanze del datatype stai inviando. Numero di elementi da inviare (non il numero di byte). 
    - `MPI_Datatype datatype`: Tipo di dato degli elementi (es. `MPI_INT`, `MPI_DOUBLE`).
    - `int dest`: Rank del processo destinatario.
    - `int tag`: Numero intero che identifica univocamente il tipo di messaggio.
    - `MPI_Comm comm`: Comunicatore attraverso cui inviare il messaggio.
- **Esempio:**
    ```c
    double a;
    MPI_Send(a, 100, MPI_DOUBLE, 1, 17, MPI_COMM_WORLD);
    ```
### `int MPI_Recv( ... )`

```c
int MPI_Recv( void *buf, int count, MPI_Datatype datatype, int source, int tag, MPI_Comm comm, MPI_Status *status )
```
- **A cosa serve:** Esegue una **ricezione bloccante** di un messaggio. Blocca il processo chiamante finché un messaggio corrispondente non arriva nel buffer.
- **Tipi di variabili:**
    - `void *buf`: Buffer dove memorizzare i dati ricevuti.
    - `int count`: Numero massimo di elementi che il buffer può ospitare.
    - `MPI_Datatype datatype`: Tipo di dato atteso.
    - `int source`: Rank del mittente o la wildcard `MPI_ANY_SOURCE`.
    - `int tag`: Tag del messaggio o la wildcard `MPI_ANY_TAG`.
    - `MPI_Comm comm`: Comunicatore di riferimento.
    - `MPI_Status *status`: Puntatore a una struttura `MPI_Status` che conterrà informazioni sul messaggio ricevuto (es. mittente reale, tag effettivo).
- **Esempio:**
    ```
    MPI_Status status;
    double b;
    MPI_Recv(b, 100, MPI_DOUBLE, 0, 17, MPI_COMM_WORLD, &status);
    ```
### `MPI_Get_count( ... )`

```c
MPI_Get_count(MPI_Status *status, MPI_Datatype datatype, int *count )
```
- **A cosa serve:** Estrae dalla struttura di stato (`status`) il numero effettivo di elementi di un certo tipo ricevuti in un messaggio.
- **Tipi di variabili:**
    - `MPI_Status *status`: Puntatore alla struttura di stato restituita da una `MPI_Recv`.
    - `MPI_Datatype datatype`: Tipo di dato degli elementi ricevuti.
    - `int *count`: Puntatore a un intero dove verrà memorizzato il numero di elementi ricevuti (output).
- **Esempio:**
    ```
    int count_received;
    MPI_Get_count(&status, MPI_INT, &count_received);
    ```

## Non bloccante
###  `int MPI_Isend( ... )`

```c
int MPI_Isend( void *buf, int count, MPI_Datatype datatype, int dest, int tag, MPI_Comm comm, MPI_Request *request )
```
- **A cosa serve:** Inizia un **invio non bloccante**. La funzione ritorna immediatamente, permettendo al processo di proseguire con altri calcoli mentre il sistema gestisce la comunicazione.
- **Tipi di variabili:** Simili a `MPI_Send`, con l'aggiunta di:
    - `MPI_Request *request`: Puntatore a un handle (richiesta) che identifica l'operazione avviata. Sarà usato successivamente per verificarne il completamento.
- **Esempio:**
    ```
    MPI_Request req;
    MPI_Isend(&x, 1, MPI_INT, 1, 0, MPI_COMM_WORLD, &req);
    ```

### `int MPI_Irecv( ... )`  ❌

```c
int MPI_Irecv(void *buf, int count, MPI_Datatype dtype, int source, int tag, MPI_Comm comm, MPI_Request *request)
```

- **A cosa serve / quando si usa:** Inizia un'operazione di **ricezione non bloccante**. Si usa per "prenotare" un buffer dove dovrà essere depositato un messaggio in arrivo, permettendo al processo di continuare l'esecuzione (es. fare calcoli o avviare altre comunicazioni) <span style="color:rgb(255, 255, 0)">senza fermarsi in attesa del messaggio</span>. È lo strumento principale per la **sovrapposizione di calcolo e comunicazione**. Il completamento dell'operazione deve essere verificato successivamente tramite `MPI_Wait` o `MPI_Test`.
- **Tipi di variabili:**
    - `void *buf`: Buffer dove verranno memorizzati i dati ricevuti.
    - `int count`: Numero massimo di elementi del tipo `dtype` che il buffer può ospitare.
    - `MPI_Datatype dtype`: Tipo di dato degli elementi attesi.
    - `int source`: Rank del mittente o la wildcard `MPI_ANY_SOURCE`.
    - `int tag`: Identificativo del messaggio o la wildcard `MPI_ANY_TAG`.
    - `MPI_Comm comm`: Comunicatore di riferimento.
    - `MPI_Request *request`: Puntatore a un handle (richiesta) che identifica l'operazione avviata e che verrà usato per monitorarne il completamento (output).
- **Piccolo esempio:**
```c
    MPI_Request request;
    MPI_Status status;
    double buffer;
    // Avvia la ricezione e prosegue immediatamente
    MPI_Irecv(buffer, 100, MPI_DOUBLE, 0, 17, MPI_COMM_WORLD, &request);
    
    // ... Esegue calcoli indipendenti dai dati in arrivo ...
    
    // Si blocca solo ora finché i dati non sono effettivamente arrivati
    MPI_Wait(&request, &status);
```

### `int MPI_Wait (MPI_Request *request, MPI_Status *status)`
- **A cosa serve:** Blocca l'esecuzione del processo finché l'operazione non bloccante associata alla richiesta (`request`) non è completata.
- **Tipi di variabili:**
    - `MPI_Request *request`: Puntatore all'handle restituito da una funzione non bloccante (es. `MPI_Isend`, `MPI_Irecv`).
    - `MPI_Status *status`: Puntatore alla struttura di stato (per le ricezioni contiene info sul messaggio, per gli invii codici di errore).
- **Esempio:**
    ```
    MPI_Wait(&req, &status);
    ```

### `int MPI_Test (MPI_Request *request, int *flag, MPI_Status *status)` ❌

- **A cosa serve:** Verifica se l'operazione associata a `request` è terminata, **senza bloccare** l'esecuzione.
- **Tipi di variabili:**
    - `MPI_Request *request`: Handle dell'operazione da testare.
    - `int *flag`: Puntatore a un intero che riceverà `TRUE` se l'operazione è completa, `FALSE` altrimenti.
    - `MPI_Status *status`: Informazioni sullo stato (valido solo se `flag` è `TRUE`).
- **Esempio:**
    
    ```
    int completed;
    MPI_Test(&req, &completed, &status);
    if (completed) { /* usa i dati */ }
    ```
    
## Passaggio di strutture dati (Datatype)
### `int MPI_Type_vector(int block_count, int block_length, int stride, MPI_Datatype old_datatype, MPI_Datatype* new_datatype)`

- **A cosa serve:** Crea un **tipo di dato derivato** che rappresenta blocchi di elementi equidistanti in memoria. È fondamentale per inviare dati non contigui, come le **colonne di una matrice**.
- Ovvero: descriviamo la struttura del dato che vogliamo inviare
- **Tipi di variabili:**
    - `int block_count`: Numero di blocchi nel vettore.
    - `int block_length`: Numero di elementi in ogni blocco.
    - `int stride`: Numero di elementi tra l'inizio di un blocco e l'inizio del successivo.
    - `MPI_Datatype old_datatype`: Il tipo di dato base esistente.
    - `MPI_Datatype* new_datatype`: Puntatore all'handle del nuovo tipo creato.
- **Esempio:** Creazione di un tipo per una colonna di una matrice `NxN`:
  ```c
  MPI_Datatype coltype;
  MPI_Type_vector(N, 1, N, MPI_INT, &coltype);
  ```

### `int MPI_Type_commit(MPI_Datatype* datatype)`

- **A cosa serve:** "Impegna" o conferma il tipo di dato derivato per l'utilizzo nelle comunicazioni. Deve essere chiamato una sola volta prima dell'uso del tipo.
- **Tipi di variabili:**
    - `MPI_Datatype* datatype`: Puntatore al tipo derivato da confermare.
- **Esempio:**
    ```c
    MPI_Datatype coltype;
    MPI_Type_vector(N, 1, N, MPI_INT, &coltype);
    MPI_Type_commit(&coltype);
    ```

### `int MPI_Type_free(MPI_Datatype* datatype)`

- **A cosa serve:** Dealloca e libera le risorse associate a un tipo di dato derivato quando non è più necessario.
- **Tipi di variabili:**
    - `MPI_Datatype* datatype`: Puntatore al tipo da liberare.
- **Esempio:**
    ```
    MPI_Type_free(&coltype);
    ```

### `int MPI_Barrier(MPI_Comm comm)` ❌

- **A cosa serve:** Sincronizza tutti i processi appartenenti al comunicatore specificato. Ogni processo si ferma alla barriera finché tutti i membri del gruppo non l'hanno raggiunta.
- **Tipi di variabili:**
    - `MPI_Comm comm`: Il comunicatore di riferimento per la sincronizzazione.
- **Esempio:**
    ```
    MPI_Barrier(MPI_COMM_WORLD);
    ```

### `int MPI_Bcast( ... )` ❌

```c
int MPI_Bcast(void *buffer, int count, MPI_Datatype datatype, int root, MPI_Comm comm)
```
1. **A cosa serve / quando si usa:** È una routine di comunicazione collettiva "uno-a-molti". Si utilizza quando un singolo processo (chiamato `root`) deve inviare gli **stessi dati a tutti gli altri processi** appartenenti allo stesso comunicatore.
2. **Tipi di variabili:**
    - `void *buffer` (input/output): Indirizzo iniziale del buffer. Per il `root` contiene i dati da inviare, per gli altri è dove verranno ricevuti.
    - `int count` (input): Numero di elementi nel buffer.
    - `MPI_Datatype datatype` (input): Tipo di dato degli elementi (es. `MPI_INT`, `MPI_FLOAT`).
    - `int root` (input): Rango del processo sorgente.
    - `MPI_Comm comm` (input): Comunicatore di riferimento.
3. **Esempio con codice:**
    
    ```
    int data;
    if (rank == 0) data = 100; // Solo il root inizializza il dato
    // Tutti i processi chiamano la Bcast, il dato passa da 0 a tutti
    MPI_Bcast(&data, 1, MPI_INT, 0, MPI_COMM_WORLD);
    ```
### `int MPI_Reduce( ... )`❌

```c
int MPI_Reduce(void *sendbuf, void *recvbuf, int count, MPI_Datatype datatype, MPI_Op op, int root, MPI_Comm comm)
```
1. **A cosa serve / quando si usa:** È una comunicazione collettiva "molti-a-uno". Si usa per raccogliere dati da tutti i processi, applicare su di essi un'**operazione matematica o logica** (come somma, massimo o minimo) e restituire il risultato finale solo al processo `root`.
2. **Tipi di variabili:**
    - `void *sendbuf` (input): Indirizzo dei dati locali da inviare.
    - `void *recvbuf` (output): Indirizzo dove il `root` memorizzerà il risultato finale.
    - `int count`: Numero di elementi nel buffer di invio.
    - `MPI_Datatype datatype`: Tipo di dato.
    - `MPI_Op op` (input): L'operazione da eseguire (es. `MPI_SUM`, `MPI_MAX`, `MPI_MIN`).
    - `int root`: Rango del processo che riceve il risultato.
    - `MPI_Comm comm`: Comunicatore.
3. **Esempio con codice:**
    ```c
    int local_val = rank; // Ogni processo ha il suo rank
    int global_sum;
    // Somma i rank di tutti e mette il totale in global_sum nel processo 0
    MPI_Reduce(&local_val, &global_sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);
    ```
### `int MPI_Cart_shift( ... )` ❌

```c
int MPI_Cart_shift(MPI_Comm comm, int dir, int disp, int *rank_source, int *rank_dest)
```

1. **A cosa serve / quando si usa:** Si usa esclusivamente con le **topologie cartesiane** (spesso negli automi cellulari). Serve a determinare i ranghi dei "vicini" lungo una specifica dimensione per effettuare uno spostamento (shift) di dati. **Nota:** non sposta i dati, trova solo a chi inviare e da chi ricevere.
2. **Tipi di variabili:**
    - `MPI_Comm comm`: Comunicatore con topologia cartesiana.
    - `int dir` (input): Dimensione lungo cui muoversi (es. 0 per righe, 1 per colonne).
    - `int disp` (input): Entità dello spostamento (+1 per destra/basso, -1 per sinistra/alto).
    - `int *rank_source` (output): Rango del processo da cui si riceveranno i dati.
    - `int *rank_dest` (output): Rango del processo a cui si invieranno i dati.
3. **Esempio con codice:**
    ```
    int left, right;
    // Trova i vicini sulla dimensione 0 (es. orizzontale) spostandosi di 1
    MPI_Cart_shift(cart_comm, 0, 1, &left, &right);
    // Ora 'left' e 'right' possono essere usati in MPI_Sendrecv
    ```

### `int MPI_Comm_split( ... )` ❌

```c
int MPI_Comm_split(MPI_Comm comm, int color, int key, MPI_Comm *newcomm)
```
1. **A cosa serve / quando si usa:** Serve a partizionare un comunicatore esistente in più **sottogruppi separati**. È utile quando si vuole che certi calcoli o comunicazioni collettive avvengano solo tra alcuni processi (es. solo tra i processi di una certa riga o colonna di una matrice).
2. **Tipi di variabili:**
    - `MPI_Comm comm`: Comunicatore originale.
    - `int color` (input): I processi con lo stesso valore di `color` finiranno nello stesso nuovo comunicatore. Se si passa `MPI_UNDEFINED`, il processo non farà parte di alcun nuovo gruppo.
    - `int key` (input): Controlla l'assegnazione dei nuovi ranghi all'interno del sottogruppo (in ordine crescente di `key`).
    - `MPI_Comm *newcomm` (output): Handle del nuovo comunicatore creato.
3. **Esempio con codice:**
    ```c
    MPI_Comm row_comm;
    int my_row = rank / 4; // Esempio: divide 16 processi in 4 righe
    // Crea 4 comunicatori diversi, uno per ogni riga
    MPI_Comm_split(MPI_COMM_WORLD, my_row, rank, &row_comm);
    ```