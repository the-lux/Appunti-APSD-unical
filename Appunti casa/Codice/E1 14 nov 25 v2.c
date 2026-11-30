int THREAD_NUM=XXX; 
int chunkSize=XXX; 
int size=XXX; 
int* arr=new int[size];

pthread_mutex_t mutex;

int nextChunk = 0;

void func(int i) // già implementata funzione che deve essere invocata dai thread per tutte le celle 
                // (prende l’indice della cella come parametro).

void* startThread(void* args) 
{ 
    while (nextChunk <= size)
    {
        pthread_mutex_lock(&mutex);
        int tempChunk = nextChunk;
        nextChunk += chunkSize;
        pthread_mutex_unlock(&mutex);
        for (int i = 0; i < chunkSize; i++)
        {
            func(nextChunk + i);
        }
        
    }
    
}

void popola() // già implementata

void init(){ 
    pthread_mutex_init(&mutex, NULL);
    nextChunk = 0;
}

void finalize(){ 
    pthread_mutex_destroy(&mutex); 
}

int main(int argc, char* argv[]) 
{ 
    pthread_t th[THREAD_NUM];
    popola();
    init();

    for (int i = 0; i < THREAD_NUM; i++) 
    { 
        int* a = new int; 
        *a=i; 
        pthread_create(&th[i], NULL, &startThread, a); 
    } 

    for (int i = 0; i < THREAD_NUM; i++){
        pthread_join(th[i], NULL);
    }

    finalize(); 
    return 0; 
}