#define NUM_OBJ_X_CELL XX
#define NCOLS XX
#define NROWS XX

struct pedestrian {}

int nsteps = XX;
int rank, rankLeft, rankRight;
int nProc;

pedestrian myDomain[] [(NCOLS/nProc)+4]

pedestrian getPedestrian(int row, int col, int objIndex)
{
    // ...
}

void putPedestrian(int row, int col, int objIndex, pedestrian a)
{
    // ...
}

void swap()
{
    // ...
}

void init()
// call putPedestrian()

void exchBord()
{
    // ...
}

void transFuncCell(int i, int j, int step)// call getPedestrian(), putPedestrian()

void transFunc(int step)
{
    for (int i = 0; i < NROWS; i++)
    {
        for (int j = 2; j < NCOLS / nProc + 2; j++)
        {
            transFuncCell(i, j, step);
        }
    }
}

int main(int argc, char* argv[])
{
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &nProc);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    rankLeft = (rank - 1 + nProc) % nProc;
    rankRight = (rank + 1) % nProc;
    
    // ...
    
    init();
    
    for (int s = 0; s < nsteps; s++)
    {
        exchBord();
        transFunc(s);
        swap();
    }
    
    MPI_Finalize();
    return 0;
}