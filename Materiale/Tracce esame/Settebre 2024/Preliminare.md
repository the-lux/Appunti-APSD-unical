## Domanda 1 (5 punti)

Il tempo impiegato per ordinare un vettore di lunghezza n partizionato su p nodi utilizzando l'algoritmo bitonic sort è proporzionale a:

- [x] a. n/p log(n/p) + n/p log² p
- [ ] b. n/p + log² p
- [ ] c. n/p log(n) + n/p log p
- [ ] d. n log n + n/p log² p

---

## Domanda 2 (5 punti)

In una rete Omega multi-stage a 8 ingressi e 8 uscite, si considerino 2 spedizioni contemporanee, una dal nodo a0a1a2 (rappresentazione binaria) al nodo a'0a'1a'2 e l'altra dal nodo b0b1b2 al nodo b'0b'1b'2. In quale caso tra i seguenti si può verificare congestione tra il primo stadio e il secondo stadio?

- [ ] a. Mai
- [ ] b. a0 = a'0 AND b0 = b'0
- [x] c. a0 = a'0 XOR b0 = b'0
- [ ] d. a0 != a'0 AND b0 != b'0
![[image-8.png]]
---

## Domanda 3 (5 punti)

Si consideri il seguente codice:

```c
int n = 1 000 000 000;
int vet[10 000];
int caso = XXX;

void* run0(void* arg) {
    for (int i = 0; i < n; i++) {
        int a = vet[0];
    }
    return NULL;
}

void* run1(void* arg) {
    int b = 1;
    int a;
    for (int i = 0; i < n; i++) {
        switch (caso) {
            case 0: a = vet[1];    break;
            case 1: a = vet[9999]; break;
            case 2: vet[1]++;      break;
            case 3: vet[9999]++;   break;
        }
    }
    return NULL;
}

int main(int arg, char* argv[]) {
    pthread_t thid0, thid1;
    pthread_create(&thid0, NULL, &run0, NULL);
    pthread_create(&thid1, NULL, &run1, NULL);
    pthread_join(thid0, NULL);
    pthread_join(thid1, NULL);
}
```

Chiamando Ti il tempo d'esecuzione di questo codice con caso=i (i=0..3), quale delle seguenti affermazioni risulta vera?

- [ ] a. T0 > T1 e T2 > T3
- [x] b. T0 < T1 e T2 > T3
- [ ] c. T0 < T1 e T2 < T3
- [ ] d. T0 > T1 e T2 < T3

**False sharing** = due thread toccano variabili _diverse_ ma nella _stessa cache line_, e almeno uno scrive → ogni scrittura invalida il blocco nell'altra CPU → continui "scarichi" dalla RAM → lentissimo.
Quindi:
- Caso 2: `run0` legge `vet[0]`, `run1` scrive `vet[1]` → **stessa cache line → false sharing → lento**
- Caso 3: `run0` legge `vet[0]`, `run1` scrive `vet[9999]` → **cache line diverse → nessun problema → veloce**

---
## Domanda 4 (8 punti)

Si consideri il seguente programma Posix:

```c
void func(int i) {
    sleep(1);
    sleep(4 - i);
}

void* run(void* arg) {
    int* p = (int*)arg;
    sleep(1);
    func(*p);
}

int main(int argc, char* argv[]) {
    pthread_t thid;
    int i = 1;
    pthread_create(&thid, NULL, &run, &i);
    sleep(1);
    i++;
    sleep(1);
    i++;
    pthread_join(thid, NULL);
    return 0;
}
```

Quale delle seguenti affermazioni riguardo la durata dell'esecuzione di questo programma è FALSA?

- [ ] a. può durare poco più di 4 secondi
- [ ] b. la durata può variare in differenti esecuzioni
- [x] c. può durare poco più di 3 secondi
- [ ] d. può durare poco più di 5 secondi

---

## Domanda 5 (7 punti)
![[image-9.png]]
Si vuole realizzare uno scambio di dati tramite send/receive MPI tra 2 nodi entrambi ospitanti una matrice quadrata di interi di dimensione NxN, in modo da copiare il contenuto di tutta la matrice, **eccetto** la diagonale principale, dal nodo 0 al nodo 1. Volendo realizzare lo scambio di dati tramite una sola operazione di send/receive, quale delle seguenti definizioni di datatype risulta corretta?

- [x] a. MPI_Type_vector(N-1, N, N+1, MPI_INT, &DT);
- [ ] b. MPI_Type_vector(N+1, N, N-1, MPI_INT, &DT);
- [ ] c. MPI_Type_vector(N-1, N, N-1, MPI_INT, &DT);
- [ ] d. MPI_Type_vector(N+1, N, N+1, MPI_INT, &DT);