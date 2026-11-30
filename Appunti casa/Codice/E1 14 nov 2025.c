int THREAD_NUM=XXX; 
int chunkSize=XXX; 
int size=XXX; 
int* arr=new int[size];

pthread_mutex_t mutex;
pthread_cond_t cond;

int nextChunk;
 
void func(int i){} // già implementata. Questa è la funzione che deve essere invocata dai thread per tutte le celle

void* startThread(void* args) {
    int index = (int*) args;
    while (nextChunk >= size)
    {
        pthread_mutex_lock(&mutex);
        int myChunk = nextChunk;
        nextChunk += chunkSize;
        pthread_mutex_unlock(&mutex);
        for (int i = 0; i<chunkSize; i++){
            func(arr[myChunk + i]);
        }
    }
    
} 
void popola(){} // già implementata. riempie l’array arr

void init(){
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);
    nextChunk = 0;
}

void finalize(){
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);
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
    for (int i = 0; i < THREAD_NUM; i++) {
        pthread_join(th[i], NULL);
    }
    finalize();
    return 0;
}