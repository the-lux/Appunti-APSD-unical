#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>

// Appello 24 giugno 2024
// Quesito 1
// Soluzione proposta (NB sono possibili altre soluzioni funzionanti ovviamente!)

// Barriera "riutilizzabile"

int nThread = 5;

pthread_mutex_t mutex0;
pthread_cond_t cond0;
int nJoined0=0;
bool change0=true;

pthread_mutex_t mutex1;
pthread_cond_t cond1;
int nJoined1=0;
bool change1=true;

bool now0=true;

void initBarrier(){
	pthread_mutex_init(&mutex0, NULL);
    pthread_cond_init(&cond0, NULL);
    pthread_mutex_init(&mutex0, NULL);
    pthread_cond_init(&cond0, NULL);
}

void barrier(){
    if (now0){
        pthread_mutex_lock(&mutex0);
        nJoined0++;
        while(nJoined0<nThread){
            pthread_cond_wait(&cond0, &mutex0);
        }
        if (change0){
            nJoined1=0; now0=false; change0=false; change1=true;
        }
        pthread_mutex_unlock(&mutex0);
        pthread_cond_broadcast(&cond0);
    } else {
        pthread_mutex_lock(&mutex1);
        nJoined1++;
        while(nJoined1<nThread){
            pthread_cond_wait(&cond1, &mutex1);
        }
        if (change1){
            nJoined0=0; now0=true; change0=true; change1=false;
        }
        
        pthread_mutex_unlock(&mutex1);
        pthread_cond_broadcast(&cond1);
    }
}

void destroyBarrier(){
	pthread_mutex_destroy(&mutex0);
    pthread_cond_destroy(&cond0);
    pthread_mutex_destroy(&mutex1);
    pthread_cond_destroy(&cond1);
}

void* start(void* arg) {
    printf("inizio\n");
    for (int i = 0; i < 10; i++)
    {
        barrier();
        printf("dopo %d barrier\n",i);
    }
    barrier();
    printf("fine\n");

    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t th[nThread];
    initBarrier();
    for (int i = 0; i < nThread; i++) {
        pthread_create(&th[i], NULL, &start, NULL);

    }

    for (int i = 0; i < nThread; i++) {
        pthread_join(th[i], NULL);
    }
    destroyBarrier();
    return 0;
}