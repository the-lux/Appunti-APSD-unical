#define NCOLS 200
#define NROWS 200

int rank;
int mat[NROWS][NCOLS];
MPI_Datatype N0, N1;

void exchDiagonal() {
    MPI_Status status;
    if(rank == 0){
        MPI_Type_vector(NROWS, 1,NCOLS+1,MPI_INT,&N0);
        MPI_Type_commit(&N0);
        MPI_Send(&mat[0][0],1,&N0,1,1,MPI_COMM_WORLD);
        MPI_Type_free(&N0);
    }
    else{
        MPI_Type_vector(NROWS, 1,NCOLS-1,MPI_INT,&N1);
        MPI_Type_commit(&N1);
        MPI_Recv(&mat[0][NCOLS],1,&N1,0,1,MPI_COMM_WORLD,&status);
        MPI_Type_free(&N1);
    }
}

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    exchDiagonal();

    MPI_Finalize();
    return 0;
}