
## Domanda 1 (5 punti)

Il tempo impiegato per l'operazione di compare/split in un algoritmo di sorting parallelo implementato su p nodi e n elementi è proporzionale a:

- [x] a. n/p
- [ ] b. n²/p
- [ ] c. Dipende dal particolare algoritmo parallelo di sorting
- [ ] d. p log n

---

## Domanda 2 (5 punti)

In una rete ad Ipercubo di dimensione 4, qual è il percorso di un messaggio tra il nodo 6 (0110) e il nodo 12 (1101) adottando l'algoritmo di routing?

- [x] a. 0110 → 0111 → 0101 → 1101
- [ ] b. 0110 → 0101 → 1100 → 1101
- [ ] c. 0110 → 0111 → 0011 → 1101
- [ ] d. È impossibile effettuare un routing tra i nodi indicati.

---

## Domanda 3 (5 punti)

Il seguente codice eseguito in un contesto a memoria condivisa:

```c
pthread_mutex_t mutex;

void* run(void* arg) {
    int* p = (int*)arg;
    pthread_mutex_lock(&mutex);
    printf("I am %d\n", *p);
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t thid[3];
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < 3; i++) {
        int* p = new int;
        *p = i;
        pthread_mutex_lock(&mutex);
        pthread_create(&thid[i], NULL, &run, p);
        pthread_mutex_unlock(&mutex);
    }

    for (int i = 0; i < 3; i++)
        pthread_join(thid[i], NULL);
    pthread_mutex_destroy(&mutex);
    return 0;
}
```

Può andare in deadlock:

- [ ] a. Sempre
- [ ] b. In base a come i thread vengono schedulati
- [ ] c. Solo in architetture con meno di 4 core
- [x] d. Mai

---

## Domanda 4 (7 punti)

Si vuole realizzare uno scambio di dati tramite send/receive MPI tra 2 nodi entrambi ospitanti una matrice quadrata di interi, in modo da copiare il contenuto delle celle indicate in nero (pattern a scacchiera).
![[image-5.png]] 
Qual è il numero di Type Vector che è necessario definire per effettuare lo scambio dei dati?

- [ ] a. 1
- [x] b. 2
- [ ] c. 5
- [ ] d. 10

---

## Domanda 5 (8 punti)

L'esecuzione del seguente programma:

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
    int n = 6;
    for (int i = 0; i < 3; i++)
        pthread_create(&thid[i], NULL, &run, &n);
    for (int i = 0; i < 3; i++)
        pthread_join(thid[i], NULL);
    pthread_mutex_destroy(&mutex);
    return 0;
}
```

Su una architettura quad-core, durerà all'incirca:

- [ ] a. Poco più di 3 secondi
- [ ] b. Poco più di 5 secondi
- [x] c. Poco più di 6 secondi
- [ ] d. Poco più di 9 secondi