#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <errno.h>
#include <iostream>
#include <time.h>




#define time 3

bool doSomethingFinished = false;
bool timeoutExpired=false;


pthread_t thMain, thTimeout;

pthread_mutex_t mutex;
pthread_cond_t cond;


void doSomething(){
	printf("doSomething start\n");
	sleep(5);
	printf("doSomething done\n");
}

void* run(void* arg) {
	doSomething();
    pthread_mutex_lock(&mutex);
    doSomethingFinished=true;
    pthread_mutex_unlock(&mutex);
    pthread_cond_signal(&cond);
	return NULL;
}

void* runTimeout(void* arg) {
	int i = *(int*)arg;
    sleep(i);
    pthread_mutex_lock(&mutex);
    timeoutExpired=true;
    pthread_mutex_unlock(&mutex);
    pthread_cond_signal(&cond);
	return NULL;
}




void startAsynch(){
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);
   	pthread_create(&thMain, NULL, &run, NULL);
    
}

void waitEnd(int timeout){
    pthread_create(&thTimeout, NULL, &runTimeout, &timeout);
    pthread_mutex_lock(&mutex);
	while(!doSomethingFinished && !timeoutExpired)
		pthread_cond_wait(&cond, &mutex);
	pthread_mutex_unlock(&mutex);
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);
    
}

 int main(int argc, char* argv[]) {

    startAsynch();
    sleep(1);
    printf("ciao\n");

    waitEnd(time);
	  
	
    return 0;
} 