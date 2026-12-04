#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>
#include <errno.h>
#include <iostream>
#include <time.h>

void func(int i){
	sleep(1);
	sleep(4-i);
}

void* run(void* arg) {
	int* p = (int*)arg;
	sleep(1);
	func(*p);
}

int main(int argc, char* argv[]) {
   	pthread_t thid;
   	int i = 1;
	pthread_create(&thid, NULL, &run, &i);
	sleep(1);
	i++;
	sleep(1);
    i++;
	pthread_join(thid, NULL);

   return 0;
}


