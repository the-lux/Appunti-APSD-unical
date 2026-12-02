#include "mpi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define SIZE 32

int v[2*SIZE];
int rank;
int nprocs;

int compare(const void* a,const void* b){
    return *(int*)a - *(int*)b;
}

void convDecToBit(int bits[],int dim, int num){

    for (int i = 0; i < dim; i++) {
        int bit=num%2;
        num=num/2;
        bits[dim-i-1]=bit;
    }
    
}

int convBitToDec(int bit[], int dim){
    // for (int i = 0; i < dim; i++)
    //     printf("dopo bit[%d]=%d",i,bit[i]);
    int ris=0;
    for (int i = 0; i < dim; i++){
        ris=2*ris;
        ris+=bit[i];
    }
    return ris;
}

int getOther(int phase){
    int dim = log2(nprocs);
    
    int bit[dim];
    convDecToBit(bit,dim, rank);
    // printf("rank=%d ",rank);
    // for (int i = 0; i < dim; i++)
    //     printf("bit[%d]=%d",i,bit[i]);
    // printf("\n");    
    if (bit[phase]==0)
        bit[phase]=1;
    else
        bit[phase]=0;
    return convBitToDec(bit,dim);
}

void compareSplit(int phase){
    
    int other=getOther(phase);
    printf("phase %d rank %d other %d\n",phase, rank, other);
    MPI_Send(v, SIZE, MPI_INT, other, phase, MPI_COMM_WORLD);
    MPI_Status st;
    
    MPI_Recv(&v[SIZE], SIZE, MPI_INT, other, phase, MPI_COMM_WORLD,&st);
    // devo fare merge, ma uso qsort di c per vagabondaggine ;)
	qsort(v,2*SIZE,sizeof(int),compare);
    if (rank>other)
        for (int i = 0; i < SIZE; i++)
            v[i]=v[i+SIZE];
        
        
}
int main( int argc, char**argv )
{
    
    MPI_Init( &argc, &argv );
    MPI_Comm_rank( MPI_COMM_WORLD, &rank );
    MPI_Comm_size( MPI_COMM_WORLD, &nprocs );

    FILE* f=fopen("vet", "rb");
    fseek(f,SIZE*rank*sizeof(int),SEEK_CUR);
    
    int vet[SIZE];
    fread(&vet,sizeof(int)*SIZE,1,f);
    fclose(f);
    for (int i = 0; i < 2*SIZE; i++){
        if (i<SIZE)
            v[i]=vet[i];
        else
            v[i]=0;
    }

    char fname[10];
    sprintf(fname,"pre%d",rank);
    f=fopen(fname, "w");

    for (int i = 0; i < SIZE; i++)
        fprintf(f,"%d\n",v[i]);
    
    fclose(f);

    //qsort(vet,SIZE,sizeof(int),compare);

    int phases = log2(nprocs);
    // compareSplit(0);
    // MPI_Barrier(MPI_COMM_WORLD);
    for (int i = 0; i < phases; i++){
        compareSplit(i);
        MPI_Barrier(MPI_COMM_WORLD); // barrier tra le fasi!
    }



    // char fname[10];
    sprintf(fname,"porz%d",rank);
    f=fopen(fname, "w");

    for (int i = 0; i < SIZE; i++)
        fprintf(f,"%d\n",v[i]);
    
    fclose(f);
    


    
    MPI_Finalize();
    return 0;
}

