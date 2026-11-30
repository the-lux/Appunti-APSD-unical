int N=XXX; 
int rank, nproc; 
...

void getASubmatrix(int* M)

void getBSubmatrix(int* M)

void stampa(int* M)

void computeCij(int* Cij, int* Aij, int* Bij) {
    int i, j;
    getIJ(rank, i, j);

    int subN = N / nproc; // Dimensione del blocco (sottogriglia) per ogni processo
    int blockSize = subN * subN; // Numero di elementi in un blocco

    memset(Cij, 0, blockSize * sizeof(int)); // Inizializza Cij a zero 

    int Aik[blockSize], Bkj[blockSize], partialC[blockSize];

    for (int k = 0; k < nproc; k++) { // Itera su tutti i blocchi k necessari per calcolare Cij

        // Se k==j, Aik è già in memoria (è la nostra Aij)
        if (k == j) {
            memcpy(Aik, Aij, blockSize * sizeof(int)); // Copia Aij in Aik
        } else {
            MPI_Request reqA;
            MPI_Isend(Aij, blockSize, MPI_INT, getRank(i, k), 0, MPI_COMM_WORLD, &reqA); // Invia (non bloccante) Aij al processo che ha bisogno di Aik
            MPI_Recv(Aik, blockSize, MPI_INT, getRank(i, k), 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Wait(&reqA, MPI_STATUS_IGNORE);
        }

        // Se k==i, Bkj è già in memoria (è la nostra Bij)
        if (k == i) {
            memcpy(Bkj, Bij, blockSize * sizeof(int)); // Copia Bij in Bkj
        } else {
            MPI_Request reqB;
            MPI_Isend(Bij, blockSize, MPI_INT, getRank(k, j), 1, MPI_COMM_WORLD, &reqB);
            MPI_Recv(Bkj, blockSize, MPI_INT, getRank(k, j), 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            MPI_Wait(&reqB, MPI_STATUS_IGNORE);
        }

        prod(partialC, Aik, Bkj, subN);
        sum(Cij, Cij, partialC, subN);
    }
}

int main(int argc, char *argv[]) 
{ 
    int size; 
    MPI_Init(&argc, &argv); 
    MPI_Comm_size(MPI_COMM_WORLD, &size); 
    MPI_Comm_rank(MPI_COMM_WORLD, &rank); 
    nproc=sqrt(size); 

    int Aij[N/nproc*N/nproc]; 
    int Bij[N/nproc*N/nproc]; 
    int Cij[N/nproc*N/nproc]; 

    getAsubmatrix(Aij); 
    getBsubmatrix(Bij); 
    computeCij(Cij,Aij,Bij); 
    stampa(Cij); 

    MPI_Finalize(); 
    return 0; 
}