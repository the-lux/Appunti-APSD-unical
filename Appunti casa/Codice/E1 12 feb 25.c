#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

int nThread = 5;
int timeout  = 10;  // secondi

/* ── variabili condivise della barriera ── */
static pthread_mutex_t barrierMutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  barrierCond  = PTHREAD_COND_INITIALIZER;

static int    arrived    = 0;   // thread arrivati alla barriera
static int    barrierOpen = 0;  // flag: barriera aperta (1 = tutti passano)
static int    timedOut   = 0;   // flag: timeout scattato

static struct timespec deadline;  // scadenza assoluta

/* ── funzioni già implementate (stub) ── */
void doSomething()    { /* ... */ }
void timeoutExpired() { /* ... */ }

void initBarrier() {
    arrived     = 0;
    barrierOpen = 0;
    timedOut    = 0;

    /*
     * Calcola la scadenza assoluta: ora + timeout secondi.
     * pthread_cond_timedwait richiede un tempo assoluto CLOCK_REALTIME.
     */
    clock_gettime(CLOCK_REALTIME, &deadline);
    deadline.tv_sec += timeout;
}

void barrier() {
    pthread_mutex_lock(&barrierMutex);

    arrived++;  // questo thread è arrivato

    if (arrived == nThread) {
        /*
         * Sono arrivati tutti: apri la barriera e sveglia
         * tutti i thread in attesa.
         */
        barrierOpen = 1;
        pthread_cond_broadcast(&barrierCond);

    } else {
        /*
         * Non sono ancora arrivati tutti: attendi sulla condition.
         * Usiamo timedwait con la deadline calcolata in initBarrier().
         * Il ciclo while protegge dai wakeup spuri.
         */
        while (!barrierOpen) {
            int rc = pthread_cond_timedwait(&barrierCond,
                                            &barrierMutex,
                                            &deadline);
            if (rc == ETIMEDOUT) {
                /*
                 * Timeout scattato: apri la barriera per tutti
                 * e invoca timeoutExpired() UNA SOLA VOLTA
                 * (solo il primo thread che rileva il timeout).
                 */
                if (!timedOut) {
                    timedOut    = 1;
                    barrierOpen = 1;
                    timeoutExpired();
                    pthread_cond_broadcast(&barrierCond);
                }
                break;  // esci comunque dal loop
            }
            /* wakeup spurio o broadcast: il while ri-controlla barrierOpen */
        }
    }

    pthread_mutex_unlock(&barrierMutex);
}

void* threadFunc(void* arg) {
    doSomething();
    printf("inizio\n");
    barrier();
    printf("fine\n");
    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t th[nThread];

    initBarrier();

    for (int i = 0; i < nThread; i++)
        pthread_create(&th[i], NULL, &threadFunc, NULL);

    for (int i = 0; i < nThread; i++)
        pthread_join(th[i], NULL);

    return 0;
}