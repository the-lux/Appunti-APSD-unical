#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#define NTasks 5
#define NThreads 3
#define Timeout 2

struct task {
    int id;
    void doTask() {
        sleep(1);
        if (id == 3)
            sleep(Timeout);
        printf("id=%d\n", id);
    }
};

task tasks[NTasks];

void initTasks() {
    for (int i = 0; i < NTasks; i++)
        tasks[i].id = i;
}

/* ---- Variabili globali ---- */
pthread_mutex_t mtx;
pthread_cond_t cond;

int task_taken[NTasks];      //  1= already taken by a thread
int task_done[NTasks];        // 1 se il task ha completato
int task_timeout[NTasks];     // 1 se il timeout è scattato
int tasks_considered = 0;
int stop = 0;                 // segnale per fermare i worker

/* ---- Thread che esegue il task ---- */
void* task_executor(void* arg) {
    int idx = *(int*)arg;
    delete (int*)arg;

    tasks[idx].doTask();

    pthread_mutex_lock(&mtx);
    // Se il timeout non è gia scattato, segnala il completamento
    if (!task_timeout[idx]) {
        task_done[idx] = 1;
        pthread_cond_broadcast(&cond);
    }
    pthread_mutex_unlock(&mtx);
    return NULL;
}

/* ---- Thread che gestisce il timeout ---- */
void* timeout_thread(void* arg) {
    int idx = *(int*)arg;
    delete (int*)arg;

    sleep(Timeout);

    pthread_mutex_lock(&mtx);
    // Se il task non è già stato completato, segnala il timeout
    if (!task_done[idx]) {
        task_timeout[idx] = 1;
		printf("Timeout for task %d\n", idx);
        pthread_cond_broadcast(&cond);
		
    }
    pthread_mutex_unlock(&mtx);
    return NULL;
}

/* ---- init() ---- */
void init() {
    pthread_mutex_init(&mtx, NULL);
    pthread_cond_init(&cond, NULL);
    for (int i = 0; i < NTasks; i++) {
        task_taken[i] = 0;
        task_done[i] = 0;
        task_timeout[i] = 0;
    }
    tasks_considered = 0;
    stop = 0;
}

/* ---- run() ---- */
void* run(void* arg) {
    int i=*(int*)arg;
	delete (int*)arg;
    while (true) {
        pthread_mutex_lock(&mtx);
		
        if (tasks_considered == NTasks) {
            pthread_mutex_unlock(&mtx);
            break;
        }

        // Preleva il primo task disponibile
        int idx = -1;
        for (int i = 0; i < NTasks; i++) {
            if (task_taken[i] == 0) {
                idx = i;
                task_taken[i] = 1;         // in esecuzione
                task_done[i] = 0;
                task_timeout[i] = 0;
                break;
            }
        }
		tasks_considered++;
		
        pthread_mutex_unlock(&mtx);

        // Crea i due thread: uno per il task, uno per il timeout
        pthread_t task_tid, timeout_tid;
        int* idx_task = new int(idx);
        int* idx_timeout = new int(idx);
        pthread_create(&task_tid, NULL, task_executor, idx_task);
        pthread_create(&timeout_tid, NULL, timeout_thread, idx_timeout);

        // Attende su condition
        pthread_mutex_lock(&mtx);
        while (task_done[idx] == 0 && task_timeout[idx] == 0) {
			pthread_cond_wait(&cond, &mtx);
        }
		
        pthread_mutex_unlock(&mtx);
    }
	
    return NULL;
}

/* ---- finish() ---- */
void finish() {
    pthread_mutex_destroy(&mtx);
    pthread_cond_destroy(&cond);
}

/* ---- main (fornito) ---- */
int main(int argc, char* argv[]) {
    initTasks();
    pthread_t th[NThreads];
    init();

    for (int i = 0; i < NThreads; i++) {
        int* p = new int(i);
        pthread_create(&th[i], NULL, &run, p);
    }
    for (int i = 0; i < NThreads; i++)
        pthread_join(th[i], NULL);
    finish();
    return 0;
}