# Simulazione Test Preliminare APSD - Traccia Avanzata

**1. (5 punti) Sia un sistema parallelo con tempo seriale $T_s = n^2$ (dove $n$ è la dimensione dell'input) e overhead totale $T_o = p^2 \log p$. Se si desidera mantenere un'efficienza costante $E = 0.5$, qual è la relazione di isoefficienza corretta tra la dimensione dell'input $n$ e il numero di processori $p$?**

- [x] a. $n = p \sqrt{\log p}$
- [ ] b. $n = p^2 \log p$
- [ ] c. $n = p \log p$
- [ ] d. $n^2 = p^2 \log p$

**2. (5 punti) In una rete Omega $16 \times 16$ (4 stadi), un messaggio deve essere instradato dal nodo sorgente 2 (0010) al nodo destinazione 13 (1101). Qual è l'impostazione corretta degli switch nei quattro stadi (dove 0 = pass-through, 1 = crossover) incontrati lungo il percorso, basandosi sull'algoritmo di routing della destinazione?**

- [ ] a. 0 - 0 - 1 - 0
- [ ] b. 1 - 1 - 0 - 1
- [x] c. 1 - 0 - 1 - 1
- [ ] d. 0 - 1 - 0 - 1

**3. (5 punti) Si consideri un'architettura multi-core che utilizza un protocollo di coerenza della cache di tipo "Snoopy" con politica di invalidazione (Invalidate Protocol). Due thread, $T_0$ e $T_1$, eseguono su core diversi e accedono alla stessa linea di cache che contiene le variabili distinte `x` e `y`. Se $T_0$ scrive ripetutamente su `x` mentre $T_1$ legge ripetutamente `y`, quale stato assumerà la linea nella cache del core di $T_1$ dopo la prima scrittura di $T_0$?**

- [ ] a. Shared (S), perché le variabili `x` e `y` sono diverse.
- [ ] b. Invalid (I), costringendo il core di $T_1$ a ricaricare l'intera linea dalla memoria principale o dalla cache di $T_0$.
- [ ] c. Dirty (D), perché la linea è stata modificata da un altro core nel sistema.
- [ ] d. Exclusive (E), poiché $T_1$ è l'unico thread che sta leggendo la variabile `y`.

**4. (7 punti) Data una matrice quadrata $N \times N$, si desidera inviare tramite una sola operazione MPI tutti gli elementi che non appartengono né alla prima riga, né all'ultima riga, né alla prima colonna, né all'ultima colonna (ovvero la sottomatrice interna $(N-2) \times (N-2)$). Qual è la configurazione corretta di `MPI_Type_vector` sapendo che il buffer di invio punta all'elemento `&mat`?**

- [ ] a. `MPI_Type_vector(N-2, N-2, N, MPI_INT, &newtype);`
- [ ] b. `MPI_Type_vector(N, N-2, N-2, MPI_INT, &newtype);`
- [ ] c. `MPI_Type_vector(N-2, 1, N-2, MPI_INT, &newtype);`
- [ ] d. `MPI_Type_vector(N-2, N-2, N-2, MPI_INT, &newtype);`

**5. (8 punti) Analizzare il seguente frammento di codice POSIX eseguito su un sistema con 8 core:**

```
for(int i=0; i<4; i++) {
    pthread_create(&th[i], NULL, &worker, NULL);
    pthread_join(th[i], NULL); // Join all'interno del ciclo di creazione
}
// Dove la funzione worker è definita come:
void* worker(void* arg) {
    sleep(2);
    return NULL;
}
```

**La durata approssimativa dell'esecuzione sarà:**

- [ ] a. Poco più di 2 secondi, poiché i thread corrono in parallelo sugli 8 core.
- [ ] b. Poco più di 4 secondi, a causa dell'overhead di creazione dei thread.
- [ ] c. Poco più di 8 secondi, poiché la `join` nel ciclo serializza l'esecuzione dei thread.
- [ ] d. Poco più di 16 secondi, includendo i tempi di context switch del sistema operativo.

### Risposte Corrette e Spiegazioni:

1. **Risposta Corretta: a. $n = p \sqrt{\log p}$**
    
    - **Spiegazione:** La formula di isoefficienza è $W = K \cdot T_o$. In questo caso $W = T_s = n^2$. Quindi $n^2 = K(p^2 \log p)$. Estraendo la radice quadrata da entrambi i lati per isolare $n$, otteniamo $n = \sqrt{K} \cdot p \sqrt{\log p}$. La risposta **b** è un trabocchetto comune perché confonde $W$ (lavoro) con $n$ (dimensione input).
2. **Risposta Corretta: b. 1 - 1 - 0 - 1**
    
    - **Spiegazione:** Nelle reti Omega, il percorso è determinato dai bit della destinazione (1101). Ogni bit della destinazione controlla uno stadio: se il bit è 0 lo switch va in _pass-through_, se è 1 va in _crossover_. Per la destinazione 13 (1101), la sequenza degli switch deve essere 1, 1, 0, 1.
3. **Risposta Corretta: b. Invalid (I)**
    
    - **Spiegazione:** Nei protocolli Snoopy basati su invalidazione, se un core scrive su una linea di cache, tutte le altre copie di quella linea (l'intero blocco di 64 byte, non la singola variabile) vengono invalidate. Anche se $T_1$ legge una variabile diversa (`y`), se questa si trova nella stessa linea di `x`, subirà l'effetto del _False Sharing_ e la sua cache passerà allo stato Invalid.
4. **Risposta Corretta: a. `MPI_Type_vector(N-2, N-2, N, MPI_INT, &newtype);`**
    
    - **Spiegazione:** Dobbiamo inviare $N-2$ righe (blocchi). Ogni blocco contiene $N-2$ elementi contigui (le colonne interne). Lo `stride` deve essere $N$ per saltare dall'inizio di una riga all'inizio della riga successiva nella matrice originale. La risposta **d** è sbagliata perché uno `stride` pari alla `blocklength` non permetterebbe di saltare i bordi laterali della matrice.
5. **Risposta Corretta: c. Poco più di 8 secondi**
    
    - **Spiegazione:** Questo è un classico errore di programmazione. Inserendo la `pthread_join` immediatamente dopo la `pthread_create` all'interno dello stesso ciclo, il thread principale si blocca e attende la fine del thread $i$ prima di creare il thread $i+1$. Di conseguenza, i 4 thread vengono eseguiti uno dopo l'altro in modo seriale. Ogni thread dura 2 secondi, quindi $2s \times 4 = 8s$. Se le `join` fossero state in un secondo ciclo separato, la durata sarebbe stata di poco più di 2 secondi.