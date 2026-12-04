#include "mpi.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

int SIZE; 

int* v;
int rank;
int nprocs;
bool stop = false;

int max;

int* getPortion(){
    FILE* f=fopen("vet", "rb");
    fseek(f,0,SEEK_END);
    SIZE = ftell(f)/sizeof(int);
    rewind(f);
    fseek(f,(SIZE/nprocs)*rank*sizeof(int),SEEK_CUR);
    int* vet= new int[SIZE/nprocs];
    fread(vet,sizeof(int)*SIZE/nprocs,1,f);
    fclose(f);
    return vet;
}

void convDecToBit(int bits[],int dim, int num){
    for (int i = 0; i < dim; i++) {
        int bit=num%2;
        num=num/2;
        bits[dim-i-1]=bit;
    }
}

int convBitToDec(int bit[], int dim){
    int ris=0;
    for (int i = 0; i < dim; i++){
        ris=2*ris;
        ris+=bit[i];
    }
    return ris;
}

void printMax(){
    MPI_Barrier(MPI_COMM_WORLD);
    if (rank==0)
        printf("max = %d\n",max);

}

int maxVett(){
    max=v[0];
    for (int i = 1; i < SIZE/nprocs; i++)
        if (max<v[i])
            max=v[i];
    return max;
    
}

void calcMax(){
    int dim = log2(nprocs);
    for(int i=0;i<dim+1;i++){
        if (i==0){
            max=maxVett();
            int bits[dim];
            convDecToBit(bits,dim,rank);
            int bit = bits[dim-i-1];
            if (bit==1){
                bits[dim-i-1]=0;
                int rankToSend= convBitToDec(bits,dim);
                MPI_Send(&max, 1, MPI_INT, rankToSend, 69, MPI_COMM_WORLD);
                stop=true;
            }
        } else{
            if (!stop){
                MPI_Status st;
                int received;
                MPI_Recv(&received, 1, MPI_INT, MPI_ANY_SOURCE, 69, MPI_COMM_WORLD,&st);
                if (max<received)
                    max=received;

                int bits[dim];
                convDecToBit(bits,dim,rank); 
                int bit = bits[dim-i-1];
                if (bit==1) {
                    bits[dim-i-1]=0;
                    int rankToSend= convBitToDec(bits,dim);
                    MPI_Send(&max, 1, MPI_INT, rankToSend, 69, MPI_COMM_WORLD);
                    stop=true;
                }
                
            }
        }
       
    }
}

int main( int argc, char**argv )
{
    MPI_Init( &argc, &argv );
    MPI_Comm_rank( MPI_COMM_WORLD, &rank );
    MPI_Comm_size( MPI_COMM_WORLD, &nprocs );

    v = getPortion();

    calcMax();
    printMax();

    MPI_Finalize();
    return 0;
}

