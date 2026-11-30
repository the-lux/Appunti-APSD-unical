#define N XX
#define k YY

int rank;
int nprocs;
int part;
int* local;
int* halo;

void readPortion(int* vet);

void createAndInit(int* vet)
{
    part = N / nprocs;
    local = vet;
    
}

void compute()
{
    // ...
}

int main(int argc, char** argv)
{
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);
    
    int portion[N / nprocs];
    readPortion(portion);
    createAndInit(portion);
    compute();
    
    // write on output
    
    MPI_Finalize();
    return 0;
}