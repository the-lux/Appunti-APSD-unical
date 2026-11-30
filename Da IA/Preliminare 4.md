# Simulazione Test Preliminare APSD - Traccia 3

**1. (5 punti) Si consideri un sistema parallelo con tempo seriale (lavoro totale) $W = T_s = n^3$ e overhead totale $T_o = p^{1.5}$ (indipendente da $n$). Volendo mantenere costante l'efficienza al variare di $p$, quale relazione di isoefficienza lega correttamente $n$ a $p$?**

- [ ] a. $n = p$
- [ ] b. $n = p^{2/3}$
- [x] c. $n = \sqrt{p}$
- [ ] d. $n = p^{3/2}$

**2. (5 punti) In una rete Omega $8 \times 8$ (3 stadi), un messaggio deve essere instradato dal nodo sorgente 5 (101) al nodo destinazione 2 (010). Qual è l'impostazione corretta degli switch nei tre stadi (0 = pass-through, 1 = crossover), basandosi sui bit della destinazione?**

- [x] a. 0 - 1 - 0
- [ ] b. 1 - 0 - 1
- [ ] c. 0 - 0 - 1
- [ ] d. 1 - 1 - 0

**3. (5 punti) Si consideri un protocollo di coerenza della cache basato su aggiornamento (update protocol), invece che su invalidazione. Due core, $T_0$ e $T_1$, condividono una linea di cache contenente la variabile `x`. $T_0$ scrive ripetutamente su `x` all'interno di un ciclo stretto, mentre $T_1$ ha letto `x` una sola volta all'inizio e non la utilizzerà mai più. Qual è la principale conseguenza negativa di questo scenario con un protocollo update?**

- [ ] a. Nessuna, il protocollo update è sempre più efficiente dell'invalidazione indipendentemente dal pattern di accesso.
- [x] b. Ogni scrittura di $T_0$ genera un aggiornamento broadcast verso la cache di $T_1$, anche se quest'ultimo non necessita più del dato, generando overhead inutile.
- [ ] c. Il protocollo update elimina automaticamente il problema del false sharing per qualunque pattern di accesso.
- [ ] d. La linea di cache di $T_1$ passa immediatamente allo stato Dirty ad ogni scrittura di $T_0$, obbligando una scrittura in memoria principale.

**4. (7 punti) Data una matrice quadrata $N \times N$ (con $N$ pari) memorizzata per righe, si desidera inviare con una sola operazione MPI tutte le righe di indice dispari (1ª, 3ª, 5ª, ...), ciascuna presa per intero. Qual è la configurazione corretta di `MPI_Type_vector`, sapendo che il buffer di invio punta all'elemento `&mat[1][0]`?**

- [x] a. `MPI_Type_vector(N/2, N, 2*N, MPI_INT, &newtype);`
- [ ] b. `MPI_Type_vector(N/2, N, N, MPI_INT, &newtype);`
- [ ] c. `MPI_Type_vector(N, N/2, 2*N, MPI_INT, &newtype);`
- [ ] d. `MPI_Type_vector(2*N, N, N/2, MPI_INT, &newtype);`

**5. (8 punti) Analizzare il seguente frammento di codice POSIX eseguito su un sistema con almeno 6 core disponibili:**

```c
pthread_barrier_t barrier;
pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;

void* worker(void* arg) {
    sleep(1);                       // Fase di calcolo indipendente
    pthread_barrier_wait(&barrier); // Sincronizzazione di tutti i thread
    pthread_mutex_lock(&m);
    sleep(1);                       // Sezione critica
    pthread_mutex_unlock(&m);
    return NULL;
}

int main() {
    pthread_t th[6];
    pthread_barrier_init(&barrier, NULL, 6);
    for (int i = 0; i < 6; i++)
        pthread_create(&th[i], NULL, &worker, NULL);
    for (int i = 0; i < 6; i++)
        pthread_join(th[i], NULL);
}
```

**La durata approssimativa dell'esecuzione sarà:**

- [ ] a. Poco più di 1 secondo, poiché tutti i thread corrono interamente in parallelo.
- [ ] b. Poco più di 6 secondi, a causa della sola attesa alla barriera.
- [x] c. Poco più di 7 secondi: 1 secondo di lavoro indipendente in parallelo, seguito da 6 secondi di sezione critica serializzata dal mutex.
- [ ] d. Poco più di 12 secondi, poiché sia la fase iniziale che la sezione critica vengono serializzate.

---

### Risposte Corrette e Spiegazioni

1. **Risposta Corretta: c. $n = \sqrt{p}$**
    
    - **Spiegazione:** La funzione di isoefficienza è $W = K \cdot T_o$. Qui $W = n^3$ e $T_o = p^{1.5}$, quindi $n^3 = K \cdot p^{1.5}$. Estraendo la radice cubica: $n = K^{1/3} \cdot p^{0.5} = K^{1/3}\sqrt{p}$. Le opzioni **a**, **b** e **d** sono trabocchetti che confondono l'esponente di $T_o$ con quello corretto per $n$ (in particolare la **d** riporta l'esponente di $p$ in $T_o$ senza applicare la radice cubica).
2. **Risposta Corretta: a. 0 - 1 - 0**
    
    - **Spiegazione:** Nelle reti Omega il routing è determinato bit a bit dalla destinazione: bit = 0 → pass-through, bit = 1 → crossover. La destinazione è 2 = 010, quindi la sequenza degli switch (dal bit più significativo al meno significativo) è 0, 1, 0. Il nodo sorgente non influisce sul routing, solo sulla scelta dello switch di partenza.
3. **Risposta Corretta: b.**
    
    - **Spiegazione:** Con un protocollo update, ogni scrittura genera un aggiornamento inviato a tutte le altre copie della linea, indipendentemente dal fatto che vengano ancora lette. Se $T_1$ non rilegge più `x`, questi aggiornamenti sono puro overhead di banda e di traffico sul bus/rete di interconnessione — esattamente lo scenario in cui il protocollo ad invalidazione sarebbe preferibile. Le opzioni **a** e **c** sono false generalizzazioni, mentre la **d** descrive un comportamento tipico dei protocolli ad invalidazione, non di quelli ad aggiornamento.
4. **Risposta Corretta: a. `MPI_Type_vector(N/2, N, 2*N, MPI_INT, &newtype);`**
    
    - **Spiegazione:** Le righe dispari da inviare sono $N/2$ (block_count). Ogni riga è completamente contigua in memoria e ha $N$ elementi (block_length = N). Per passare dall'inizio di una riga dispari all'inizio della riga dispari successiva bisogna saltare due righe intere, quindi lo stride è $2N$. La risposta **b** avrebbe stride pari alla lunghezza del blocco, il che produrrebbe righe contigue consecutive (tutte le righe, non solo le dispari); la **c** e la **d** invertono o alterano i parametri in modo incoerente con la struttura richiesta.
5. **Risposta Corretta: c. Poco più di 7 secondi**
    
    - **Spiegazione:** Avendo almeno 6 core disponibili, tutti i 6 thread eseguono la `sleep(1)` iniziale in parallelo (≈1s totale). La `pthread_barrier_wait` sincronizza tutti i thread nello stesso istante, senza introdurre ritardo aggiuntivo significativo. Dopo la barriera, però, l'accesso alla sezione critica protetta dal mutex è serializzato: ogni thread esegue la propria `sleep(1)` uno alla volta, quindi $6 \times 1s = 6s$. Il totale è quindi $1s + 6s \approx 7s$. La **d** sarebbe corretta solo se anche la prima fase fosse serializzata (es. se la `pthread_join` fosse chiamata dentro il ciclo di creazione).