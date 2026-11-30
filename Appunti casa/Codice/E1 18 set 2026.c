#include <pthread.h>

int nThread = XX;
int worktime[nThread];
int worked = 0;
int b_count = 0;
pthread_mutex_t mutex;
pthread_cond_t  cond;

void initBarrier()
{
    worked = 0;
    b_count = 0;
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);
}

void barrier()
{
    int idTh;

    pthread_mutex_lock(&mutex);
    idTh = b_count;
    b_count++;
    if (b_count == nThread)
    {
        pthread_cond_broadcast(&cond);
    }
    pthread_mutex_unlock(&mutex);

    sleep(worktime[idTh]);

    pthread_mutex_lock(&mutex);
    worked++;
    while (b_count < nThread || worked * 2 < nThread)
    {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);
    pthread_cond_broadcast(&cond);
}

void doSomething();
void initWorktime();

void* threadFunc(void* arg)
{
    doSomething();
    printf("inizio\n");
    barrier();
    printf("fine\n");
    return NULL;
}

int main(int argc, char* argv[])
{
    pthread_t th[nThread];
    
    initWorktime();
    initBarrier();
    
    for (int i = 0; i < nThread; i++)
    {
        pthread_create(&th[i], NULL, &threadFunc, NULL);
    }
    
    for (int i = 0; i < nThread; i++)
    {
        pthread_join(&th[i], NULL);
    }
}