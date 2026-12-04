#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <errno.h>
#include <iostream>
#include <time.h>






#define nThread 20
int worktime[nThread]; 

pthread_t thWork[nThread];
pthread_mutex_t mutex;
pthread_cond_t cond;
int nJoined=0;
int nWorked=0;


void doSomething(int time){
	
}

void workDone(int i){
    printf("work %d done\n", i);
    
}

void* runWork(void* arg) {
	int i = *(int*)arg;
    sleep(i);
    pthread_mutex_lock(&mutex);
    
    nWorked++;
    printf("nWorked = %d\n", nWorked);
    pthread_mutex_unlock(&mutex);
    workDone(i);
    pthread_cond_signal(&cond);

	return NULL;
}

void initWorktime(){
    for(int i=0;i<nThread;i++){
        worktime[i] = i; // or any desired initial value
    }
}


void initBarrier(){

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);
    
    
}



void barrier(){
    
    pthread_mutex_lock(&mutex);
    pthread_create(&thWork[nJoined], NULL, &runWork, &worktime[nJoined]);
    nJoined++;
    while(nJoined<nThread || nWorked<nThread/2){
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);
    pthread_cond_broadcast(&cond);
}




void* threadFunc(void* arg) {
    int* p = (int*)arg;
    doSomething(*p);
    printf("inizio\n");
    barrier();
    printf("fine\n");
    return NULL;
}



int main(int argc, char* argv[]) {
    pthread_t th[nThread];
    initWorktime();
    initBarrier();
    for (int i = 0; i < nThread; i++) {
        int* p =new int(i);
        pthread_create(&th[i], NULL, &threadFunc, p);
    }
    for (int i = 0; i < nThread; i++) {
        pthread_join(th[i], NULL);
    }
    
}
