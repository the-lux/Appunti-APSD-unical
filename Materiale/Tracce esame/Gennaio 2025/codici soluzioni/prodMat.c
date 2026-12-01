/**********************************************************************
 * pingpong with "big data structure" :)
 *
 **********************************************************************/

#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

int N=4;
int rank, nproc;
#define v(r,c) ((r)*(N)+(c))

#define getAsubmatrix(M) (getSubmatrix(M,A))
#define getBsubmatrix(M) (getSubmatrix(M,B))

// void barrier(int rank, int size){
// 	MPI_Request req;
// 	MPI_Status stat;
// 	for(int i=0; i<size;i++)
// 		if (i!=rank)
// 		   MPI_Isend(&i, 1, MPI_INT, i, 17, MPI_COMM_WORLD, &req);



// 	int j;
// 	for(int i=0; i<size;i++)
// 		if (i!=rank)
// 			MPI_Recv(&j, 1, MPI_INT, i, 17, MPI_COMM_WORLD, &stat);




// }

void popola(int* M){
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            //M[v(i,j)]=rand()%2;
            M[v(i,j)]=rand()%18-9;
}

void prod(int* C, int* A, int* B, int N){
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++){
            int s=0;
            for (int k = 0; k < N; k++)
                s+=A[v(i,k)]*B[v(k,j)];
            C[v(i,j)]=s;
        }
}

void prod2(int* C, int* A, int* B){
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++){
            int s=0;
            for (int k = 0; k < 2; k++)
                s+=A[i*2+k]*B[k*2+j];
            C[i*2+j]=s;
        }
}

void sum(int* C, int* A, int* B, int N){
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++){
            C[v(i,j)]=A[v(i,j)]+B[v(i,j)];
        }
}

void zero(int* M, int N){
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            M[v(i,j)]=0;
            //M[v(i,j)]=rand()%18-9;
}

void stampa(int* M, int N){
    for (int i = 0; i < N; i++){
        for (int j = 0; j < N; j++)
            printf("%d ",M[v(i,j)]);
        printf("\n");
    }
}

void stampa(int* M, int N, int rank){
    for (int i = 0; i < N; i++){
        for (int j = 0; j < N; j++)
            printf("%d ",M[v(i,j)]);
        printf("rank %d\n",rank);
    }
}

void stampa(int* M, int N, int rank, int k){
    for (int i = 0; i < N; i++){
        for (int j = 0; j < N; j++)
            printf("%d ",M[v(i,j)]);
        printf("rank %d iter %d\n",rank,k);
    }
}

void getIJ(int rank, int& i, int&j){
    i=rank/nproc;
    j=rank%nproc;
}

int getRank(int i, int j){
    return i*nproc+j;
}

void copy(int* Mr,int* Ms, int N){
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            Mr[v(i,j)]=Ms[v(i,j)];
            
}

void getSubmatrix(int* Mij, int* M){
    int step=N/nproc;
    int r,c;
    getIJ(rank, r,c);
    //printf("r=%d c=%d rank=%d\n",r,c,rank);
    for (int i = 0; i < step; i++)
        for (int j = 0; j < step; j++)
            Mij[i*step+j]=M[v(r*step+i,c*step+j)];
    
}


void computeCij(int* Cij,int* Aij,int* Bij){
    //prod(Cij,Aij,Bij,N/nproc);
    // if (rank==0)
    //     stampa(Cij, N/nproc,rank);
   
    int i,j;
    getIJ(rank, i, j);
    
    zero(Cij,N/nproc);
    
    for (int k = 0; k < nproc; k++){
        //spedizioni

        //riga
        int rowRank = getRank(i,k);
        MPI_Request reqRow;
        MPI_Status stat;
        int rowM[N/nproc*N/nproc];
        if (rowRank!=rank){
             
            MPI_Isend(Aij, N/nproc*N/nproc, MPI_INT, rowRank, 7, MPI_COMM_WORLD, &reqRow);
            printf("spedito da %d a %d\n",rank,rowRank);
            
            MPI_Recv(rowM,N/nproc*N/nproc, MPI_INT, rowRank, 7, MPI_COMM_WORLD,&stat);
            // if (rank==0)
            //     stampa(rowM,N/nproc,rowRank);
        } else{
            copy(rowM,Aij,N/nproc);
        }

        //colonna
        int colRank = getRank(k,j);
        MPI_Request colRow;
        
        int colM[N/nproc*N/nproc];
        if (colRank!=rank){
            MPI_Isend(Bij, N/nproc*N/nproc, MPI_INT, colRank, 17, MPI_COMM_WORLD, &colRow);
            printf("spedito da %d a %d\n",rank,colRank);
            MPI_Recv(colM,N/nproc*N/nproc, MPI_INT, colRank, 17, MPI_COMM_WORLD,&stat);
            // if (rank==0)
            //     stampa(colM,N/nproc,colRank);
        } else{
            copy(colM,Bij,N/nproc);
        }
        if (rowRank!=rank)
            MPI_Wait(&reqRow, &stat);
        if (colRank!=rank)
            MPI_Wait(&colRow, &stat);
        int M[N/nproc*N/nproc];
        
        prod(M,rowM,colM,N/nproc);
        
        sum(Cij,Cij,M,N/nproc);
        //stampa(Cij,N/nproc, rank, k);
        
    }
    
    
}


int main(int argc, char *argv[]) {
    
    int size;
    MPI_Init(&argc, &argv);               /* Initialize MPI               */
    MPI_Comm_size(MPI_COMM_WORLD, &size); /* Get the number of processors */
    MPI_Comm_rank(MPI_COMM_WORLD, &rank); /* Get my number                */
    nproc=sqrt(size);

    int A[N*N];
    int B[N*N];
    int C[N*N];
    popola(A);
    popola(B);

    prod(C,A,B,N);

    printf("A:\n");
    stampa(A,N);
    printf("B:\n");
    stampa(B,N);
    printf("C:\n");
    stampa(C,N);

    int Aij[N/nproc*N/nproc];
    int Bij[N/nproc*N/nproc];
    int Cij[N/nproc*N/nproc];
    getAsubmatrix(Aij);
    getBsubmatrix(Bij);

    // stampa(Aij,N/nproc, rank);
    // stampa(Bij,N/nproc, rank);

    computeCij(Cij,Aij,Bij);



    //stampa(Aij,N/nproc, rank);
    // stampa(Bij,N/nproc, rank);
    stampa(Cij,N/nproc, rank);

    MPI_Finalize();

    return 0;
}
