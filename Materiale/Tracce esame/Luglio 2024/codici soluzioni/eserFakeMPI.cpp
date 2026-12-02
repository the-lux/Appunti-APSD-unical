#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <errno.h>
#include <iostream>
#include <time.h>
#include <string.h>

struct callInfo{
    int* pointer;
    int size;
};



struct MPIRequest{
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    pthread_t thId;
    callInfo info;
    bool safe=false;
    int* buf=NULL;
    
};


#define MAXSIZE 10 


void MPISSend(int * pointer, int dim){
	printf("MPISSend start\n");
	sleep(5);
    for (int i = 0; i < dim; i++)
        printf(" %d",pointer[i]);
    
	printf("\nMPISSend done\n");
}

void notify(MPIRequest* req){
    
    pthread_mutex_lock(&req->mutex);
    req->safe=true;
    pthread_mutex_unlock(&req->mutex);
    pthread_cond_signal(&req->cond);
    
}

void* run(void* arg) {
    MPIRequest* req = (MPIRequest*)arg;
    
    if (req->info.size > MAXSIZE){ //bufferizza
        req->buf=new int[req->info.size];
        memcpy(req->buf,req->info.pointer,req->info.size*sizeof(int));
        
        notify(req);
        MPISSend(req->buf, req->info.size);
    } else {
        MPISSend(req->info.pointer, req->info.size);
        notify(req);     
    }
	
    
	return NULL;
}

void MPIISend(int * pointer, int dim, MPIRequest * req){
    
    pthread_mutex_init(&req->mutex, NULL);
    pthread_cond_init(&req->cond, NULL);
    req->info.pointer=pointer;
    req->info.size=dim;
   	pthread_create(&req->thId, NULL, &run, req);
    
}

void MPIWait(MPIRequest* req){
    
    pthread_mutex_lock(&req->mutex);
	while(!req->safe)        
		pthread_cond_wait(&req->cond, &req->mutex);
    
    
	pthread_mutex_unlock(&req->mutex);
    pthread_mutex_destroy(&req->mutex);
    pthread_cond_destroy(&req->cond);
    
}


int size=11;

// main non obligatorio, serve solo per verifica

int main(int argc, char* argv[]) {

    int vet[size];
    for (int i = 0; i < size; i++)
        vet[i]=i;
    MPIRequest req;
    MPIISend(vet,size,&req);
    printf("in the mean time\n");
    MPIWait(&req);
    vet[6]=99;
    printf("modified vet[6]=99\n");
	sleep(6);  
	
    return 0;
} 
