#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>



bool parallel=true;
int* vet;
int size;
int threshold=3;

// Funzione per l'inserimento degli elementi nell'array
void read_array() {
    FILE* f;
    f=fopen("input", "rb");
    fseek(f,0,SEEK_END);
    size = ftell(f)/sizeof(int);
    printf("size = %d\n",size);
    rewind(f);
    vet = new int[size];
    fread(vet,sizeof(int)*size,1,f);
    fclose(f);
}

// Funzione per stampare l'array
void stampa_array() {
    int i;
    for (i=0; i<size; i++) {
        printf("%d ", vet[i]);
    }
    printf("\n");
    return;
}

void merge(int p, int q, int r) {
    // printf("p=%d q=%d r=%d\n",p,q,r);
    int i, j, k=0, b[size];
    i = p;
    j = q+1;

    while (i<=q && j<=r) {
        if (vet[i]<vet[j]) {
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
    for (k=p; k<=r; k++)
        vet[k] = b[k-p];
    return;
}


void mergeSort(int p, int r) {
    int q;
    if (p < r) {
        q = (p+r)/2;
        mergeSort(p, q);    // Ordina il sotto-vettore sinistro
        mergeSort(q+1, r);  // Ordina il sotto-vettore destro
        merge(p, q, r);     // Unisci i sotto-vettori ordinati
    }
    return;
}

// nuove
struct info {
    int p;
    int r;
    int level;
};

void* run_V1(void* args) {

    info* params = (info*) args;

    // Caso con due celle
    if ((params->p == params->r - 1) || (params->p == params->r)) {
        int params_p = params->p, params_r = params->r;

        vet[params_p] = min(vet[params_p], vet[params_r])
        vet[params_r] = max(vet[params_p], vet[params_r])
    }
    else if (params->p < params->r) {
        int center = (params->p + params->r) / 2;

        pthread_t thread_sin;

        info info_sin;
        info_sin.p = params->p;
        info_sin.r = center

        pthread_create(&thread_sin, NULL, &run_V1, &info_sin)

        pthread_t thread_des;

        info info_des;
        info_des.p = center+1;
        info_des.r = params->r;

        pthread_create(&thread_des, NULL, &run_V1, &info_des)

        pthread_join(&thread_sin, NULL)
        pthread_join(&thread_des, NULL)

        merge(params->p, center, params->r)
    }

    return NULL
}

void* run_V2(void* args) {

    info* params = (info*) args;

    if (params->p < params->r) {
        int center = (params->p + params->r) / 2;

        if (params->level < threshold) {
            pthread_t thread_sin;

            info info_sin;
            info_sin.p = params->p;
            info_sin.r = center;
            info_sin.level = params->level + 1;
            pthread_create(&thread_sin, NULL, &run_V2, &info_sin);

            pthread_t thread_des;

            info info_des;
            info_des.p = center+1;
            info_des.r = params->r;
            info_des.level = params->level + 1;
            pthread_create(&thread_des, NULL, &run_V2, &info_des)

            pthread_join(&thread_sin, NULL)
            pthread_join(&thread_des, NULL)
        
        } 
        else { 
            mergeSort(params->p, center); 
            mergeSort(center + 1, params->r); 
        }

        merge(params->p, center, params->r)
    }

    return NULL
}

void mergeSortPar(int p, int r) {

    pthread_t thread_dad;

    info info_dad; 
    info_dad.p = p;
    info_dad.r = r;
    info_dad.level = 0; // level=0: radice dell'albero
    pthread_create(&thread_dad, NULL, &run_V1, &info_dad);
    pthread_join(&thread_dad, NULL);

    return NULL
}

int main(void) {
    int* vet;
    read_array();   // Inserimento degli elementi nell'array
    if (parallel)
        mergeSortPar(0, size-1);  // Chiamata alla funzione merge sort
    else
        mergeSort(0, size-1);  // Chiamata alla funzione merge sort
    printf("Array ordinato: ");
    // stampa_array();    // Stampa dell'array ordinato
    return(0);
}