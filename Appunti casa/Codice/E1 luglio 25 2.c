
// Stati possibili per ciascuno degli slot di esecuzione
#define SLOT_FREE 0      // Slot mai usato o già ripulito con join
#define SLOT_RUNNING 1   // Thread attualmente in esecuzione
#define SLOT_FINISHED 2  // Thread terminato, in attesa di pthread_join

struct mainThreadInfo {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    pthread_t threads[maxThreads];
    int slotState[maxThreads];
    int activeThreads;
};

// Struttura di supporto per passare i parametri al thread worker
struct WorkerArg {
    task* t;
    mainThreadInfo* info;
    int slot;
};

void* workerRoutine(void* arg) {
    WorkerArg* wArg = (WorkerArg*)arg;
    task* t = wArg->t;
    mainThreadInfo* info = wArg->info;
    int slot = wArg->slot;
    delete wArg;

    // Esecuzione effettiva del task
    t->doJob();

    // Aggiornamento dello stato e notifica al mainThread
    pthread_mutex_lock(&info->mutex);
    info->slotState[slot] = SLOT_FINISHED;
    info->activeThreads--;
    pthread_cond_signal(&info->cond);
    pthread_mutex_unlock(&info->mutex);

    return NULL;
}

void initMainThread(mainThreadInfo* info) {
    pthread_mutex_init(&info->mutex, NULL);
    pthread_cond_init(&info->cond, NULL);
    info->activeThreads = 0;
    for (int i = 0; i < maxThreads; i++) {
        info->slotState[i] = SLOT_FREE;
    }
}

void executeTask(task* t, mainThreadInfo* info) {
    pthread_mutex_lock(&info->mutex);

    // Attende finché tutti i maxThreads slot sono occupati da thread attivi
    while (info->activeThreads == maxThreads) {
        pthread_cond_wait(&info->cond, &info->mutex);
    }

    // Cerca uno slot non attivo (libero oppure con un thread già terminato)
    int slot = -1;
    for (int i = 0; i < maxThreads; i++) {
        if (info->slotState[i] != SLOT_RUNNING) {
            slot = i;
            break;
        }
    }

    // Se lo slot conteneva un thread terminato, esegue la join prima di riutilizzarlo
    if (info->slotState[slot] == SLOT_FINISHED) {
        pthread_join(info->threads[slot], NULL);
    }

    // Occupa lo slot e lancia il nuovo thread
    info->slotState[slot] = SLOT_RUNNING;
    info->activeThreads++;

    WorkerArg* wArg = new WorkerArg;
    wArg->t = t;
    wArg->info = info;
    wArg->slot = slot;

    pthread_create(&info->threads[slot], NULL, &workerRoutine, wArg);

    pthread_mutex_unlock(&info->mutex);
}

void endMainThread(mainThreadInfo* info) {
    pthread_mutex_lock(&info->mutex);

    // Attende che tutti i thread worker lanciati da questo mainThread terminino
    while (info->activeThreads > 0) {
        pthread_cond_wait(&info->cond, &info->mutex);
    }

    pthread_mutex_unlock(&info->mutex);

    // Esegue la join su tutti gli ultimi thread rimasti nello stato SLOT_FINISHED
    for (int i = 0; i < maxThreads; i++) {
        if (info->slotState[i] == SLOT_FINISHED) {
            pthread_join(info->threads[i], NULL);
            info->slotState[i] = SLOT_FREE;
        }
    }

    pthread_mutex_destroy(&info->mutex);
    pthread_cond_destroy(&info->cond);
}