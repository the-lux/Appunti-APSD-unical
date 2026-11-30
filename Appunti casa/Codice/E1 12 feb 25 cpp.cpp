int nThread = 5;
int timeout = 1000;
//....
void initBarrier(){
//....
}
void barrier(){
//....
}
void doSomething(){}
void timeoutExpired(){}
void* threadFunc(void* arg) {
    doSomething();
    printf("inizio\n");
    barrier();
    printf("fine\n");
    return NULL;
}
int main(int argc, char* argv[]) {
    pthread_t th[nThread];
    initBarrier();
    for (int i = 0; i < nThread; i++) {
        pthread_create(&th[i], NULL, &threadFunc, NULL);
    }
    for (int i = 0; i < nThread; i++) {
        pthread_join(&th[i], NULL);
    }
}