#notebooklm
# Simulazione Test Preliminare APSD - Traccia 3

**1. (5 punti) Sia un sistema parallelo con tempo seriale $T_s = n^3$ e overhead totale $T_o = p^3 \log p$. Se si desidera mantenere un'efficienza costante $E = 0.75$, qual è la relazione di isoefficienza corretta tra la dimensione dell'input $n$ e il numero di processori $p$?**

- [x] a. $n = p \sqrt[3]{\log p}$
- [ ] b. $n = p^3 \log p$
- [ ] c. $n = p \log p$
- [ ] d. $n^3 = p^3 \log p$

**2. (5 punti) In una rete Omega $16 \times 16$ (4 stadi), un messaggio deve essere instradato dal nodo sorgente 5 (0101) al nodo destinazione 10 (1010). Qual è l'impostazione corretta degli switch nei quattro stadi (dove 0 = pass-through, 1 = crossover) incontrati lungo il percorso, basandosi sull'algoritmo di routing della destinazione?**

- [ ] a. 0 - 1 - 0 - 1
- [x] b. 1 - 0 - 1 - 0
- [ ] c. 0 - 0 - 1 - 1
- [ ] d. 1 - 1 - 0 - 0

**3. (5 punti) Si consideri il seguente codice OpenMP, eseguito da 2 thread su core distinti, in cui ciascun thread accumula ripetutamente in un elemento adiacente di un array condiviso:**

```c
double counters[2]; // ogni double occupa 8 byte, linea di cache 64 byte
#pragma omp parallel num_threads(2)
{
    int id = omp_get_thread_num();
    for (int i = 0; i < 1000000; i++)
        counters[id] += 1.0;
}
```

**Su un'architettura multi-core con protocollo di coerenza a invalidazione, quale fenomeno degrada maggiormente le prestazioni di questo codice?**

- [ ] a. Deadlock tra le cache L1 dei due core.
- [ ] b. Falsa condivisione (False Sharing), poiché `counters[0]` e `counters[1]` risiedono nella stessa linea di cache.
- [ ] c. Race condition sul valore di `counters[id]`, poiché ogni thread scrive sul proprio elemento.
- [ ] d. Nessun problema, poiché ogni thread scrive su un indice diverso dell'array.

**4. (7 punti) Data una matrice quadrata $N \times N$ (con $N$ pari), si desidera inviare tramite una sola operazione MPI tutte le righe dispari nella loro interezza (l'intera riga, non solo una colonna). Qual è la configurazione corretta di `MPI_Type_vector` sapendo che il buffer di invio punta all'elemento `&mat[1][0]`?**

- [x] a. `MPI_Type_vector(N/2, N, 2*N, MPI_INT, &newtype);`
- [ ] b. `MPI_Type_vector(N, N/2, N, MPI_INT, &newtype);`
- [ ] c. `MPI_Type_vector(N/2, N, N, MPI_INT, &newtype);`
- [ ] d. `MPI_Type_vector(2*N, N, N/2, MPI_INT, &newtype);`

**5. (8 punti) Si consideri il seguente programma POSIX eseguito su un'architettura quad-core (4 core), in cui vengono creati 6 thread in un primo ciclo, e successivamente attesi tutti con `pthread_join` in un secondo ciclo separato:**

```c
void* worker(void* arg) {
    sleep(2);                // Fase di calcolo indipendente (non consuma CPU)
    pthread_mutex_lock(&m);
    sleep(1);                // Sezione critica
    pthread_mutex_unlock(&m);
    return NULL;
}
// Nel main: 6 thread creati in un ciclo, poi 6 join in un ciclo successivo
```

**La durata approssimativa dell'esecuzione sarà:**

- [ ] a. Poco più di 2 secondi
- [ ] b. Poco più di 6 secondi
- [x] c. Poco più di 8 secondi
- [ ] d. Poco più di 12 secondi

---
## Risposte Corrette e Spiegazioni

1. **Risposta Corretta: a. $n = p \sqrt[3]{\log p}$**
    
    - **Spiegazione:** La formula di isoefficienza è $W = K \cdot T_o$, con $W = T_s = n^3$. Quindi $n^3 = K (p^3 \log p)$. Estraendo la radice cubica: $n = \sqrt[3]{K} \cdot p \cdot \sqrt[3]{\log p}$. La risposta **d** è un trabocchetto perché lascia l'equazione senza isolare $n$.
2. **Risposta Corretta: b. 1 - 0 - 1 - 0**
    
    - **Spiegazione:** Nel routing della rete Omega, ogni bit della destinazione determina lo stato di uno switch: bit = 1 → crossover, bit = 0 → pass-through. Per la destinazione 10 (1010), i bit letti in sequenza sono 1, 0, 1, 0, quindi la sequenza degli switch è crossover-pass-crossover-pass.
3. **Risposta Corretta: b. Falsa condivisione (False Sharing)**
    
    - **Spiegazione:** Anche se i due thread scrivono su indici distinti e non ci sono race condition sui dati logici, `counters[0]` e `counters[1]` sono contigui in memoria e finiscono nella stessa linea di cache da 64 byte. Ogni scrittura di un thread invalida la copia della linea nell'altro core, costringendo continui trasferimenti della linea tra le cache e degradando drasticamente le prestazioni.
4. **Risposta Corretta: a. `MPI_Type_vector(N/2, N, 2*N, MPI_INT, &newtype);`**
    
    - **Spiegazione:** Le righe dispari sono $N/2$ blocchi (block_count). Ogni blocco è una riga intera, quindi $N$ elementi contigui (block_length). Per saltare dall'inizio di una riga dispari all'inizio della riga dispari successiva bisogna avanzare di due righe, quindi lo stride è $2N$. La risposta **c** è sbagliata perché uno stride pari a $N$ selezionerebbe tutte le righe, non solo quelle dispari.
5. **Risposta Corretta: c. Poco più di 8 secondi**
    
    - **Spiegazione:** La `sleep()` blocca il thread ma non consuma CPU, quindi tutti e 6 i thread possono restare "addormentati" contemporaneamente indipendentemente dal numero di core: la prima fase dura quindi circa 2 secondi per tutti. Successivamente, i 6 thread competono per il mutex ed entrano nella sezione critica uno alla volta, ciascuno per 1 secondo: $6 \times 1s = 6s$. Il tempo totale è quindi $2s + 6s = 8s$. Poiché la `pthread_join` è in un ciclo separato dopo tutte le `pthread_create`, i thread partono tutti in parallelo e non vengono serializzati nella fase di creazione.