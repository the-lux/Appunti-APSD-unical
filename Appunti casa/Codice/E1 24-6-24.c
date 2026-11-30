#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

/*  Se si usa un singolo flag barrierOpen, dopo che la barriera si apre al giro 1, 
    i thread che arrivano al giro 2 trovano ancora barrierOpen = 1 e non si bloccano mai. 
    Bisogna quindi resettare lo stato, ma farlo troppo presto causa race condition.
    La soluzione classica è usare una fase (generation) che alterna tra 0 e 1 ad ogni utilizzo della barriera:*/

int nThread = 5; 
//.... dichiarazione variabili 
static pthread_mutex_t barrierMutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  barrierCond  = PTHREAD_COND_INITIALIZER;

static int phase = 0;
static int barrierArrived = 0; 

void initBarrier(){
    phase = 0;
    barrierArrived = 0;
} 

void barrier(){
    pthread_mutex_lock(&barrierMutex);
    int myPhase = phase; // salvo la fase in cui sono entrato
    barrierArrived +; 
    if (barrierArrived == nThread){
        barrierArrived = 0;
        phase = 1 - phase;
        pthread_cond_broadcast(&barrierCond);
    }
    else{
        /*
         * Non sono l'ultimo: aspetto che la fase cambi.
         * Il controllo su 'myPhase' protegge dai wakeup spuri
         * E garantisce che non si esca prima che TUTTI siano arrivati.
         */
        while (phase = 1 - phase)
        {
            pthread_cond_wait(&barrierCond,&barrierMutex);
        }
        
    }
    pthread_mutex_unlock(&barrierMutex);
} 

void destroyBarrier(){
        pthread_mutex_destroy(&barrierMutex);
    pthread_cond_destroy(&barrierCond);
}

void* threadFunc(void* arg) { 
    printf("inizio\n"); 
    for (int i = 1; i < 10; i++) { 
        barrier(); 
        printf("barrier %d\n",i); 
    } 
    barrier(); 
    printf("fine\n"); 
    return NULL; 
} 
int main(int argc, char* argv[]) { 
    pthread_t th[nThread]; 
    initBarrier(); 
    for (int i = 0; i < nThread; i++) 
    {
        pthread_create(&th[i], NULL, &threadFunc, NULL);
    }
    for (int i = 0; i < nThread; i++) 
    {
        pthread_join(th[i], NULL);
    }
    destroyBarrier();
    return 0;
}