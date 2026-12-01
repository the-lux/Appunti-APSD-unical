# Test Preselettivo — Algoritmi Paralleli e Sistemi Distribuiti
**Appello del 19 Febbraio 2026**
Durata: 45 minuti

---

## Esercizio 1

Sia data una sequenza bitonica di `n` numeri su un ipercubo di dimensione `p`. Il tempo impiegato per ordinare l'intera sequenza in modo crescente è proporzionale a:

- [x] a. `n/p * log p`
- [ ] b. Dipende dal particolare algoritmo parallelo di sorting
- [ ] c. `n * log p`
- [ ] d. `log p`

---

## Esercizio 2

Si supponga di avere un algoritmo di routing dimension-ordered di tipo two-step su mesh 2D non toroidale di dimensione `NX x NY`, con tempo di comunicazione punto-punto tra due nodi adiacenti uguale a `Tw`. Trascurando i tempi di start-up, qual è il tempo massimo che può impiegare un messaggio spedito da un nodo generico `S` a un nodo generico `D` (con `S != D`)?

- [x] a. `2 * Tw * (Nx + Ny) - Tw`
- [ ] b. `Tw * Nx * Ny`
- [ ] c. `Tw * (Nx + Ny)`
- [ ] d. `Tw * log(Nx + Ny)`

---

## Esercizio 3

Si consideri il seguente codice POSIX eseguito su un sistema quad-core:

```c
void* func(void* i) {
    int* p = (int*)i;
    sleep(1);
    printf("%d\n", *p);
    return NULL;
}

void* run(void* arg) {
    int* p = (int*)arg;
    int a = 1;
    [*]
    pthread_t thid;
    pthread_create(&thid, NULL, &func, p);
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t thid;
    int i = 1;
    pthread_create(&thid, NULL, &run, &i);
    sleep(2);
    i++;
    pthread_join(thid, NULL);
    return 0;
}
```

Utilizzando una delle istruzioni elencate di seguito al posto di `[*]`, l'esecuzione del programma stamperà a video il numero `1` tranne in un caso in cui il programma **potrebbe esibire un comportamento imprevisto**. Quale?

- [ ] a. `p = &a;`
- [x] b. `*p = a;`
- [ ] c. `p = new int(a);`
- [ ] d. `a++;`

---

## Esercizio 4

L'esecuzione del seguente programma:

```c
pthread_mutex_t mutex;
pthread_cond_t cond;
bool b = false;

void* threadFunc(void* arg) {
    sleep(*(int*)arg);
    pthread_mutex_lock(&mutex);
    b = true;
    pthread_mutex_unlock(&mutex);
    pthread_cond_broadcast(&cond);
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t th0[5], th1[5];
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);
    int a = 3;
    for (int i = 0; i < 5; i++) {
        int* p = new int(i + a);
        pthread_create(&th0[i], NULL, &threadFunc, p);
    }
    pthread_mutex_lock(&mutex);
    while (!b) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);
    for (int i = 0; i < 5; i++) {
        int* p = new int(i + a);
        pthread_create(&th1[i], NULL, &threadFunc, p);
    }
    for (int i = 0; i < 5; i++)
        pthread_join(th1[i], NULL);
}
```

Su una architettura quad-core, durerà all'incirca:

- [ ] a. Poco più di 10 secondi
- [ ] b. Poco più di 7 secondi
- [ ] c. Poco più di 14 secondi
- [ ] d. Poco più di 6 secondi

---

## Esercizio 5

Si consideri la seguente porzione di codice MPI:

```c
MPI_Type_vector(NBlocks, BlockSize, Stride, MPI_BYTE, &newDT);
MPI_Isend(&v[0], 1, newDT, rank, label, MPI_COMM_WORLD, &request);
```

Quanti byte di memoria devono essere allocati al minimo per l'array `v` affinché si possa escludere un segmentation fault? (N.B. si consideri `BlockSize <= Stride`)

- [ ] a. `(NBlocks - 1) * Stride + BlockSize`
- [ ] b. `BlockSize * NBlocks`
- [ ] c. `Stride * NBlocks`
- [x] d. `NBlocks * BlockSize + Stride`
