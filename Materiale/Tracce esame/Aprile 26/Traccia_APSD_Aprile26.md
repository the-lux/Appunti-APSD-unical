# Prova Scritta — Algoritmi Paralleli e Sistemi Distribuiti
**Appello straordinario del 1 Aprile 2026**
Durata: 2,5 ore

---

## Esercizio 1 (2 punti)

Dato un ipercubo di dimensione 4, sia il tempo di comunicazione punto-punto tra due nodi adiacenti uguale a `Tw`. Trascurando i tempi di computazione, il tempo impiegato da un messaggio inviato dal nodo 1 al nodo 11 è uguale in media a:

- [ ] a. `Tw`
- [ ] b. `3 * Tw`
- [ ] c. `Tw * Tw`
- [x] d. `2 * Tw`

---

## Esercizio 2 (4 punti)

Il seguente codice eseguito in un contesto a memoria condivisa:

```c
struct foo {
    int x;
    int y;
};
static struct foo f;

/* Le seguenti funzioni sono create in parallelo */
int threadA(void) {
    int b = 0;
    for (int i = 0; i < 12345; ++i)
        b *= f.x;
    return b;
}

void threadB(void) {
    for (int i = 0; i < 12345; ++i)
        f.y = f.y * 3.14;
}
```

Presenterà problematiche di false sharing:

- [ ] a. Sempre
- [x] b. Mai
- [ ] c. In base allo scheduling dei threads per l'esecuzione
- [ ] d. Solo quando viene schedulato il thread A prima del thread B

---

## Esercizio 3 (3 punti)

Sia `P(p, n)` un problema parallelo di `p` processori e di dimensione `n`, caratterizzato da un overhead `To = p * log p` e tempo seriale `Ts = n`. Affinché l'efficienza venga mantenuta all'80% (0.8) per `P`, quale deve essere la relazione tra `n` e `p`?

- [ ] a. `n = 0.8`
- [x] b. `n = 4 * p * log p`
- [ ] c. `n = 8 * p * log p`
- [ ] d. `n = p * log p`

---

## Esercizio 4 (6 punti)

L'esecuzione del seguente programma:

```c
void* run(void* arg) {
    int* p = (int*)arg;
    sleep(*p);
    sleep(4 - (*p));
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t thid;
    int i = 1;
    pthread_create(&thid, NULL, &run, &i);
    sleep(i);
    i++;
    sleep(i);
    pthread_join(thid, NULL);
    return 0;
}
```

Su una architettura quad-core, durerà all'incirca:

- [ ] a. O poco più di 4 secondi o poco più di 5 secondi
- [ ] b. Poco più di 5 secondi
- [x] c. Poco più di 3 secondi
- [x] d. O poco più di 3 secondi o poco più di 4 secondi

---

## Esercizio 5 (fino a 7 punti)

Si realizzi uno scambio di dati tramite send/receive MPI tra 2 nodi entrambi ospitanti una matrice di interi. In particolare, utilizzando `MPI_Type_vector`, si vuole trasferire il contenuto della **diagonale principale** della matrice del nodo 0 nella **diagonale secondaria** della matrice del nodo 1, con una sola operazione di send/receive.

Si consideri il seguente codice:

```c
#define NCOLS 200
#define NROWS 200
int rank;
int mat[NROWS][NCOLS];
// ...

void exchDiagonal() {
    // ...
}

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    exchDiagonal();
    MPI_Finalize();
    return 0;
}
```

Si fornisca una implementazione della funzione `exchDiagonal()` e delle variabili necessarie.

> **N.B.** Lo scambio delle diagonali deve essere eseguito tramite una sola send/receive MPI per diagonale utilizzando `MPI_Type_vector`.

---

**Soluzione:**

```c
void exchDiagonal() {




}
```

---

## Esercizio 6 (fino a 8 punti)

Si vuole realizzare un programma parallelo con `pthread` che esegua una lista di task. Un certo numero (`mainThreads`) di thread "principali" si dividono equamente i task. Ogni thread principale può creare altri thread per parallelizzare l'esecuzione, fino a un massimo di `maxThreads` thread contemporaneamente attivi per thread principale.

Si consideri il seguente codice:

```c
#define mainThreads XX
#define maxThreads YY
#define numTasks ZZ

struct task { // do not modify!!!
    int id;
    void doJob();
};

task tasks[numTasks];

void init(task* v);

struct mainThreadInfo {
    // ...
};

void initMainThread(mainThreadInfo* info) {
    // ...
}

void executeTask(task* t, mainThreadInfo* info) {
    // ...
}

void endMainThread(mainThreadInfo* info) {
    // ...
}

void* run(void* arg) {
    int i = *(int*)arg;
    int start = i * numTasks / mainThreads;
    int end = (i + 1) * numTasks / mainThreads;
    mainThreadInfo info;
    initMainThread(&info);
    for (i = start; i < end; i++)
        executeTask(&tasks[i], &info);
    endMainThread(&info);
    delete (int*)arg;
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t pth[mainThreads];
    init(tasks);
    for (int i = 0; i < mainThreads; i++) {
        int* p = new int;
        *p = i;
        pthread_create(&pth[i], NULL, &run, p);
    }
    for (int i = 0; i < mainThreads; i++)
        pthread_join(pth[i], NULL);
    return 0;
}
```

Si consideri `init()` e i metodi `doJob()` già implementati. Fornire una implementazione di `initMainThread()`, `executeTask()`, `endMainThread()`, della struct `mainThreadInfo`, ed eventuali altre funzioni/variabili necessarie, in modo da garantire che ogni thread principale esegua i task in parallelo lanciando altri thread fino a un massimo di `maxThreads` contemporaneamente attivi.

> **N.B.** Si consideri, per semplicità, che `numTasks` sia multiplo di `mainThreads`.

---

**Soluzione:**

```c
// Variabili globali / dichiarazioni aggiuntive




// struct mainThreadInfo




// initMainThread()




// executeTask()




// endMainThread()


```

---

## Signature di riferimento

### POSIX Threads

```c
int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
                   void *(*start_routine)(void *), void *arg);
int pthread_join(pthread_t thread, void **value_ptr);

int pthread_mutex_init(pthread_mutex_t *mutex, pthread_mutex_attr *attr);
int pthread_mutex_lock(pthread_mutex_t *mutex);
int pthread_mutex_unlock(pthread_mutex_t *mutex);
int pthread_mutex_destroy(pthread_mutex_t *mutex);

int pthread_cond_init(pthread_cond_t *cond, pthread_condattr_t *cond_attr);
int pthread_cond_destroy(pthread_cond_t *cond);
pthread_cond_wait(&a_c_v, &a_mutex);
pthread_cond_signal(pthread_cond_t *cond);
pthread_cond_broadcast(pthread_cond_t *cond);
```

### MPI

```c
MPI_Init(&argc, &argv);
MPI_Comm_size(comm, &size);
MPI_Comm_rank(comm, &rank);
MPI_Finalize();

int MPI_Send(void *buf, int count, MPI_Datatype datatype,
             int dest, int tag, MPI_Comm comm);
int MPI_Recv(void *buf, int count, MPI_Datatype datatype,
             int source, int tag, MPI_Comm comm, MPI_Status *status);
MPI_Get_count(MPI_Status *status, MPI_Datatype datatype, int *count);

int MPI_Isend(void *buf, int count, MPI_Datatype datatype,
              int dest, int tag, MPI_Comm comm, MPI_Request *request);
int MPI_Wait(MPI_Request *request, MPI_Status *status);
int MPI_Test(MPI_Request *request, int *flag, MPI_Status *status);

int MPI_Type_vector(int block_count, int block_length, int stride,
                    MPI_Datatype old_datatype, MPI_Datatype *new_datatype);
int MPI_Type_commit(MPI_Datatype *datatype);
int MPI_Type_free(MPI_Datatype *datatype);
```
