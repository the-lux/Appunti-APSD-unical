#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>



pthread_mutex_t mutexFuel;
pthread_cond_t condFuel;
int fuel = 0;
int fillTime=2;
int carTime=1;
int numFill = 7;
int numCar = 8;
int tot=numFill*numCar;

void* fuel_filling(void* arg) {
	int* p = (int*)arg;
	for (int i = 0; i < *p; i++) {
		sleep(fillTime);
        pthread_mutex_lock(&mutexFuel);
        fuel += tot/(*p);
        printf("Filled fuel... %d\n", fuel);
        pthread_mutex_unlock(&mutexFuel);
        pthread_cond_signal(&condFuel);
    }
    return NULL;
}

void* car(void* arg) {
	int* p = (int*)arg;
	pthread_mutex_lock(&mutexFuel);
	while (fuel < tot/(*p)) {
		printf("dorme \n");
		pthread_cond_wait(&condFuel, &mutexFuel);
		printf("sveglia \n");
	}
	fuel -= tot/(*p);
	printf("Got fuel. Now left: %d\n", fuel);
	pthread_mutex_unlock(&mutexFuel);

    return NULL;
}

int main(int argc, char* argv[]) {
    pthread_t thfill,thcar;
    pthread_mutex_init(&mutexFuel, NULL);
    pthread_cond_init(&condFuel, NULL);
    	
    pthread_create(&thfill, NULL, &fuel_filling, &numFill);
    for (int i = 0; i< numCar ; i++){
        sleep(carTime);
        pthread_create(&thcar, NULL, &car, &numCar);
    }
    for (int i = 0; i< numCar ; i++)
        pthread_join(thcar, NULL);
    pthread_join(thfill, NULL);
    printf("finished for numFill = %d\n", numFill);
	//}
    pthread_mutex_destroy(&mutexFuel);
    pthread_cond_destroy(&condFuel);
    return 0;
}
