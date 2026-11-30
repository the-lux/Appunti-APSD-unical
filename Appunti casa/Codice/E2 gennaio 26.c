#define N XXX
#define radious XXX
#define v(r,c) ((r) * (N / numPartition + 2 * radious) + (c))

int numPartition;
int* readM;
int* writeM;
int nsteps = XXX;
int rank, rankLeft, rankRight, rankUp, rankDown, rankUpLeft, rankUpRight, rankDownLeft, rankDownRight;

MPI_Datatype colDT;
MPI_Datatype rowDT;
MPI_Datatype diagDT;

void init()
void swap()
void exchLeftRighUpDownBord()
void transFunc()
void computeNeighbors(int& rankLeft, int& rankRight, int& rankUp, int& rankDown, int& rankUpLeft, int& rankUpRight, int& rankDownLeft, int& rankDownRight)

void exchDiagBord()
{
    MPI_Request reqTL, reqTR, reqBL, reqBR;
    MPI_Status st1, st2, st3, st4, stW;
    int Part_loc = N / numPartition;

    MPI_Isend(&readM[v(R, R)], 1, diagDT, rankUpLeft, 5, MPI_COMM_WORLD, &reqTL);

    MPI_Isend(&readM[v(R, Part_loc)], 1, diagDT, rankUpRight, 6, MPI_COMM_WORLD, &reqTR);

    MPI_Isend(&readM[v(Part_loc, R)], 1, diagDT, rankDownLeft, 7, MPI_COMM_WORLD, &reqBL);

    MPI_Isend(&readM[v(Part_loc, Part_loc)], 1, diagDT, rankDownRight, 8, MPI_COMM_WORLD, &reqBR);

    MPI_Recv(&readM[v(Part_loc + R, Part_loc + R)], 1, diagDT, rankDownRight, 5, MPI_COMM_WORLD, &st1);

    MPI_Recv(&readM[v(Part_loc + R, 0)], 1, diagDT, rankDownLeft, 6, MPI_COMM_WORLD, &st2);

    MPI_Recv(&readM[v(0, Part_loc + R)], 1, diagDT, rankUpRight, 7, MPI_COMM_WORLD, &st3);

    MPI_Recv(&readM[v(0, 0)], 1, diagDT, rankUpLeft, 8, MPI_COMM_WORLD, &st4);

    MPI_Wait(&reqTL, &stW);
    MPI_Wait(&reqTR, &stW);
    MPI_Wait(&reqBL, &stW);
    MPI_Wait(&reqBR, &stW);
}

void createDiagonalTypeVector()
{
    MPI_Type_vector(radious, radious, N / numPartition + 2 * radious, MPI_INT, &diagDT);
    MPI_Type_commit(&diagDT);
}

void exchBord()
{
    exchLeftRightUpDownBord();
    exchDiagBord();
}

int main(int argc, char* argv[])
{
    int nProc;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &nProc);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    numPartition = sqrt(nProc);
    
    readM = new int[(N / numPartition + 2 * radious) * (N / numPartition + 2 * radious)];
    writeM = new int[(N / numPartition + 2 * radious) * (N / numPartition + 2 * radious)];
    
    computeNeighbors(rankLeft, rankRight, rankUp, rankDown, rankUpLeft, rankUpRight, rankDownLeft, rankDownRight);
    
    MPI_Type_vector(N / numPartition, radious, N / numPartition + 2 * radious, MPI_INT, &colDT);
    MPI_Type_commit(&colDT);
    
    MPI_Type_vector(radious, N / numPartition, N / numPartition + 2 * radious, MPI_INT, &rowDT);
    MPI_Type_commit(&rowDT);
    
    createDiagonalTypeVector();
    
    init();
    
    for (int s = 0; s < nsteps; s++)
    {
        exchBord();
        transFunc();
        swap();
    }
    
    delete[] writeM;
    delete[] readM;
    
    MPI_Finalize();
    return 0;
}