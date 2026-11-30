#define A XXX
#define B XXX
#define C XXX

int rank;
int* mat;
MPI_Datatype sendC, recvC;

void exchCenter() {
    MPI_Status status;
    if (rank == 0) {
        int X = (A - C) / 2;
        MPI_Type_vector(C, C, A, MPI_INT, &sendC);
        MPI_Type_commit(&sendC);
        MPI_Send(&mat[X*A + X], 1, sendC, 1, 1, MPI_COMM_WORLD);
        MPI_Type_free(&sendC);
    } else {
        int X = (B - C) / 2;
        MPI_Type_vector(C, C, B, MPI_INT, &recvC);
        MPI_Type_commit(&recvC);
        MPI_Recv(&mat[X*B + X], 1, recvC, 0, 1, MPI_COMM_WORLD, &status);
        MPI_Type_free(&recvC);
    }
}

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    if (rank == 0)
        mat = new int[A * A];
    else
        mat = new int[B * B];

    exchCenter();

    MPI_Finalize();
    delete[] mat;
    return 0;
}