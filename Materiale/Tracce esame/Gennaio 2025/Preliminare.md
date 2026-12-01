## Esercizio 1 (5 punti)

Sia `2 * p * log p` l'overhead `To` generato da un problema parallelo che gira su `p` processori con tempo seriale `Ts = n`, dove `n` è la dimensione del problema. Affinché l'efficienza venga mantenuta all'80% (cioè 0.8), la relazione tra `n` e `p` deve essere:

- [x] a. `n = 8 * p * log p`
- [ ] b. `n = 4 * p * log p`
- [ ] c. `n = 18 * p * log p`
- [ ] d. `p = 4 * n`

---

## Esercizio 2 (5 punti)

Dato un ipercubo di dimensione 4, sia il tempo di comunicazione punto-punto tra due nodi adiacenti uguale a `Tw`. Trascurando i tempi di computazione, il tempo impiegato da un messaggio inviato dal nodo 3 al nodo 14 è uguale in media a:

- [ ] a. `4 * Tw`
- [ ] b. `2 * Tw`
- [x] c. `3 * Tw`
- [ ] d. `Tw * log(16)`

---

## Esercizio 3 (5 punti)

Il seguente codice eseguito in un contesto a memoria condivisa:

```c
int n = 1000;
int NTHREAD = 10;
pthread_mutex_t mutex;
int num = 0;

void* run(void* arg) {
    for (int i = 0; i < n; i++)
        num++;
    return NULL;
}

int main(int arg, char* argv[]) {
    pthread_t thid[NTHREAD];
    for (int i = 0; i < NTHREAD; i++)
        pthread_create(&thid[i], NULL, &run, NULL);
    for (int i = 0; i < NTHREAD; i++)
        pthread_join(thid[i], NULL);
    printf("num=%d\n", num);
}
```

Stamperà in output:

- [ ] a. Esattamente 1000
- [x] b. Un numero tra 1000 e 10000
- [ ] c. Esattamente 10000
- [ ] d. Un numero maggiore o uguale a 10000

---

## Esercizio 4 (7 punti)

Dato la seguente porzione di codice MPI:

```c
if (rank == 0) {
    MPI_Send(data, MAXSIZE, MPI_INT, 1, TAG, MPI_COMM_WORLD);
    MPI_Recv(data, MAXSIZE, MPI_INT, 1, TAG, MPI_COMM_WORLD, &status);
    MPI_Send(data, MAXSIZE, MPI_INT, 2, TAG, MPI_COMM_WORLD);
    MPI_Recv(data, MAXSIZE, MPI_INT, 2, TAG, MPI_COMM_WORLD, &status);
} else if (rank == 1) {
    MPI_Recv(data, MAXSIZE, MPI_INT, 0, TAG, MPI_COMM_WORLD, &status);
    MPI_Send(data, MAXSIZE, MPI_INT, 0, TAG, MPI_COMM_WORLD);
    MPI_Send(data, MAXSIZE, MPI_INT, 2, TAG, MPI_COMM_WORLD);
    MPI_Recv(data, MAXSIZE, MPI_INT, 2, TAG, MPI_COMM_WORLD, &status);
} else if (rank == 2) {
    ...
}
```

Chiamando `S0` l'operazione di `MPI_Send` indirizzata al nodo di rank 0, `S1` la `MPI_Send` verso il nodo di rank 1 e `R0`/`R1` le operazioni di ricezione (`MPI_Recv`) dal nodo di rank 0/1 rispettivamente, indicare quale ordine di esecuzione per il rank 2 **NON** esclude la possibilità di deadlock:

- [x] a. `R0 - S1 - R1 - S0`
- [ ] b. `R1 - R0 - S0 - S1`
- [ ] c. `R1 - S1 - R0 - S0`
- [ ] d. `R0 - R1 - S1 - S0`
Siccome ci sono già le send di rank 0 e 1 (S1, S2) in attesa, rank 2 deve fare prima una Recv di 0 e 1 
---

## Esercizio 5 (8 punti)

L'esecuzione del seguente programma:

```c
pthread_mutex_t mutex;

void* run(void* arg) {
    int* p = (int*)arg;
    pthread_mutex_lock(&mutex);
    (*p)--;
    sleep(1);
    pthread_mutex_unlock(&mutex);
    sleep(2);
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t thid[3];
    pthread_mutex_init(&mutex, NULL);
    int n = 5;
    for (int i = 0; i < 3; i++)
        pthread_create(&thid[i], NULL, &run, &n);
    sleep(1);
    sleep(5 - n);
    for (int i = 0; i < 3; i++)
        pthread_join(thid[i], NULL);
    pthread_mutex_destroy(&mutex);
    return 0;
}
```

Su una architettura quad-core, durerà all'incirca:

- [ ] a. Poco più di 3 secondi
- [x] b. Poco più di 5 secondi
- [ ] c. Poco più di 6 secondi
- [ ] d. Poco più di 9 secondi