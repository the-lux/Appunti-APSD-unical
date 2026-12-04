#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>



bool parallel=true;
int* vet;
int size;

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

struct info{
    int p;
    int r;
};

void* run(void*args){
    info* i = (info*)args;
    int q;
    if (i->p < i->r) {
        q = (i->p+i->r)/2;
        info sin;
        sin.p=i->p;
        sin.r=q;
        pthread_t thidSin;
        pthread_create(&thidSin,NULL,&run,&sin);
        //mergeSort(i->p, q);    // Ordina il sotto-vettore sinistro
        info des;
        des.p=q+1;
        des.r=i->r;
        pthread_t thidDes;
        pthread_create(&thidDes,NULL,&run,&des);
        //mergeSort(q+1, i->r);  // Ordina il sotto-vettore destro
        pthread_join(thidSin,NULL);
        pthread_join(thidDes,NULL);
        merge(i->p, q, i->r);     // Unisci i sotto-vettori ordinati
    }
    return NULL;
}

void mergeSortPar(int p, int r) {
    printf("parallel\n");
    info info;
    info.p=p;
    info.r=r;
    pthread_t thid;
    pthread_create(&thid,NULL,&run,&info);
    pthread_join(thid,NULL);
  return;
}


int main(void) {
    int* vet;
    read_array();   // Inserimento degli elementi nell'array
    if (parallel)
        mergeSortPar(0, size-1);  // Chiamata alla funzione merge sort
    else
        mergeSort(0, size-1);  // Chiamata alla funzione merge sort
    printf("Array ordinato: ");
    stampa_array();    // Stampa dell'array ordinato
    return(0);
}