#define N 111

int rank;
int mat[N][N];

void exchChess()
{
    MPI_Datatype dataType;
    int r0, r1;
    r0 = (N/2)+1;
    r1 = N/2;
    if (rank==0){//send
        MPI_Type_vector(((r0 + r1)*r1) + r0,1,2,MPI_INT,&dataType);
        MPI_Type_commit(&dataType);
        MPI_Send(&mat[0][0],1,dataType,1,69,MPI_COMM_WORLD);
    }else if (rank == 1){//Recive
        MPI_Status status;
        MPI_Type_vector(((r0 + r1)*r1) + r1,1,2,MPI_INT,&dataType);
        MPI_Type_commit(&dataType);
        MPI_Recv(&mat[0][1],1,dataType,0,69,MPI_COMM_WORLD,&status);
    }else{
        //print errore
    }
    MPI_Type_free(&dataType);
}

int main(int argc, char* argv[])
{
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    exchChess();
    
    MPI_Finalize();
    return 0;
}