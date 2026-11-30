#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 16
int vet[N];

pthread_mutex_t barrier_mtx,vet_mutex;
pthread_cond_t barrier_cond;
int barrier_count = 0;      // Quanti thread hanno raggiunto la barrier
int barrier_phase = 0;

void computeParallelSum(){
    initPth();
    int nTh = (N/4)/2;
    pthread_t workers[nTh];
    for (int i = 0; i<nTh||i=0; i++){
        int* id = new int(i);
        *id = i;
        pthread_create(&workers[i], NULL, worker, id);
    }
}

void* worker(void* arg){
    int id = *(int*)arg;
    delete (int*)arg;
    if (N>4){
        int sumIndex = (N/2)+(4*id);
        for (int i=0; i<4;i++){
            vet[i] += vet[i+sumIndex];
        }
        int nPhase = N/2;
        while (id<nPhase){

        }
    }


    int level = 0;
    // step = 2^1, 2^2, 2^3, ...
    while (step <= NUMTHREADS){
        if (id % step == 0) {
            int partner_id = id + step / 2;
        }
    }
}

void barrier_wait(int thread_id) {
    pthread_mutex_lock(&barrier_mtx);
    
    barrier_count++;  // Incrementa il contatore

    if (barrier_count == NUMTHREADS) {
        barrier_count = 0;      // Reset per la prossima barrier
        barrier_phase++;        // Cambia fase
        pthread_cond_broadcast(&barrier_cond);
    } else {
        int my_phase = barrier_phase;
        while (barrier_phase == my_phase) {  // Aspetta finché la fase non cambia
            pthread_cond_wait(&barrier_cond, &barrier_mtx);
        }
    }
    
    pthread_mutex_unlock(&barrier_mtx);
}
void initPth(){
    pthread_mutex_init(&barrier_mtx,NULL);
    pthread_mutex_init(&vet_mutex,NULL);
    pthread_cond_init(&barrier_cond,NULL);
}
void initVet();
int main(int argc, char* argv[]) {
    initVet();
    computeParallelSum():
    printf("%d\n", vet[0]);
    return 0;
}