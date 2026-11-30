# MPI – Riferimento Rapido

## Setup

| Funzione | Scopo | Note |
|---|---|---|
| MPI_Init(&argc, &argv) | Avvia l'ambiente MPI | Prima chiamata MPI obbligatoria |
| MPI_Comm_size(comm, &size) | size = numero totale di processi | |
| MPI_Comm_rank(comm, &rank) | rank = ID del processo corrente (da 0) | |
| MPI_Finalize() | Chiude l'ambiente MPI | Nessuna MPI dopo questa |

---

## Send/Recv bloccanti

MPI_Send(buf, count, datatype, dest, tag, comm)
MPI_Recv(buf, count, datatype, source, tag, comm, &status)

count = numero di **elementi**, non di byte
tag = intero arbitrario per distinguere messaggi; lato Recv si può usare MPI_ANY_TAG / MPI_ANY_SOURCE
status (solo Recv) = struct con info sul messaggio ricevuto (mittente reale, tag, ecc.)

MPI_Get_count(&status, datatype, &count) → il numero effettivo di elementi di un certo tipo ricevuti in un messaggio.

---

## Send/Recv non bloccanti

MPI_Isend(buf, count, datatype, dest, tag, comm, &request)
MPI_Irecv(buf, count, datatype, source, tag, comm, &request)

Ritornano **subito** — comunicazione avviene in background.
request = handle per monitorare l'operazione avviata, usato da Wait/Test.

MPI_Wait(&request, &status) → blocca finché non è completa
MPI_Test(&request, &flag, &status) → non blocca: flag=TRUE se completa

---

## Tipi derivati

MPI_Type_vector(block_count, block_length, stride, old_type, &new_type)

Permette di inviare **dati non contigui** (es. colonna di matrice).
stride = distanza in elementi tra l'**inizio** di un blocco e l'**inizio** del successivo.
Colonna di matrice NxN → block_count=N, block_length=1, stride=N

MPI_Type_commit(&new_type) → obbligatorio prima di usarlo
MPI_Type_free(&new_type) → libera quando non serve più

---

## Collettive

MPI_Barrier(comm)
Tutti si fermano finché tutti non ci arrivano.

MPI_Bcast(&buffer, count, datatype, root, comm)
root → tutti: stesso buffer (input per root, output per gli altri).

MPI_Reduce(&sendbuf, &recvbuf, count, datatype, op, root, comm)
tutti → root: applica op (MPI_SUM, MPI_MAX, MPI_MIN, ...) e risultato va in recvbuf del root.

---

## Topologie / Comunicatori

MPI_Cart_shift(comm, dir, disp, &rank_source, &rank_dest)
Solo su comunicatori cartesiani. **NON sposta dati**: trova i rank dei vicini.
dir = dimensione (0=righe, 1=colonne), disp = +1 o -1
rank_source = da chi ricevere | rank_dest = a chi inviare

MPI_Comm_split(comm, color, key, &newcomm)
Crea sotto-comunicatori: processi con stesso color → stesso nuovo comm.
key = ordine dei rank nel nuovo comm | MPI_UNDEFINED = escludi il processo.

---
---

# Pthread – Riferimento Rapido

## Thread

pthread_create(&thread, attr, func, arg)
Lancia func(arg) in parallelo. attr=NULL per default.
arg → singolo argomento o puntatore a struct. 

pthread_join(thread, &retval)
Blocca il chiamante finché thread non termina (= wait() per thread).
retval=NULL se non interessa il valore di ritorno.

pthread_exit(&status)
Killa il thread corrente, passa status a chi fa join.

---

## Mutex

**Statico** (globale, default): pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
**Dinamico** (locale o attributi custom): pthread_mutex_init(&mutex, NULL);
Obbligatorio **distruggere** i mutex dinamici → pthread_mutex_destroy(&mutex)

pthread_mutex_lock(&mutex) → blocca se già preso da altri
pthread_mutex_unlock(&mutex) → rilascia

---

## Condition Variables

**Init statico:** pthread_cond_t cv = PTHREAD_COND_INITIALIZER;
**Init dinamico:** pthread_cond_init(&cv, NULL); + pthread_cond_destroy(&cv);

pthread_cond_signal(&cv) → sveglia almeno 1 thread in attesa (chiamare CON mutex preso)
pthread_cond_broadcast(&cv) → sveglia TUTTI i thread in attesa (chiamare CON mutex preso)

pthread_cond_wait(&cv, &mutex)
Deve essere chiamata con mutex già locked. Rilascia mutex + si sospende. Al risveglio riacquisisce mutex automaticamente.

pthread_cond_timedwait(&cv, &mutex, &abstime) → come wait ma con timeout
 sempre nel ciclo **while**