int N_THREAD_MAX = XXX;
bool parallel = XXX;
int* vet;
int size;

pthread_t p[N_THREAD_MAX];
pthread_mutex_t mutex;
pthread_cond_t cond;

struct Data {
    int p;
    int q;
};

void read_array();
void stampa_array();

void merge(int p, int q, int r) {
    int i, j, k = 0, b[size];

    i = p;
    j = q + 1;

    while (i <= q && j <= r) {
        if (vet[i] < vet[j]) {
            b[k] = vet[i];
            i++;
        } else {
            b[k] = vet[j];
            j++;
        }
        k++;
    }

    while (i <= q) {
        b[k] = vet[i];
        i++;
        k++;
    }

    while (j <= r) {
        b[k] = vet[j];
        j++;
        k++;
    }

    for (k = p; k <= r; k++)
        vet[k] = b[k - p];

    return;
}

void mergeSort(int p, int r) {
    int q;
    if (p < r) {
        q = (p + r) / 2;
        mergeSort(p, q);       // Ordina il sotto-vettore sinistro
        mergeSort(q + 1, r);   // Ordina il sotto-vettore destro
        merge(p, q, r);        // Unisci i sotto-vettori ordinati
    }

    return;
}
struct Data {
    int p;
    int q;
};
void mergeSortPar(int p, int r) {
    if (N_THREAD_MAX > r ){
        int q = N_THREAD_MAX / r;
        for (int i=0; i<N_THREAD_MAX; i++){
            struct Data data = {q*i,(q*i)+q};
            pthread_create(p[i],NULL,&callSeqMerge,*data);
        }
    }else{
        mergeSort(p,r);
    }
}

void* callSeqMerge (void * args){ //ant* me = (ant*)arg;
    Data* d = (Data*) arg;
    mergeSort(d->p,d-r);
}

int main(void) {
    int* vet;

    read_array();

    if (parallel)
        mergeSortPar(0, size - 1);
    else
        mergeSort(0, size - 1);

    stampa_array();

    return (0);
}