Questa guida raccoglie **tutti i tipi di automi cellulari presenti nelle tracce del esame scritto**, strutturata per risolvere qualsiasi traccia che richieda l'implementazione di `init()`, `swap()`, `exchBord()`,configurazione del `MPI_Type_vector` e tipo di parallelizzazione

Ogni esercizio sugli automi cellulari all'esame assegna a ciascun processo (rank) una porzione locale di dominio aumentata di celle cuscinetto dette **celle fantasma (ghost cells / halo)**.

### Struttura del codice 
Ci sono almeno due strutture dati, una per la **lettura** (Send) e l'altra per la **scrittura** (Recv).
Generalmente con **una sola** operazione di [[Spiegazione funzioni MPI#`int MPI_Send( ... )`|send]] e di [[Spiegazione funzioni MPI#`int MPI_Recv( ... )`|receive]] per bordo tramite utilizzo dei [[Spiegazione funzioni MPI#`int MPI_Type_vector(int block_count, int block_length, int stride, MPI_Datatype old_datatype, MPI_Datatype* new_datatype)`|TypeVector]]

### Coordinate locali

Se il raggio (R) è ad esempio (R=1) o (R=2) e 
(L) è la dimensione reale (es. `NCOLS/nproc`) allora:

- Indici da `0` a `R - 1`: **Halo Sinistro / Superiore** (dati ricevuti dal vicino).
- Indici da `R` a `R + L - 1`: **Dati Reali Locali** (calcolati da questo processo) 
- Indici da `R + L` a `R + L + R - 1`: **Halo Destro / Inferiore** (dati ricevuti dall'altro vicino).

### Idea di comunicazione in `exchBord()`

1. **Invio simmetrico**, ogni cella ha dei vicini e ne usiamo  alcuni in base al tipo di partizionamento/automa
   Inviamo il dato reale nel halo del vicino e riceviamo il dato reale nel nostro halo sempre dallo stesso vicino.
2. **Comunicazioni non bloccanti**: Usa **sempre** `MPI_Isend` e `MPI_recv` seguite da `MPI_Wait`
3. **Tag distinti**: Assegna sempre tag numerici differenti per direzioni diverse (es. `10` per le comunicazioni verso sinistra e `20` per quelle verso destra).

---
# Configurazione in base al tipo di automa
> [!danger]
> Se le dimensioni del dominio sono a runtime e devi inviare un blocco con `MPI_Type_vector`, usa un **array lineare** con indice calcolato: centralizzato in una macro o funzione (vedi sotto nel dettaglio).
> Se le dimensioni sono costanti, un array multidimensionale (`int m[R][C]`) va bene.  
> Il vincolo è la **contiguità in memoria**, non il numero di dimensioni.

## Tipo 1 - Automa 2D
### Come configure  `MPI_Type_vector`

La firma standard della funzione è:
```
int MPI_Type_vector(int count, int blocklength, int stride, MPI_Datatype oldtype, MPI_Datatype *newtype);
```

I parametri rappresentano esattamente:

1. **`count` (Numero di blocchi)**:
    - Quanti blocchi/segmenti distinti compongono il tipo di dato.
    - **Nelle matrici 2D (colonne/bordi)**: coincide solitamente con il numero di righe (`NROWS` o `r_loc = NROWS/R_PARTITIONS`), perché c'è un blocco da prelevare su ogni riga.
    - **Nelle matrici 2D (righe Alto/Basso)**: coincide con il numero di righe da scambiare (ossia il raggio \(R\)).
    - **Nelle matrici 3D (facce)**: coincide con il numero di righe sul piano verticale (`NROWS`).

2. **`blocklength` (Dimensione di ogni singolo blocco)**:
    - **Se cella = `int` (`MPI_INT`)**: è il numero di elementi contigui per blocco (es. \(R\) colonne per un bordo verticale, oppure `c_loc` elementi contigui per un bordo orizzontale).
    - **Se cella =** **struct** **(`MPI_BYTE`)**: è la dimensione **in byte** di ciascun blocco: $$\text{blocklength} = R \times \text{NUM\_OBJ\_X\_CELL} \times \text{sizeof}(\text{struct})$$[[APSD/Materiale/Tracce esame/Settembre 2026/Traccia_APSD_Settembre.pdf|(es. nella traccia 18 Settembre 26)]]

3. **`stride` (Il passo tra l'inizio di un blocco e il successivo)**:
   La distanza in memoria tra l'inizio di una riga/blocco e l'inizio della successiva.
    - **Se cella = `int` (`MPI_INT`)**: espresso in numero di interi. 
      Coincide con la **larghezza totale allocata** (NCOLS) della riga comprensiva di ghost:
      $$\text{loc\_cols\_padded} = \text{loc\_cols} + 2 \times R = \frac{NCOLS}{nproc} + 2 \times R$$
    - **Se cella = `struct` (`MPI_BYTE`)**: espresso **in byte**. Coincide con la larghezza totale allocata della riga convertita in byte: $\text{stride} = \text{loc\_cols\_padded} \times \text{NUM\_OBJ\_X\_CELL} \times \text{sizeof}(\text{struct})$
      Esempio presente sempre nella [[APSD/Materiale/Tracce esame/Settembre 2026/Traccia_APSD_Settembre.pdf|traccia 18 Settembre 26]]
      
4. **`oldtype` (Tipo base di partenza)**:
    - `MPI_INT` per automi numerici standard.
    - `MPI_BYTE` per automi con strutture personalizzate (`pedestrian`, `ant`).
5. **`newtype` (Puntatore al nuovo tipo derivato)**:
    - L'indirizzo della variabile `MPI_Datatype` in cui memorizzare il tipo creato (es. `&colDT`, `&newDT`), da attivare **sempre** subito dopo con `MPI_Type_commit(newtype)`.
### TIPO 1-A: Automa 2D – Partizionamento 1D (Colonne) – Cella = Intero (`MPI_INT`)

- **Tracce tipiche**: [[APSD/Materiale/Tracce esame/Febbraio 2025/Traccia_APSD_Febbraio.pdf|Febbraio 25]], [[Traccia_APSD_18Novembre.pdf|Novembre 25]].
- **Dominio**: `NROWS` righe e `NCOLS` colonne, diviso in `nproc` strisce verticali.
- **Halo**: Raggio \(R\) a sinistra e a destra (padding totale = \(2R\)).
- **Macro**: `#define v(r, c) ((r) * (NCOLS/nproc + 2*R) + (c))` per il calcolo del indice sul vettore lineare

```c
#define v(r, c) ((r) * (NCOLS/nProc + 2*R) + (c))

int *readM, *writeM;
MPI_Datatype colDT;

void init() {
    int loc_cols_padded = NCOLS / nProc + 2 * R;
    readM = new int[NROWS * loc_cols_padded];
    writeM = new int[NROWS * loc_cols_padded];

    // count = NROWS, blocklength = R, stride = loc_cols_padded
    MPI_Type_vector(NROWS, R, loc_cols_padded, MPI_INT, &colDT);
    MPI_Type_commit(&colDT);
}

void swap() {
    int *tmp = readM;
    readM = writeM;
    writeM = tmp;
}

void exchBord() {
    MPI_Request reqL, reqR;
    MPI_Status statusL, statusR, statusWaitL, statusWaitR;
    int loc_cols = NCOLS / nProc;

    // 1. PRIMA TUTTE LE ISEND NON BLOCCANTI
    // Bordo Reale Sinistro (colonna R) -> inviato a rankLeft
    MPI_Isend(&readM[v(0, R)], 1, colDT, rankLeft, 10, MPI_COMM_WORLD, &reqL);
    // Bordo Reale Destro (colonna loc_cols) -> inviato a rankRight
    MPI_Isend(&readM[v(0, loc_cols)], 1, colDT, rankRight, 20, MPI_COMM_WORLD, &reqR);

    // 2. RICEZIONI BLOCCANTI NELL'HALO (MPI_Recv)
    // Ricevi da rankRight nel tuo Halo Destro
    MPI_Recv(&readM[v(0, loc_cols + R)], 1, colDT, rankRight, 10, MPI_COMM_WORLD, &statusR);
    // Ricevi da rankLeft nel tuo Halo Sinistro
    MPI_Recv(&readM[v(0, 0)], 1, colDT, rankLeft, 20, MPI_COMM_WORLD, &statusL);

    // 3. ATTESA COMPLETAMENTO DELLE ISEND (MPI_Wait singole)
    MPI_Wait(&reqL, &statusWaitL);
    MPI_Wait(&reqR, &statusWaitR);
}
```

---

### TIPO 1-B: Automa 2D – Partizionamento 1D (Colonne) – Cella = Struttura Dinamica (`MPI_BYTE`)

- **Tracce tipiche**: 18 [[APSD/Materiale/Tracce esame/Settembre 2026/Traccia_APSD_Settembre.pdf|Settembre 2026]] (`struct pedestrian`), Giugno (`struct ant`).
- **Dominio**: `NROWS` righe, `NCOLS` colonne divise per `nProc`. Ogni cella ha `NUM_OBJ_X_CELL` oggetti. R = 2 == raggio
- **Macro tipica da traccia (padding 4 = 2 celle halo a sinistra e 2 a destra)**: 
  `#define v(r, c) ((r) * (NCOLS/nProc + 2*R) + (c))` 

```c
#define NUM_OBJ_X_CELL 4
#define NCOLS 8
#define NROWS 4
#define v(r,c) ((r)*(NCOLS/nProc+2*R)+(c))

struct pedestrian{

    int id;
    int dirX;

    int dirY;

    bool moved=false;

    pedestrian(){

        id=0;

    }

};

pedestrian* readM;

pedestrian* writeM;

int nsteps=26;

  

int rank, rankLeft, rankRight;

int nProc;

  

MPI_Datatype newDT;

int idAnt=1;
pedestrian getPedestrian(int row, int col, int objIndex){

    return readM[v(row,col)*NUM_OBJ_X_CELL+objIndex];

}

  

void putPedestrian(int row, int col, int objIndex, pedestrian a){

    writeM[v(row,col)*NUM_OBJ_X_CELL+objIndex]=a;

}
void swap(){

    pedestrian * p=readM;

    readM=writeM;

    writeM=p;

}
inline void exchBord(){

    MPI_Request requestL,requestR;

    MPI_Status statusL,statusR,statusSendL,statusSendR;

  

    MPI_Isend((unsigned char*)(&readM[v(0,NCOLS/nProc)*NUM_OBJ_X_CELL]), 1, newDT, rankRight, 17, MPI_COMM_WORLD, &requestR);

    MPI_Isend((unsigned char*)(&readM[v(0,2)*NUM_OBJ_X_CELL]), 1, newDT, rankLeft, 20, MPI_COMM_WORLD, &requestL);

  

    MPI_Recv((unsigned char*)(&readM[v(0,0)*NUM_OBJ_X_CELL]), 1, newDT, rankLeft, 17, MPI_COMM_WORLD, &statusL);

    MPI_Recv((unsigned char*)(&readM[v(0,NCOLS/nProc+2)*NUM_OBJ_X_CELL]), 1, newDT, rankRight, 20, MPI_COMM_WORLD, &statusR);

    MPI_Wait(&requestR,&statusSendR);

    MPI_Wait(&requestL,&statusSendL);

}
int main(int argc, char* argv[])

{

    MPI_Init(&argc, &argv);

    MPI_Comm_size(MPI_COMM_WORLD, &nProc);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    rankLeft = (rank - 1 + nProc) % nProc;

    rankRight = (rank + 1) % nProc;
//------------------------
    readM = new pedestrian[NROWS*(NCOLS/nProc+2*R)*NUM_OBJ_X_CELL];
    writeM = new pedestrian[NROWS*(NCOLS/nProc+2*R)*NUM_OBJ_X_CELL];
  
    MPI_Type_vector(NROWS, NUM_OBJ_X_CELL*sizeof(pedestrian), (NCOLS/nProc+4)*NUM_OBJ_X_CELL*sizeof(pedestrian), MPI_BYTE, &newDT);

    MPI_Type_commit(&newDT);
//--------
    init();

    for (int s = 0; s < nsteps; s++)

    {

        exchBord();

        transFunc(s);

        swap();

    }

    MPI_Finalize();

    return 0;

}
```

---

## TIPO 2: Automa 2D – Partizionamento 2D (Righe e Colonne)

- **Tracce tipiche**:[[Traccia_APSD_Gennaio.pdf|Gennaio 26]], Luglio, Gennaio Soluzione.
- **Dominio**: Diviso sia su Y (`R_PARTITIONS`) che su X (`C_PARTITIONS`).
- **Vicinato**: Von Neumann di raggio \(R\) (Up, Down, Left, Right) o Moore di raggio \(R\) (con aggiunta dei 4 angoli diagonali).
- **Macro**: `#define v(r, c) ((r) * (c_loc + 2*R) + (c))`
### Immagine d'esempio
![[image-13.png|R=1]]
### Codice
```c
#define v(r, c) ((r) * (c_loc + 2*R) + (c))
void exchBord() {
    MPI_Request reqU, reqD, reqL, reqR;
    MPI_Status statusU, statusD, statusL, statusR, stW;
    int r_loc = NROWS / R_PARTITIONS;
    int c_loc = NCOLS / C_PARTITIONS;

    // --- ISEND ---
    // INVIA ALTO (verso rankUp) - TAG 1
    MPI_Isend(&readM[v(R, R)], 1, UpDownDataType, rankUp, 1, MPI_COMM_WORLD, &reqU);

    // INVIA BASSO (verso rankDown) - TAG 2
    MPI_Isend(&readM[v(r_loc, R)], 1, UpDownDataType, rankDown, 2, MPI_COMM_WORLD, &reqD);

    // INVIA SINISTRA (verso rankLeft) - TAG 3
    MPI_Isend(&readM[v(R, R)], 1, LeftRightDataType, rankLeft, 3, MPI_COMM_WORLD, &reqL);

    // INVIA DESTRA (verso rankRight) - TAG 4
    MPI_Isend(&readM[v(R, c_loc)], 1, LeftRightDataType, rankRight, 4, MPI_COMM_WORLD, &reqR);

    // --- RECV ---
    // RICEVI IN HALO BASSO (da rankDown) - TAG 1
    MPI_Recv(&readM[v(r_loc + R, R)], 1, UpDownDataType, rankDown, 1, MPI_COMM_WORLD, &statusD);

    // RICEVI IN HALO ALTO (da rankUp) - TAG 2
    MPI_Recv(&readM[v(0, R)], 1, UpDownDataType, rankUp, 2, MPI_COMM_WORLD, &statusU);

    // RICEVI IN HALO DESTRO (da rankRight) - TAG 3
    MPI_Recv(&readM[v(R, c_loc + R)], 1, LeftRightDataType, rankRight, 3, MPI_COMM_WORLD, &statusR);

    // RICEVI IN HALO SINISTRO (da rankLeft) - TAG 4
    MPI_Recv(&readM[v(R, 0)], 1, LeftRightDataType, rankLeft, 4, MPI_COMM_WORLD, &statusL);

    // --- WAIT ---
    MPI_Wait(&reqU, &stW);
    MPI_Wait(&reqD, &stW);
    MPI_Wait(&reqL, &stW);
    MPI_Wait(&reqR, &stW);
}

void exchDiagBord() {
    MPI_Request reqTL, reqTR, reqBL, reqBR;
    MPI_Status st1, st2, st3, st4, stW;
    int r_loc = NROWS / R_PARTITIONS;
    int c_loc = NCOLS / C_PARTITIONS;

    // --- ISEND ---
    // INVIA ALTO-SX (verso rankUpLeft) - TAG 5
    MPI_Isend(&readM[v(R, R)], 1, diagDT, rankUpLeft, 5, MPI_COMM_WORLD, &reqTL);

    // INVIA ALTO-DX (verso rankUpRight) - TAG 6
    MPI_Isend(&readM[v(R, c_loc)], 1, diagDT, rankUpRight, 6, MPI_COMM_WORLD, &reqTR);

    // INVIA BASSO-SX (verso rankDownLeft) - TAG 7
    MPI_Isend(&readM[v(r_loc, R)], 1, diagDT, rankDownLeft, 7, MPI_COMM_WORLD, &reqBL);

    // INVIA BASSO-DX (verso rankDownRight) - TAG 8
    MPI_Isend(&readM[v(r_loc, c_loc)], 1, diagDT, rankDownRight, 8, MPI_COMM_WORLD, &reqBR);

    // --- RECV ---
    // RICEVI IN HALO BASSO-DX (da rankDownRight) - TAG 5
    MPI_Recv(&readM[v(r_loc + R, c_loc + R)], 1, diagDT, rankDownRight, 5, MPI_COMM_WORLD, &st1);

    // RICEVI IN HALO BASSO-SX (da rankDownLeft) - TAG 6
    MPI_Recv(&readM[v(r_loc + R, 0)], 1, diagDT, rankDownLeft, 6, MPI_COMM_WORLD, &st2);

    // RICEVI IN HALO ALTO-DX (da rankUpRight) - TAG 7
    MPI_Recv(&readM[v(0, c_loc + R)], 1, diagDT, rankUpRight, 7, MPI_COMM_WORLD, &st3);

    // RICEVI IN HALO ALTO-SX (da rankUpLeft) - TAG 8
    MPI_Recv(&readM[v(0, 0)], 1, diagDT, rankUpLeft, 8, MPI_COMM_WORLD, &st4);

    // --- WAIT ---
    MPI_Wait(&reqTL, &stW);
    MPI_Wait(&reqTR, &stW);
    MPI_Wait(&reqBL, &stW);
    MPI_Wait(&reqBR, &stW);
}

void createDiagonalTypeVector()

{
    MPI_Type_vector(radious, radious, N / numPartition + 2 * radious, MPI_INT, &diagDT);
    MPI_Type_commit(&diagDT);
}

int main(int argc, char* argv[])

{

    int nProc;

    MPI_Init(&argc, &argv);

    MPI_Comm_size(MPI_COMM_WORLD, &nProc);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    numPartition = sqrt(nProc);

    readM = new int[(N / numPartition + 2 * radious) * (N / numPartition + 2 * radious)];

    writeM = new int[(N / numPartition + 2 * radious) * (N / numPartition + 2 * radious)];

    computeNeighbors(rankLeft, rankRight, rankUp, rankDown, rankUpLeft, rankUpRight, rankDownLeft, rankDownRight);ù
    

    MPI_Type_vector(N / numPartition, radious, N / numPartition + 2 * radious, MPI_INT, &colDT);
    MPI_Type_commit(&colDT);

    MPI_Type_vector(radious, N / numPartition, N / numPartition + 2 * radious, MPI_INT, &rowDT);
    MPI_Type_commit(&rowDT);

    createDiagonalTypeVector();

    init();

    for (int s = 0; s < nsteps; s++)

    {

        exchBord();

        transFunc();

        swap();

    }

    delete[] writeM;

    delete[] readM;

    MPI_Finalize();

    return 0;

}
```

---

## TIPO 3: Automa Cellulare 3D (Volumetrico)

- **Traccia tipica**: [[APSD/Materiale/Tracce esame/Settembre 2023/Traccia_APSD_Settembre.pdf|Settembre 23]].
- **Dominio**: `NROWS x NCOLS x NZ` partizionato su X (`NCOLS/nProc`).
- **Cosa si scambia**: Una faccia 2D di dimensione `NROWS x NZ`.
- **Macro**: `#define v(r, c, z) ((r) * (NCOLS/nProc + 2) * NZ + (c) * NZ + (z))`

![[image-15.png]]

```c
#define v(r, c, z) ((r) * (NCOLS/nProc + 2) * NZ + (c) * NZ + (z))

int *readM, *writeM;
MPI_Datatype faceDT;

void init() {
    // count = NROWS, blocklength = NZ, stride = passo riga tridimensionale
    MPI_Type_vector(NROWS, NZ, (NCOLS/nProc + 2) * NZ, MPI_INT, &faceDT);
    MPI_Type_commit(&faceDT);
}

void swap() {
    int *tmp = readM;
    readM = writeM;
    writeM = tmp;
}

void exchBord() {
    MPI_Request reqL, reqR;
    MPI_Status statusL, statusR, stW;
    int loc_cols = NCOLS / nProc;

    // 1. ISEND PER LE DUE FACCE
    // Faccia Reale Sinistra (colonna c=1) -> rankLeft
    MPI_Isend(&readM[v(0, 1, 0)], 1, faceDT, rankLeft, 100, MPI_COMM_WORLD, &reqL);
    // Faccia Reale Destra (colonna c=loc_cols) -> rankRight
    MPI_Isend(&readM[v(0, loc_cols, 0)], 1, faceDT, rankRight, 200, MPI_COMM_WORLD, &reqR);

    // 2. RECV BLOCCANTI NELL'HALO
    // Halo Destro (colonna loc_cols + 1) riceve da rankRight
    MPI_Recv(&readM[v(0, loc_cols + 1, 0)], 1, faceDT, rankRight, 100, MPI_COMM_WORLD, &statusR);
    // Halo Sinistro (colonna c=0) riceve da rankLeft
    MPI_Recv(&readM[v(0, 0, 0)], 1, faceDT, rankLeft, 200, MPI_COMM_WORLD, &statusL);

    // 3. WAIT SINGOLE
    MPI_Wait(&reqL, &stW);
    MPI_Wait(&reqR, &stW);
}
```
