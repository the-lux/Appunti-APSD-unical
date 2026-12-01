#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

int THREAD_NUM=8;

int chunkSize=400;

int nChunk = 0;
int size=10000000;
int* arr=new int[size];

pthread_mutex_t mutex;

void func(int i){
    arr[i]=3*arr[i];
}

void* startThread(void* args) {
    int id =*(int*)args;
    int endIndex=0;
    while (endIndex<size) {
        pthread_mutex_lock(&mutex);
        int startIndex=nChunk*chunkSize;
        nChunk++;
        pthread_mutex_unlock(&mutex);
        if (startIndex>=size)
            endIndex=startIndex;
        else{
            endIndex = startIndex+chunkSize;
            if (endIndex>size)
                endIndex=size;
            for (int i = startIndex; i < endIndex; i++){
                //arr[i]=id;
                func(i);
                
            }
        }
    }
    return NULL;
}

void popola(){
    for (int i = 0; i < size; i++)
        arr[i]=i;
    
}

void stampa(){
    for (int i = 0; i < size; i++)
        printf("%d ",arr[i]);
    printf("\n");
}

void init(){
    pthread_mutex_init(&mutex, NULL);
}

void finalize(){
    pthread_mutex_destroy(&mutex);
}


int main(int argc, char* argv[]) {
    
    pthread_t th[THREAD_NUM];
       
    popola();

    init();

    for (int i = 0; i < THREAD_NUM; i++) {
        int* a = new int;
        *a=i;
        pthread_create(&th[i], NULL, &startThread, a); 
    }

    for (int i = 0; i < THREAD_NUM; i++) 
        pthread_join(th[i], NULL)) 
    
    finalize();
    
    return 0;
}