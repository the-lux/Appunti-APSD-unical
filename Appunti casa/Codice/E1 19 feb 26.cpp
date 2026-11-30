#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#define NUMTHREADS XX
#define SIZE XX

int* v;
int* temp_v[NUMTHREADS];
int portion;

pthread_mutex_t mutex;


void init(int*& v);

void printMax()
{
    cout << "Il massimo e " << *temp_v[0];
    delete[] temp_v;
    pthread_mutex_destroy(&mutex);
}

void* calcMax(void* arg)
{
    int id = *(int*)arg;
    delete (int*)arg;

    int my_portion = portion*id;
    int* sub_max = v[my_portion];

    for (int i = my_portion; i < my_portion+portion; i++){
        if(*v[i]>*sub_max) *sub_max = *v[i];
    }

    pthread_mutex_lock(&mutex);
    temp_v[id] = sub_max;
    pthread_mutex_unlock(&mutex);
    delete (int*sub_max); 

    int temp_th = NUMTHREADS/2;
    int relative_pos = id*2;
    while (id<temp_th)
    {
        pthread_mutex_lock(&mutex);
        if(*temp_v[relative_pos]<*temp_v[relative_pos+1]) {
            *temp_v[relative_pos] = *temp_v[relative_pos+1];
        }
        pthread_mutex_unlock(&mutex);
        temp_th = temp_th/2
    }
}

void init2(){
    pthread_mutex_init(&mutex, NULL);
    portion = SIZE/NUMTHREADS;
}

int main(int argc, char** argv)
{
    init(v);
    pthread_t thid[NUMTHREADS];

    
    for (int i = 0; i < NUMTHREADS; i++)
    {
        int* p = new int(i);
        pthread_create(&thid[i], NULL, &calcMax, p);
    }
    
    for (int i = 0; i < NUMTHREADS; i++)
    {
        pthread_join(thid[i], NULL);
    }
    
    printMax();
    return 0;
}