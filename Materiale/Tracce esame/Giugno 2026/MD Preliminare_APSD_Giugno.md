.## Esercizio 1

Sia `P(p, n)` un problema parallelo di `p` processori e di dimensione `n`, caratterizzato da un overhead `To = 4 * p * log p` e tempo seriale `Ts = 2n`. Siano `P1(2, 256)` e `P2(4, n2)` due istanze di `P`. Affinché l'efficienza venga mantenuta costante per `P1` e `P2`, quale deve essere il valore di `n2`?

- [ ] a. `n2 = 2048`
- [x] b. `n2 = 1024`
- [ ] c. `n2 = 4 * log 256`
- [ ] d. `n2 = 2706`


---

## Esercizio 2

Sia `(a4 a3 a2 a1)` la codifica di un nodo di un ipercubo di dimensione 4, con `ai` il bit lungo la dimensione i-esima. Durante l'esecuzione di un algoritmo parallelo, un messaggio deve essere inviato dal nodo sorgente `S = 0011` al nodo destinazione `D = 1100`. Se si adotta l'algoritmo di routing deterministico E-cube, quale sarà la sequenza esatta dei nodi intermedi attraversati dal messaggio?

- [x] a. `0010, 0000, 0100, 1100`
- [ ] b. `0001, 1001, 1101, 1100`
- [ ] c. `0010, 0110, 0100, 1100`
- [ ] d. `1011, 0011, 0110, 1100`

---

## Esercizio 3

Si consideri la seguente porzione di codice relativa al merge sort in versione parallela utilizzando i thread POSIX:

```c
void* run(void* args) {
    info* i = (info*)args;
    int q;
    if (i->p < i->r) {
        q = (i->p + i->r) / 2;

        info sin;
        sin.p = i->p;
        sin.r = q;
        pthread_t thidSin;
        pthread_create(&thidSin, NULL, &run, &sin);

        info des;
        des.p = q + 1;
        des.r = i->r;
        pthread_t thidDes;
        pthread_create(&thidDes, NULL, &run, &des);

        pthread_join(thidSin, NULL);
        pthread_join(thidDes, NULL);

        merge(i->p, q, i->r); // Unisci i sotto-vettori ordinati
    }
    return NULL;
}
```

Tale implementazione, nonostante produca un risultato corretto e i thread siano utilizzati in modo formalmente corretto, può risultare in performance parallele via via più scadenti al crescere della dimensione dell'input, principalmente per quale delle seguenti cause?

- [x] a. Numero di thread attivi contemporaneamente troppo elevato
- [ ] b. La funzione `merge` non è stata parallelizzata
- [ ] c. Le funzioni `pthread_join` invocate come nel codice rendono di fatto l'esecuzione sequenziale
- [ ] d. Per la presenza di problemi di false sharing

---

## Esercizio 4

```c
pthread_mutex_t mutex;

void* run(void* arg) {
    int* p = (int*)arg;
    sleep(1);
    pthread_mutex_lock(&mutex);
    (*p)--;
    sleep(5 - *p);
    pthread_mutex_unlock(&mutex);
    sleep(2);
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t thid[3];
    pthread_mutex_init(&mutex, NULL);
    int i = 3;
    while (i < 6) {
        pthread_create(&thid[i - 3], NULL, &run, &i);
        i++;
    }
    for (int i = 0; i < 3; i++)
        pthread_join(thid[i], NULL);
    pthread_mutex_destroy(&mutex);
    return 0;
}
```

Su una architettura quad-core, durerà all'incirca:

- [x] a. Poco più di 6 secondi
- [ ] b. Poco più di 3 secondi
- [ ] c. Poco più di 5 secondi
- [ ] d. Poco più di 9 secondi

---

## Esercizio 5

Cosa sarà stampato dal seguente codice MPI?

```c
int rank;
MPI_Datatype sendDT;
MPI_Datatype recDT;
#define dim 21
int v[dim];

void exchInfo() {
    MPI_Status status;
    if (rank == 0)
        MPI_Send(v, 1, sendDT, 1, 17, MPI_COMM_WORLD);
    if (rank == 1)
        MPI_Recv(v, 1, recDT, 0, 17, MPI_COMM_WORLD, &status);
}

void prepare() {
    for (int i = 0; i < dim; i++)
        v[i] = i;
}

int main(int argc, char* argv[]) {
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (rank == 0) {
        prepare();
    }
    MPI_Type_vector(3, 4, 8, MPI_INT, &sendDT);
    MPI_Type_commit(&sendDT);
    MPI_Type_vector(4, 3, 1, MPI_INT, &recDT);
    MPI_Type_commit(&recDT);
    exchInfo();
    if (rank == 1) {
        for (int i = 0; i < XX; i++)
            printf("%d ", v[i]);
        printf("\n");
    }
    MPI_Finalize();
    return 0;
}
```

- [ ] a. `0 3 10 17 18 19`
- [ ] b. `0 1 2 3 4 5 6 7 8 9 10 11`
- [x] c. `0 1 2 3 8 9 10 11 16 17 18 19`
- [ ] d. `0 1 2 8 9 10 16 17 18`
