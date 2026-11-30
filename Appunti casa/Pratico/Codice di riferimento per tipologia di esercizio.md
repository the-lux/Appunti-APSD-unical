# Automi cellulari
Vai alla guida specifica: [[Guida pratica agli Automi]]
# Scambio e Manipolazione di Matrici con `MPI_Type_vector`
### Sottomatrice Centrale (`exchCenter`)
Codice: [[E2 18 6 26.c]] Traccia: [[APSD/Materiale/Tracce esame/Giugno 2026/Traccia_APSD_Giugno.pdf|18 Giugno 2026]]
- **Cosa chiede la traccia:** Trasferire il blocco centrale $(C \times C)$ da una matrice $(A \times A)$ nel centro di una matrice $(B \times B)$ tra due nodi.
```cpp

#define A XXX

#define B XXX

#define C XXX

  

int rank;

int* mat;

MPI_Datatype sendC, recvC;

  

void exchCenter() {

    MPI_Status status;

    if (rank == 0) {

        int X = (A - C) / 2;

        MPI_Type_vector(C, C, A, MPI_INT, &sendC);

        MPI_Type_commit(&sendC);

        MPI_Send(&mat[X * A + X], 1, sendC, 1, 1, MPI_COMM_WORLD);

        MPI_Type_free(&sendC);

    } else {

        int X = (B - C) / 2;

        MPI_Type_vector(C, C, B, MPI_INT, &recvC);

        MPI_Type_commit(&recvC);

        MPI_Recv(&mat[X * B + X], 1, recvC, 0, 1, MPI_COMM_WORLD, &status);

        MPI_Type_free(&recvC);

    }

}

  

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    if (rank == 0)
        mat = new int[A * A];
    else
        mat = new int[B * B];

  

    exchCenter();

  

    MPI_Finalize();

    delete[] mat;

    return 0;

}

```
### Diagonale Principale $\to$ Secondaria (`exchDiagonal`)
- **Codice:** [[E2 26 6 23.c]]
- **Traccia:** [[APSD/Materiale/Tracce esame/Giugno 2023/Traccia_APSD_Giugno.pdf|26 Giugno 2023]]
- **Cosa chiede la traccia:** Trasferire la diagonale principale del nodo 0 nella diagonale secondaria del nodo 1 usando uno stride di $(N+1)$ in invio e $(N-1)$ in ricezione.
![[image-16.png]]
```cpp

#define N 200
int rank;
int mat[N][N];
MPI_Datatype SendDT, RecvDT;
void exchDiagonal() {

    if (rank == 0) {

        MPI_Type_vector(N, 1, N + 1, MPI_INT, &SendDT);

        MPI_Type_commit(&SendDT);

        MPI_Send(&mat[0][0], 1, SendDT, 1, 69, MPI_COMM_WORLD);

        MPI_Type_free(&SendDT);

    } else {

        MPI_Type_vector(N, 1, N - 1, MPI_INT, &RecvDT);

        MPI_Type_commit(&RecvDT);

        MPI_Recv(&mat[0][N - 1], 1, RecvDT, 0, 69, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        MPI_Type_free(&RecvDT);

    }

}

  

int main(int argc, char *argv[]) {

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    exchDiagonal();

    MPI_Finalize();

    return 0;

}

```

---

### Matrice Senza Diagonale Principale

- **Codice:** `Preliminare_APSD_SettembreARisposte.pdf`
- **Traccia:** Preliminare Settembre
- **Cosa chiede la traccia:** Configurare `MPI_Type_vector(N-1, N, N+1, MPI_INT, &DT)` per trasferire l'intera matrice escludendo la diagonale principale con una sola Send/Recv.

```cpp

#define N XXX

  

int rank;

int mat[N][N];

MPI_Datatype DT;

  

void exchMatrixNoDiag() {

    MPI_Type_vector(N - 1, N, N + 1, MPI_INT, &DT);

    MPI_Type_commit(&DT);

  

    if (rank == 0) {

        MPI_Send(&mat[0][1], 1, DT, 1, 1, MPI_COMM_WORLD);

    } else {

        MPI_Recv(&mat[0][1], 1, DT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

    }

  

    MPI_Type_free(&DT);

}

```

---
### Diagonale + Sopradiagonale nelle Ultime 2 Colonne

- **Codice:** `Preliminare_APSD_Luglio.pdf`
- **Traccia:** Preliminare Luglio
- **Cosa chiede la traccia:** Copiare la diagonale e sopradiagonale della matrice del nodo 0 nelle ultime due colonne della matrice del nodo 1.

```cpp

#define N 200

  

int rank;

int mat[N][N];

MPI_Datatype SendDT, RecvDT;

  

void exchDiagonals() {

    if (rank == 0) {

        // A = N + 1, B = N + 2

        MPI_Type_vector(N - 2, 2, N + 1, MPI_INT, &SendDT);

        MPI_Type_commit(&SendDT);

        MPI_Send((int*)mat + (N + 2), 1, SendDT, 1, 69, MPI_COMM_WORLD);

        MPI_Type_free(&SendDT);

    } else {

        // C = N, D = N - 2

        MPI_Type_vector(N - 2, 2, N, MPI_INT, &RecvDT);

        MPI_Type_commit(&RecvDT);

        MPI_Recv((int*)mat + (N - 2), 1, RecvDT, 0, 69, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        MPI_Type_free(&RecvDT);

    }

}

  

int main(int argc, char *argv[]) {

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    exchDiagonals();

    MPI_Finalize();

    return 0;

}

```

  

---
## 3. Calcolo Distribuito su Vettori e Riduzioni MPI

  

### Vettore con Spostamento Ciclico / Modulo

- **Codice:** [[E2 lug 26.c]]
- **Traccia:** [[APSD/Materiale/Tracce esame/Luglio 2026/Traccia_APSD_Luglio.pdf|17 Luglio 2026]]

- **Cosa chiede la traccia:** Calcolare $V(i) =\sum^k_{j=0}V((i-2j)\bmod N)$ scambiando la porzione locale con il partner distante

```cpp
#define N 100
#define k 5

int rank;
int nprocs;

// Variabili globali per mantenere lo stato tra createAndInit e compute
int* local_portion = NULL;
int* ext_vet = NULL;
int L_size;
int M_size;

void createAndInit(int* vet) {
    local_portion = vet;
    L_size = N / nprocs;
    M_size = 2 * (k - 1);

    // Allocazione del vettore esteso locale
    ext_vet = (int*) malloc((L_size + M_size) * sizeof(int));

    // Copia della porzione locale
    for (int i = 0; i < L_size; i++) {
        ext_vet[i] = vet[i];
    }

    // Se non occorre scambiare dati aggiuntivi (es. k=1), usciamo
    if (M_size == 0) {
        return;
    }

    // Calcolo del numero di elementi da richiedere ai processi successivi
    int m1 = (M_size < L_size) ? M_size : L_size;
    int m2 = M_size - m1;

    // Identificazione dei vicini nell'anello logico dei processi
    int dest1 = (rank - 1 + nprocs) % nprocs;
    int dest2 = (rank - 2 + nprocs) % nprocs;

    int src1 = (rank + 1) % nprocs;
    int src2 = (rank + 2) % nprocs;

    MPI_Request req1, req2;
    MPI_Status status;
    int sent1 = 0, sent2 = 0;

    // Invio non bloccante ai processi precedenti che necessitano dei dati di questo rank
    if (m1 > 0 && dest1 != rank) {
        MPI_Isend(vet, m1, MPI_INT, dest1, 1, MPI_COMM_WORLD, &req1);
        sent1 = 1;
    }
    if (m2 > 0 && dest2 != rank) {
        MPI_Isend(vet, m2, MPI_INT, dest2, 2, MPI_COMM_WORLD, &req2);
        sent2 = 1;
    }

    // Ricezione dai processi successivi
    if (m1 > 0) {
        if (src1 != rank) {
            MPI_Recv(&ext_vet[L_size], m1, MPI_INT, src1, 1, MPI_COMM_WORLD, &status);
        } else {
            for (int i = 0; i < m1; i++) {
                ext_vet[L_size + i] = vet[i];
            }
        }
    }

    if (m2 > 0) {
        if (src2 != rank) {
            MPI_Recv(&ext_vet[L_size + m1], m2, MPI_INT, src2, 2, MPI_COMM_WORLD, &status);
        } else {
            for (int i = 0; i < m2; i++) {
                ext_vet[L_size + m1 + i] = vet[i];
            }
        }
    }

    // Attesa completamento degli invii
    if (sent1) {
        MPI_Wait(&req1, &status);
    }
    if (sent2) {
        MPI_Wait(&req2, &status);
    }
}

void compute() {
    // Calcolo della sommatoria per ciascun elemento locale
    for (int i = 0; i < L_size; i++) {
        int sum = 0;
        for (int j = 0; j < k; j++) {
            sum += ext_vet[i + 2 * j];
        }
        local_portion[i] = sum;
    }

    // Liberazione della memoria ausiliaria
    if (ext_vet != NULL) {
        free(ext_vet);
        ext_vet = NULL;
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    int portion[N / nprocs];

    readPortion(portion);
    createAndInit(portion);
    compute();

    // write on output

    MPI_Finalize();
    return 0;
}

```

  

---

  

### Vettore con Sommatoria a Finestra / Stencil

- **Codice:** `Traccia_APSD_Luglio.pdf`

- **Traccia:** E2 su vettore con stencil

- **Cosa chiede la traccia:** Calcolare $V(i) = \sum_{j=0}^{k-1} V((i + 2j) \bmod N)$ ricevendo le porzioni dei processi successivi.

  

```cpp

// Nota: Il sorgente completo di questa traccia non è presente nelle fonti del notebook.

// Schema generale derivato dal metodo E2 su vettori:

// 1. Calcolo del numero di blocchi successivi remoti necessari a coprire lo shift massimo 2*(k-1)

// 2. Scambio dei blocchi tramite MPI_Sendrecv con i processi (rank + step) % nprocs

// 3. Sommatoria locale sugli elementi local_v[i_loc] e sui buffer ricevuti

```

  

---

  

### Riduzione ad Albero Binario Inverso (`calcMax` / `calcSum`)

- **Codice:** `Traccia_APSD_Settembre.pdf`

- **Traccia:** Riduzione ad albero in MPI

- **Cosa chiede la traccia:** Trovare il massimo globale distribuito in $\log_2(nprocs)$ passi raddoppiando la distanza ad ogni iterazione.

  

```cpp

// Nota: Il sorgente completo di questa traccia non è presente nelle fonti del notebook.

// Schema logico richiesto:

// for (int step = 1; step < nprocs; step *= 2) {

//     if (rank % (2 * step) == 0) -> MPI_Recv dal partner (rank + step) e aggiornamento max/sum

//     else if (rank % step == 0)  -> MPI_Send al partner (rank - step) e uscita dal ciclo

// }

```

  

---

  

## 4. Algoritmi Paralleli Classici (Sorting e Prodotto di Matrici)

  

### MergeSort Parallelo in Pthread

- **Codice:** `19_Gennaio_2026.txt`

- **Traccia:** 19 Gennaio 2026

- **Cosa chiede la traccia:** Parallelizzare la ricorsione del MergeSort creando worker thread e riunendo i risultati con `merge()`.

  

```cpp

// Nota: Il sorgente 19_Gennaio_2026.txt non è presente nelle fonti del notebook.

// Struttura richiesta dalla traccia:

// - Struct per passare (array, left, right, depth/numThreads) alla routine di thread

// - Creazione worker thread con pthread_create sulle sotto-partizioni fino alla soglia prevista

// - Attesa con pthread_join e fusione tramite merge()

```

  

---

  

### Bitonic Sort Distribuito in MPI

- **Codice:** `Traccia_APSD_Luglio.pdf`

- **Traccia:** Ordinamento bitonico parallelo

- **Cosa chiede la traccia:** Ordinare una sequenza bitonica divisa tra processi MPI tramite scambi e fusion-split a coppie.

  

```cpp

// Nota: Il sorgente completo non è presente nelle fonti del notebook.

// Funzioni di utilità fornite dalla traccia:

void convDecToBit(int dec, int bits[], int dim);

int convBitToDec(int bit[], int dim);

int log2(int num);

// Logica: scambio a coppie tra processi che differiscono sul bit k-esimo (rank ^ (1 << k))

// e mantenimento della metà inferiore o superiore dopo il merge ordinato.

```

  

---

  

### Moltiplicazione di Matrici a Blocchi in MPI (`computeCij`)

- **Codice:** `E2_14_nov_25.txt`

- **Traccia:** 14 Novembre 2025

- **Cosa chiede la traccia:** Implementare il calcolo di $C_{ij} = \sum A_{ik} B_{kj}$ distribuito su $nproc \times nproc$ processi scambiando i blocchi mancanti.

  

```cpp

int N = XXX;

int rank, nproc;

  

void getASubmatrix(int* M);

void getBSubmatrix(int* M);

void stampa(int* M);

void prod(int* C, int* A, int* B, int N);

void sum(int* C, int* A, int* B, int N);

void getIJ(int rank, int& i, int& j);

int getRank(int i, int j);

  

void computeCij(int* Cij, int* Aij, int* Bij) {

    int i, j;

    getIJ(rank, i, j);

  

    int subN = N / nproc;

    int blockSize = subN * subN;

  

    memset(Cij, 0, blockSize * sizeof(int));

  

    int Aik[blockSize], Bkj[blockSize], partialC[blockSize];

  

    for (int k = 0; k < nproc; k++) {

        if (k == j) {

            memcpy(Aik, Aij, blockSize * sizeof(int));

        } else {

            MPI_Request reqA;

            MPI_Isend(Aij, blockSize, MPI_INT, getRank(i, k), 0, MPI_COMM_WORLD, &reqA);

            MPI_Recv(Aik, blockSize, MPI_INT, getRank(i, k), 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            MPI_Wait(&reqA, MPI_STATUS_IGNORE);

        }

  

        if (k == i) {

            memcpy(Bkj, Bij, blockSize * sizeof(int));

        } else {

            MPI_Request reqB;

            MPI_Isend(Bij, blockSize, MPI_INT, getRank(k, j), 1, MPI_COMM_WORLD, &reqB);

            MPI_Recv(Bkj, blockSize, MPI_INT, getRank(k, j), 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            MPI_Wait(&reqB, MPI_STATUS_IGNORE);

        }

  

        prod(partialC, Aik, Bkj, subN);

        sum(Cij, Cij, partialC, subN);

    }

}

  

int main(int argc, char *argv[]) {

    int size;

    MPI_Init(&argc, &argv);

    MPI_Comm_size(MPI_COMM_WORLD, &size);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  

    nproc = sqrt(size);

  

    int Aij[N / nproc * N / nproc];

    int Bij[N / nproc * N / nproc];

    int Cij[N / nproc * N / nproc];

  

    getASubmatrix(Aij);

    getBSubmatrix(Bij);

  

    computeCij(Cij, Aij, Bij);

    stampa(Cij);

  

    MPI_Finalize();

    return 0;

}

```

  

---

  

## 5. Sincronizzazione Avanzata e Task Management in Pthread

  

### Barriera Manuale e Somma Parallela in Pthread

- **Codice:** `18_set_25.txt`

- **Traccia:** 18 Settembre 2025

- **Cosa chiede la traccia:** Realizzare una barriera di sincronizzazione tra thread usandone solo `pthread_mutex` e `pthread_cond`.

  

```cpp

// Nota: Il sorgente 18_set_25.txt non è presente nelle fonti del notebook.

// Struttura richiesta dalla traccia:

// - Variabili condivise: pthread_mutex_t mtx, pthread_cond_t cv, int count = 0, int phase = 0

// - Nella barrier(): lock(mtx), incremento count; se count < NUM_THREADS -> while (my_phase == phase) pthread_cond_wait(&cv, &mtx);

//   altrimenti -> count = 0, phase++, pthread_cond_broadcast(&cv); unlock(mtx)

```

  

---

  

### Libreria di Astrazione ("Small MPI" in Pthread)

- **Codice:** `E7_E1_gennaio_24.txt`

- **Traccia:** 16 Gennaio 2024

- **Cosa chiede la traccia:** Ricreare un livello di astrazione per invio e ricezione messaggi tra thread con buffer dedicati.

  

```cpp

// Nota: Il sorgente E7_E1_gennaio_24.txt non è presente nelle fonti del notebook.

// Struttura richiesta dalla traccia:

// - Matrice/array di slot di comunicazione tra thread (mittente, destinatario, tag)

// - Sincronizzazione bloccante su send/recv tramite mutex e condition variables per singolo canale/thread

```
