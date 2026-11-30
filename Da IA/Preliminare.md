#notebooklm
**1. (5 punti) Nel contesto della valutazione delle performance, se un sistema parallelo presenta un overhead totale $T_o$ che cresce in modo sub-lineare rispetto alla dimensione del problema $W$, quale delle seguenti affermazioni è corretta secondo i grafici di isoefficienza?**

- [ ] a. L'efficienza diminuirà sempre all'aumentare della dimensione del problema.
- [x] b. È possibile mantenere l'efficienza costante aumentando contemporaneamente $p$ e $W$.
- [ ] c. Il sistema non è scalabile perché l'overhead non può essere eliminato.
- [ ] d. La frazione seriale $f$ deve essere pari a zero affinché il sistema sia ottimale in termini di costi.

**2. (5 punti) In una rete di interconnessione multistadio Omega con $p=8$ ingressi, si consideri lo stadio di _perfect shuffle_ (left rotation). Se un messaggio entra dall'ingresso con indirizzo binario 011 (nodo 3), verso quale nodo di uscita sarà instradato prima di incontrare lo switch 2x2?**

- [ ] a. 011 (3)
- [ ] b. 101 (5)
- [x] c. 110 (6)
- [ ] d. 001 (1)

**3. (5 punti) Analizzando il seguente codice POSIX in cui due thread accedono a variabili diverse contenute nella stessa struttura:**

```
struct data {
    int x; // Indirizzo base
    int y; // Indirizzo base + 4 byte
} shared_data;
// Thread 0 incrementa x, Thread 1 incrementa y simultaneamente.
```

**Su un'architettura multi-core moderna con linee di cache da 64 byte, questo scenario causa:**

- [ ] a. Un deadlock inevitabile tra le cache L1 dei due core.
- [ ] b. Un errore di segmentazione dovuto all'accesso simultaneo.
- [x] c. Falsa condivisione (False Sharing), riducendo drasticamente le prestazioni.
- [ ] d. Nessun problema, poiché le variabili $x$ e $y$ hanno nomi diversi.

**4. (7 punti) Si desidera scambiare le celle di una "matrice a scacchiera" $N \times N$ tramite MPI. Nello specifico, si vogliono inviare solo gli elementi delle righe pari che si trovano in colonne dispari. Qual è la configurazione corretta di `MPI_Type_vector`?**

- [ ] a. `MPI_Type_vector(N/2, N/2, 2*N, MPI_INT, &newtype);`
- [ ] b. `MPI_Type_vector(N/2, 1, 2, MPI_INT, &newtype);`
- [x] c. `MPI_Type_vector(N/2, 1, 2*N, MPI_INT, &newtype);`
- [ ] d. `MPI_Type_vector(N, N, N, MPI_INT, &newtype);`

**5. (8 punti) Si consideri il seguente programma POSIX eseguito su un'architettura quad-core:**

```
void* worker(void* arg) {
    sleep(3);                // Fase di calcolo indipendente
    pthread_mutex_lock(&m);
    sleep(2);                // Sezione critica
    pthread_mutex_unlock(&m);
    return NULL;
}
// Nel main vengono creati 4 thread e successivamente attesi con join.
```

**La durata complessiva del programma sarà all'incirca di:**

- [ ] a. Poco più di 5 secondi
- [ ] b. Poco più di 8 secondi
- [x] c. Poco più di 11 secondi
- [ ] d. Poco più di 20 secondi

---

### **Guida alla risoluzione (basata sulle fonti):**

- **Domanda 1:** Secondo la teoria della scalabilità, in un sistema scalabile l'efficienza può essere mantenuta costante se si aumenta la dimensione del lavoro $W$ all'aumentare dei processori $p$.
- **Domanda 2:** La rete Omega utilizza una rotazione a sinistra (_left rotation_) dei bit dell'indirizzo. Per $p=8$ (3 bit), l'indirizzo 011 ruotato a sinistra diventa 110 (nodo 6).
- **Domanda 3:** Se due variabili indipendenti risiedono nella stessa linea di cache (solitamente 64 byte), i core devono scambiarsi continuamente la linea per mantenere la coerenza, causando _False Sharing_.
- **Domanda 4:** Per le righe pari (N/2 blocchi), in colonne dispari (1 elemento per blocco), saltando una riga intera e un elemento della riga successiva, lo stride tra l'inizio di un blocco e il successivo deve coprire due righe ($2 \times N$).
- **Domanda 5:** I 4 thread eseguono la prima `sleep(3)` in parallelo (essendo su 4 core). Successivamente, entrano nel mutex uno alla volta. La sezione critica dura 2 secondi per ogni thread. Totale: $3s + (4 \times 2s) = 11s$.