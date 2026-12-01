#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

// race condition example

int n=1000;
int NTHREAD=10;

pthread_mutex_t mutex;

int num=0;
void* run(void * arg){
	for(int i=0;i<n;i++){
		//pthread_mutex_lock(&mutex);	 // check -S compilation option to see assembler code
		num++;
		//pthread_mutex_unlock(&mutex);   // try without mutex :)
	}
	return NULL;
}

int main(int arg, char* argv[])
{
	pthread_t thid[NTHREAD];
	pthread_mutex_init(&mutex,NULL);

    for (int i = 0; i < NTHREAD; i++)
        pthread_create(&thid[i], NULL, &run, NULL);
    
	for (int i = 0; i < NTHREAD; i++)
	    pthread_join(thid[i], NULL);
	pthread_mutex_destroy(&mutex);
	printf("num=%d\n", num);
}
