[[Preliminare_APSD_GiugnoA - Ris.pdf]]
## Domanda 1

Si supponga che il tempo di comunicazione di una rete ad ipercubo composta da N nodi, per una comunicazione punto-punto tra due nodi adiacenti, sia uguale a Tw. Trascurando i tempi di computazione, si indichi quale è il tempo necessario per rendere ordinata una sequenza bitonica nel caso in cui ogni nodo contenga un numero.

- [ ] <span style="color:rgb(0, 176, 80)">a. Tw * log N</span>
- [x] <span style="color:rgb(255, 0, 0)">b. Tw * log² N</span>
- [ ] 
- [ ] c. Tw * Tw
- [ ] d. N² * log Tw

---

## Domanda 2

Sia 4 * p * log p l'overhead To generato da un problema parallelo che gira su p processori con tempo seriale pari a Ts = 2 * n, dove n sia la dimensione del problema. Affinché l'efficienza venga mantenuta al 90% (cioè 0.9), la relazione tra n e p deve essere:

- [ ] a. n = 4 * p * log p
- [x] b. n = 18 * p * log p
- [ ] c. p = 4 * n
- [ ] d. n = 8 * p * log p

---

## Domanda 3

Dato un ipercubo di dimensione 3, sia il tempo di comunicazione punto-punto tra due nodi adiacenti uguale a Tw. Trascurando i tempi di computazione, il tempo impiegato da un messaggio inviato dal nodo 1 al nodo 6 è uguale in media a:

- [ ] a. 6 * Tw
- [ ] b. 2 * Tw
- [x] c. 3 * Tw
- [ ] d. Tw * log(16)

---

## Domanda 4

L'esecuzione del seguente programma Posix:

```c
void* run(void* arg) {
    int* p = (int*)arg;
    sleep(1);
    pthread_t thid;
    if (*p < 4)
        pthread_create(&thid, NULL, &run, p);
    sleep(1);
    pthread_join(thid, NULL);
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t thid;
    int i = 1;
    pthread_create(&thid, NULL, &run, &i);
    for (i = 2; i < 5; i++)
        sleep(1);
    pthread_join(thid, NULL);
    return 0;
}
```

su una architettura quad-core, durerà:

- [ ] a. Al massimo poco più di 3 secondi
- [x] b. O poco più di 3 secondi, o poco più di 4 secondi
- [ ] c. O poco più di 5 secondi, o poco più di 6 secondi
- [ ] d. Al massimo poco più di 6 secondi

---

## Domanda 5

Considerando il seguente codice MPI:

```c
int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &nProc);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int nblockSend=3; int bsizeSend=5; int strideSend=7;
    int nblockRec=3;  int bsizeRec=6;  int strideRec=8;

    int dimS = (nblockSend-1)*strideSend + bsizeSend;
    int dimR = (nblockRec-1)*strideRec  + bsizeRec;

    vs = new int[dimS]; vr = new int[dimR];

    if (rank == 0)
        for (int i = 0; i < dimS; i++) vs[i] = i;
    else
        for (int i = 0; i < dimR; i++) vr[i] = 0;

    MPI_Type_vector(nblockSend, bsizeSend, strideSend, MPI_INT, &sendDT);
    MPI_Type_commit(&sendDT);
    MPI_Type_vector(nblockRec, bsizeRec, strideRec, MPI_INT, &recDT);
    MPI_Type_commit(&recDT);

    MPI_Status status;
    if (rank == 0)
        MPI_Send(vs, 1, sendDT, 1, 17, MPI_COMM_WORLD);
    else
        MPI_Recv(vr, 1, recDT, 0, 17, MPI_COMM_WORLD, &status);

    if (rank == 1) {
        for (int i = 0; i < dimR; i++)
            if (i == 0) printf("%d", vr[i]);
            else        printf(", %d", vr[i]);
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}
```

Dire quale sarà l'output prodotto tra le seguenti opzioni:

- [ ] a. 0, 1, 2, 3, 4, 0, 0, 0, 7, 8, 9, 10, 11, 0, 0, 0, 14, 15, 16, 17, 18
- [ ] b. 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18
- [x] c. 0, 1, 2, 3, 4, 7, 0, 0, 8, 9, 10, 11, 14, 15, 0, 0, 16, 17, 18, 0, 0, 0
- [ ] d. 0, 1, 2, 3, 4, 5, 0, 0, 7, 8, 9, 10, 11, 12, 0, 0, 14, 15, 16, 17, 18