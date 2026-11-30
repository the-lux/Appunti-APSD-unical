
Le funzioni con ❌ non sono utilizzabili al esame 
Gli esempi fanno riferimento a questo file [[Codice es1 16 Settembre 2024.c]]
## Tipo:  `pthread_t`

Non è una funzione, ma il **tipo opaco** che identifica un thread. Internamente è un intero o struttura dipendente dall'OS. Non va mai manipolato direttamente - si usa solo con le funzioni pthread.

## Creazione di un thread: `pthread_create`
```c
int pthread_create(pthread_t *thread, const pthread_attr_t *attr, void (*start_routine (void *), void *arg);
```

| Parametro       | Significato                                                                                                  |
| --------------- | ------------------------------------------------------------------------------------------------------------ |
| `thread`        | Puntatore a `pthread_t`: conterrà l'ID del thread creato                                                     |
| `attr`          | Attributi del thread (spesso `NULL`)                                                                         |
| `start_routine` | Funzione che il thread eseguirà. Deve accettare un `void*` e restituire un `void*`.                          |
| `arg`           | Un singolo argomento passato alla `start_routine`. Se servono più dati, si passa il puntatore a una `struct` |
Nel codice:

```c
struct info {
    int p;
    int r;
};
pthread_t thread_sin;      // Variabile che identifica il thread
info info_sin;             // Struct con i parametri
info_sin.p = params->p;
info_sin.r = center;

pthread_create(&thread_sin, NULL, &run_V1, &info_sin);
//             ^ID thread   ^attr  ^funzione ^argomento

void* run_V1(void* args) {
    info* params = (info*) args; ....}
```

Il thread creato eseguirà `run_V1(&info_sin)` in parallelo con il thread corrente.

## Wait: `pthread_join`
**Blocca il thread chiamante** finché il thread specificato non termina.
```cpp
int pthread_join(pthread_t thread, void **retval);
```

| Parametro | tIPO      | Significato                                                                                                                   |
| --------- | --------- | ----------------------------------------------------------------------------------------------------------------------------- |
| `thread`  | pthread_t | ID del thread da aspettare                                                                                                    |
| `retval`  | void **   | Puntatore a un puntatore che riceverà lo stato di uscita passato dal thread terminato in `pthread_exit` (`NULL` se non serve) |

```cpp
pthread_join(thread_sin, NULL);  // Aspetta che il thread sinistro finisca
pthread_join(thread_des, NULL);  // Aspetta che il thread destro finisca
merge(params->p, center, params->r); // Solo DOPO entrambi si può fare il merge
```

**Senza `pthread_join`**, il merge verrebbe eseguito prima che i sotto-array siano ordinati — race condition garantita.

## Kill  thread `pthread_exit` ❌

Termina il thread corrente.
- **Sintassi:** `void pthread_exit(void *status);`
- **Parametri:** 
    `status` (tipo `void*`): Puntatore che rappresenta lo stato di uscita del thread, recuperabile da altri thread tramite la `pthread_join`.

# ==Mutex== "mutual exclusion" (luchetto)
## Inizializzazione
### **Statica:**  ❌
`pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;` 
    Si usa per mutex globali con attributi di default. È più veloce e non richiede chiamate a funzioni.
### **Dinamica:** 
#### Tipo: `pthread_mutex_t mutex;`
#### `pthread_mutex_init(&mutex, &attr);`
Obbligatoria se il mutex è allocato localmente o se servono attributi personalizzati. 
==Ricorda di **distruggere sempre** i mutex dinamici== 
#### `pthread_mutex_destroy(pthread_mutex_t *mutex);` 
alla fine del programma per evitare perdite di memoria.
- **Parametri:**
    - `mutex` (tipo `pthread_mutex_t*`): Puntatore alla variabile mutex.
    - `attr` (tipo `const pthread_mutexattr_t*`): Attributi del mutex. Spesso `NULL`.

### `pthread_mutex_lock` & `pthread_mutex_unlock`

Acquisiscono o rilasciano un lucchetto su un mutex.

- **Sintassi:** `int pthread_mutex_lock(pthread_mutex_t *mutex);` 
    `int pthread_mutex_unlock(pthread_mutex_t *mutex);`
- **Uso:** La `lock` blocca il thread se il mutex è già posseduto da un altro. La `unlock` libera il mutex per gli altri.
Esempio:
```c
pthread_mutex_t mutexsum = PTHREAD_MUTEX_INITIALIZER; // Inizializzazione statica
double global_sum = 0;

void* add_to_sum(void* arg) {
    double local_val = 5.5;
    
    pthread_mutex_lock(&mutexsum);   // Blocca l'accesso agli altri
    global_sum += local_val;         // Sezione Critica
    pthread_mutex_unlock(&mutexsum); // Rilascia l'accesso
    
    return NULL;
}
```

# Condition Variables - Sincronizzazione Logica
#### Inizializzazione e Distruzione
- **`pthread_cond_init(pthread_cond_t *cond, const pthread_condattr_t *attr)`**
    - **Uso:** Inizializza una nuova variabile di condizione.
    - **Attributi:** `cond` è il puntatore alla variabile da inizializzare; `attr` è un puntatore a un oggetto attributo (spesso `NULL` per i valori predefiniti).
> [!important]
> Può essere inizializzata anche staticamente usando la costante `PTHREAD_COND_INITIALIZER`.
> ESEMPIO: ` pthread_cond_t count_cv = PTHREAD_COND_INITIALIZER;` ❌
- **`pthread_cond_destroy(pthread_cond_t *cond)`**
    - **Uso:** Libera le risorse associate alla variabile di condizione quando non è più necessaria.
#### Attesa (Sospendere i thread)
- **`pthread_cond_wait(pthread_cond_t *cond, pthread_mutex_t *mutex)`**
    - **Uso:** Blocca il thread chiamante finché non riceve un segnale.
    - **Comportamento Atomico:** La funzione deve essere chiamata con il mutex già bloccato; essa rilascia il mutex e mette il thread a dormire in modo **atomico**. Al risveglio, il mutex viene riacquisito automaticamente prima che la funzione ritorni.
> [!danger]
> La `wait` deve sempre essere inserita in un ciclo `while` (e non un semplice `if`) per proteggersi dai "risvegli spuri" o da situazioni in cui un altro thread appena svegliato consuma la risorsa prima di noi.
- **`pthread_cond_timedwait(pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *abstime)`** ❌
    - **Uso:** Variante della `wait` che interrompe l'attesa se la condizione non viene segnalata entro un tempo limite (`abstime`). È fondamentale per imp
    - lementare barriere con timeout.


#### Segnalazione (Svegliare i thread)
- **`pthread_cond_signal(pthread_cond_t *cond)`**
    - **Uso:** Sblocca (sveglia) **almeno un** thread che è attualmente bloccato sulla variabile di condizione specificata.
    - **Contesto:** Deve essere chiamata dopo aver acquisito il mutex associato per garantire la corretta sincronizzazione. Se nessun thread è in attesa, il segnale viene perso.
- **`pthread_cond_broadcast(pthread_cond_t *cond)`**
    - **Uso:** Sblocca **tutti** i thread attualmente in attesa su quella variabile di condizione.
    - **Quando usarla:** È preferibile alla `signal` quando più thread potrebbero procedere contemporaneamente (ad esempio, quando viene aggiunto molto carburante in un serbatoio che può servire più auto).

