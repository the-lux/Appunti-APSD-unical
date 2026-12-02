#include "mpi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define N 32
#define K 2


int rank;
int nprocs;


int* v;

void readPortion(int* vet){
    int SIZE=N/nprocs;
    FILE* f=fopen("input", "rb");
    fseek(f,SIZE*rank*sizeof(int),SEEK_CUR);
    
    fread(vet,sizeof(int)*SIZE,1,f);
    fclose(f); 
}

void createAndInit(int* vet){
    v=new int[N/nprocs+2*K];
    for (int i = 0; i < N/nprocs+2*K; i++)
        if (i>=2*K)
            v[i]=vet[i-2*K];
        else
            v[i]=0;
    for (int i = 0; i < N/nprocs+2*K; i++)
        printf("rank=%d v[%d]=%d\n",rank,i,v[i]);
}

void compute(){
    
    MPI_Send(&v[N/nprocs], 2*K, MPI_INT,(rank+1)%nprocs , 69, MPI_COMM_WORLD);
    MPI_Status st;
    MPI_Recv(v, 2*K, MPI_INT, (rank-1+nprocs)%nprocs, 69, MPI_COMM_WORLD,&st);
       
    for (int i = 0; i < N/nprocs; i++){
        int sum=0;
        for (int j = 0; j <= K; j++)
            sum+=v[2*K+N/nprocs-i-1-2*j];
        v[2*K+N/nprocs-i-1]=sum;
    }
}

void writePortion(){
    int SIZE=N/nprocs;
    if (rank==0){
        FILE* fw=fopen("output", "wb");
        fseek(fw,SIZE*nprocs*sizeof(int),SEEK_CUR);
        fclose(fw);
        
    }
    MPI_Barrier(MPI_COMM_WORLD);

    FILE* fw=fopen("output", "rb+");
    fseek(fw,SIZE*rank*sizeof(int),SEEK_SET);
    fwrite(&v[2*K],sizeof(int)*SIZE,1,fw);
    fflush(fw);
    fclose(fw);
}

int main( int argc, char**argv )
{
    MPI_Init( &argc, &argv );
    MPI_Comm_rank( MPI_COMM_WORLD, &rank );
    MPI_Comm_size( MPI_COMM_WORLD, &nprocs );

    int portion[N/nprocs];
    readPortion(portion);
    createAndInit(portion);
    compute();  
    
    writePortion();
    
    MPI_Finalize();
    return 0;
}

