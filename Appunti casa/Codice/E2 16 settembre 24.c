int SIZE = XXX;
int* v;
int rank;
int nprocs;

...

void printMax() {
    ...
}

void calcMax() {
    ...
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    v = getPortion(rank);
    calcMax();
    printMax();

    MPI_Finalize();
    return 0;
}