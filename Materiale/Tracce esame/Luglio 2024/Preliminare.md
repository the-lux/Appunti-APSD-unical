## Domanda 1

Sia P(p, n) un problema parallelo di p processori e di dimensione n, caratterizzato da una frazione seriale del 25%. Mantenendo costante n, lo speed-up ottenibile sarà al più:
- [ ] a. 25
- [ ] b. <span style="color:rgb(0, 176, 80)">4</span>
- [ ] c. 0,04
- [x] d. Dipende dalla specifica topologia della rete di interconnessione utilizzata

---

## Domanda 2

Sia P(p, n) un problema parallelo di p processori e di dimensione n, caratterizzato da un overhead To = 8 p log p e tempo seriale Ts = 2 n. Siano P1(2, 256) e P2(8, n2) due istanze di P. Affinché l'efficienza venga mantenuta costante per P1 e P2, quale deve essere il valore di n2?

- [ ] a. n2 = 2048
- [x] b. n2 = 3072
- [ ] c. n2 = 2 * log 256
- [ ] d. n2 = 2706

---

## Domanda 3

Dato un ipercubo di dimensione 4, i nodi vicini del nodo 7 sono:

- [ ] a. 5, 6, 8, 9
- [ ] b. 6, 10, 14, 15
- [x] c. 3, 5, 6, 15
- [ ] d. 3, 5, 8, 10

---

## Domanda 4

Si consideri il seguente programma Posix:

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

- [ ] a. fillTime=1, carTime=2, numFill=7, numCar=8
- [ ] b. fillTime=2, carTime=1, numFill=8, numCar=7
- [ ] c. fillTime=1, carTime=2, numFill=8, numCar=7
- [x] d. fillTime=2, carTime=1, numFill=7, numCar=8

---

## Domanda 5

Si vuole realizzare un trasferimento dati utilizzando MPI_Send. In memoria si ha una matrice M×N con N divisibile per k. Quanti MPI_Datatype minimi è necessario definire per spedire tutte le colonne con indice multiplo di k?

- [x] a. 1
- [ ] b. k
- [ ] c. N/k
- [ ] d. N