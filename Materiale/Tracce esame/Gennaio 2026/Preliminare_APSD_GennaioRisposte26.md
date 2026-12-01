# Test Preselettivo — Algoritmi Paralleli e Sistemi Distribuiti
**Appello del 19 Gennaio 2026**
Durata: 45 minuti

---

## Esercizio 1

Sia `P(p, n)` un problema parallelo di `p` processori e di dimensione `n`, caratterizzato da un overhead `To = 4 * p * log p` e tempo seriale `Ts = 4n`. Siano `P1(2, 512)` e `P2(8, n2)` due istanze di `P`. Affinché l'efficienza venga mantenuta costante per `P1` e `P2`, quale deve essere il valore di `n2`?

- [ ] a. `n2 = 1024`
- [x] b. `n2 = 6144`
- [ ] c. `n2 = 2 * log 128`
- [ ] d. `n2 = 2706`

---

## Esercizio 2

Dato un ipercubo di dimensione 4, i nodi vicini del nodo 5 sono:

- [ ] a. `1, 4, 6, 9`
- [ ] b. `6, 9, 10, 11`
- [x] c. `1, 4, 7, 13`
- [ ] d. `3, 5, 8, 10`

---

## Esercizio 3

Il seguente codice eseguito in un contesto a memoria condivisa:

```c
int n = 100000;
int NTHREAD = 10;
pthread_mutex_t mutex;
int num = 0;

void* run(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < n; i++) {
        if (id % 2 == 0)
            pthread_mutex_lock(&mutex);
        num++;
        if (id % 2 == 0)
            pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main(int arg, char* argv[]) {
    pthread_t thid[NTHREAD];
    pthread_mutex_init(&mutex, NULL);
    for (int i = 0; i < NTHREAD; i++) {
        int* p = new int;
        *p = i;
        pthread_create(&thid[i], NULL, &run, p);
    }
    for (int i = 0; i < NTHREAD; i++)
        pthread_join(thid[i], NULL);
    pthread_mutex_destroy(&mutex);
    printf("num=%d\n", num);
}
```

Stamperà in output:

- [ ] a. Un numero tra 100000 e 1000000
- [x] b. Un numero tra 500000 e 1000000
- [ ] c. Esattamente 1000000
- [ ] d. Un numero tra 0 e 1000000

---

## Esercizio 4

Si consideri il seguente programma POSIX:

```c
pthread_mutex_t mutexFuel;
pthread_cond_t condFuel;
int fuel = 0;
int fillTime = XXX;
int carTime  = XXX;
int numFill  = XXX;
int numCar   = XXX;
int tot = numFill * numCar;

void* fuel_filling(void* arg) {
    int* p = (int*)arg;
    for (int i = 0; i < *p; i++) {
        sleep(fillTime);
        pthread_mutex_lock(&mutexFuel);
        fuel += tot / (*p);
        pthread_mutex_unlock(&mutexFuel);
        pthread_cond_signal(&condFuel);
    }
    return NULL;
}

void* car(void* arg) {
    int* p = (int*)arg;
    pthread_mutex_lock(&mutexFuel);
    while (fuel < tot / (*p))
        pthread_cond_wait(&condFuel, &mutexFuel);
    fuel -= tot / (*p);
    pthread_mutex_unlock(&mutexFuel);
}

int main(int argc, char* argv[]) {
    pthread_t thfill, thcar;
    pthread_mutex_init(&mutexFuel, NULL);
    pthread_cond_init(&condFuel, NULL);

    pthread_create(&thfill, NULL, &fuel_filling, &numFill);
    for (int i = 0; i < numCar; i++) {
        sleep(carTime);
        pthread_create(&thcar, NULL, &car, &numCar);
    }
    for (int i = 0; i < numCar; i++)
        pthread_join(thcar, NULL);
    pthread_join(thfill, NULL);
    pthread_mutex_destroy(&mutexFuel);
    pthread_cond_destroy(&condFuel);
    return 0;
}
```

In quale delle seguenti configurazioni può verificarsi deadlock?

- [ ] a. `fillTime=1, carTime=2, numFill=7, numCar=8`
- [ ] b. `fillTime=2, carTime=1, numFill=8, numCar=7`
- [ ] c. `fillTime=1, carTime=2, numFill=8, numCar=7`
- [x] d. `fillTime=2, carTime=1, numFill=7, numCar=8`

---

## Esercizio 5

Si consideri una matrice `MxN` memorizzata in modo contiguo in memoria, e sia `k` un intero positivo. Si vogliono spedire tutte le `k²` porzioni di matrice ottenute partizionando sia le `M` righe che le `N` colonne per `k` partizioni. Si consideri il caso in cui `N` è divisibile per `k` mentre `M` **non** è divisibile per `k`. Volendo spedire ogni porzione con una singola send MPI, quanti datatype di tipo `MPI_Type_vector` è necessario, al minimo, definire?

- [ ] a. 1
- [x] b. 2
- [ ] c. k
- [ ] d. 4
