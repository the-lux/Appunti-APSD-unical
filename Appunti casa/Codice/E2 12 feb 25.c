#define NCOLS       XXX
#define NROWS       XXX
#define X_PARTITIONS XXX
#define nsteps      XXX

int rank, nproc;
int rankLeft, rankRight;
...

void init() {
    ...
}

void swap() {
    ...
}

void exchBord() {
    ...
}

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nproc);

    rankLeft  = getLeftNeighbour();
    rankRight = getRightNeighbour();

    init();
    initAutoma();

    for (int s = 0; s < nsteps; s++) {
        exchBord();
        transFunc();
        swap();
    }

    MPI_Finalize();
    return 0;
}