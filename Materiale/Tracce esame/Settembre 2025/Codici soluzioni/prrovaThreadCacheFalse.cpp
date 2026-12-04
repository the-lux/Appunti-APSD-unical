#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>



int n=1000000000;


int vet[10000];

int caso;

void* run0(void * arg){
	for(int i=0;i<n;i++){
		int a = vet[0];
	}
	return NULL;
}

void* run1(void * arg){
    int b=1;
    int a;
	for(int i=0;i<n;i++){
        switch (caso)
        {
        case 0:
            a = vet[1];
            break;
        case 1:
            a = vet[9999];
            break;
        case 2:
            vet[1]++;
            break;
        case 3:
            vet[9999]++;
            break;
        }
		
	}
	return NULL;
}

int main(int arg, char* argv[])
{
    caso = atoi(argv[1]);
	pthread_t thid0,thid1;

	int ris = pthread_create(&thid0, NULL, &run0, NULL);
	if (ris){
		printf("errore creazione thread\n");
		exit(-1);
	}
	ris = pthread_create(&thid1, NULL, &run1, NULL);
	if (ris){
		printf("errore creazione thread\n");
		exit(-1);
	}
	pthread_join(thid0, NULL);
	pthread_join(thid1, NULL);
	//printf("num=%d\n", num);
}
