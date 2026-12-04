#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define NUM_OBJ_X_CELL 4
#define NCOLS 8
#define NROWS 4
#define v(r,c) ((r)*(NCOLS/nProc+4)+(c))

struct pedestrian{
	int id;
	int dirX;
	int dirY;
	bool moved=false;
	pedestrian(){
		id=0;
	}
};
pedestrian* readM;
pedestrian* writeM;
int nsteps=26;

int rank, rankLeft, rankRight;
int nProc;

MPI_Datatype newDT;
int idAnt=1;

bool inside(int j){
	int start=rank*NCOLS/nProc;
	int end=(rank+1)*NCOLS/nProc;
	return j>=start && j<end;
}

pedestrian getPedestrian(int row, int col, int objIndex){
	return readM[v(row,col)*NUM_OBJ_X_CELL+objIndex];
}

void putPedestrian(int row, int col, int objIndex, pedestrian a){
	writeM[v(row,col)*NUM_OBJ_X_CELL+objIndex]=a;
}

void swap(){
	pedestrian * p=readM;
	readM=writeM;
	writeM=p;
}

void init(){
	int start=rank*NCOLS/nProc;
	for(int i=0;i<NROWS;i++)
		for(int j=0;j<NCOLS;j++)
		// for(int j=1;j<NCOLS/nProc+1;j++)
			for(int k=0;k<NUM_OBJ_X_CELL;k++){
				
				if (rand()%((NCOLS*NROWS*NUM_OBJ_X_CELL)/20)==0){
					pedestrian a;
					a.id=idAnt++;
					a.dirX=(rand()%2)*2-1;
					a.dirY=(rand()%2)*2-1;
					if (inside(j)){
						putPedestrian(i,j-start+1,k,a);//readM[v(i,j-start+1)*NUM_OBJ_X_CELL+k]=a;
						// printf("id=%d pos=(%d,%d)(k=%d, loc(%d,%d)) rank=%d, dirX=%d dirY=%d\n",a.id,i,j,k,i,j-start+1, rank,a.dirX, a.dirY);
					}
				}
			}
	swap();
}

void print(int step){
	
	if (rank==1 && step%2==0){
		int show=3;
		int cellSize=ceil(sqrt(NUM_OBJ_X_CELL));
		printf("---%d\n",step);
		for(int i=0;i<NROWS;i++){
			for (int y = 0; y < cellSize; y++){
				for(int j=0;j<NCOLS/nProc+4;j++){
					for (int x = 0; x < cellSize; x++){
						int k = y*cellSize+x;
						if (k<NUM_OBJ_X_CELL){
							// int num = (readM[v(i,j)*NUM_OBJ_X_CELL+k].id==3)?3:0;
							int num = getPedestrian(i,j,k).id;//readM[v(i,j)*NUM_OBJ_X_CELL+k].id;
							printf("%02d",num);
						}
					}
					printf(" ");
				}
				printf("\n");
			}
			printf("\n");
		}
		
	}

}




inline void exchBord(){
	MPI_Request requestL,requestR;
	MPI_Status statusL,statusR,statusSendL,statusSendR;

	MPI_Isend((unsigned char*)(&readM[v(0,NCOLS/nProc)*NUM_OBJ_X_CELL]), 1, newDT, rankRight, 17, MPI_COMM_WORLD, &requestR);
	MPI_Isend((unsigned char*)(&readM[v(0,2)*NUM_OBJ_X_CELL]), 1, newDT, rankLeft, 20, MPI_COMM_WORLD, &requestL);

	MPI_Recv((unsigned char*)(&readM[v(0,0)*NUM_OBJ_X_CELL]), 1, newDT, rankLeft, 17, MPI_COMM_WORLD, &statusL);
	MPI_Recv((unsigned char*)(&readM[v(0,NCOLS/nProc+2)*NUM_OBJ_X_CELL]), 1, newDT, rankRight, 20, MPI_COMM_WORLD, &statusR);
	MPI_Wait(&requestR,&statusSendR);
	MPI_Wait(&requestL,&statusSendL);
	
}

bool full(int i, int j,int kme){
	for(int k=kme;k<NUM_OBJ_X_CELL;k++)
		if (getPedestrian(i,j,k).id==0)
			return false;
	return true;
}

void moveTo(int i, int j, pedestrian a, int& k){
	bool found=false;
	while (k<NUM_OBJ_X_CELL && !found){
		if (getPedestrian(i,j,k).id==0){
			a.moved=true;
			putPedestrian(i,j,k,a);
			found=true;
		}
		k++;
	}
}

inline void transFuncCellDecide(int i, int j){
	for (int k = 0; k < NUM_OBJ_X_CELL; k++){
		putPedestrian(i,j,k,getPedestrian(i,j,k));
	}
	int kme=0;
	for(int di=-1;di<2;di++)
		for(int dj=-1;dj<2;dj++)
			if (di!=0 || dj!=0)
				for (int k = 0; k < NUM_OBJ_X_CELL; k++){
					pedestrian a = getPedestrian((i+di+NROWS)%NROWS,j+dj,k);
					
					if (a.id>0 && a.dirY==-di && a.dirX==-dj && !full(i,j,kme)){
						// printf("move %d from (%d,%d)(k=%d, vIndex=%d)  to (%d,%d)  \n",a.id, (i+di+NROWS)%NROWS,(j+dj+NCOLS)%NCOLS,k,v((i+di+NROWS)%NROWS,(j+dj+NCOLS)%NCOLS)*NUM_OBJ_X_CELL+k,i,j);
						moveTo(i,j,a,kme);
					}
					// printf("(%d,%d) k=%d \n",(i+di+NROWS)%NROWS,j+dj,k);
				}
			
}

inline void transFuncCellMove(int i, int j){
	for (int kme = 0; kme<NUM_OBJ_X_CELL; kme++){
		pedestrian me = getPedestrian(i,j,kme);
		if (me.id>0){
			bool found=false;
			for(int di=-1;di<2;di++)
				for(int dj=-1;dj<2;dj++)
					if (di!=0 || dj!=0)
						for (int k = 0; k<NUM_OBJ_X_CELL; k++){
							pedestrian a = getPedestrian((i+di+NROWS)%NROWS,j+dj,k);
							if (me.id==a.id && a.moved)
								found=true;
						}
			if (found)
				me.id=0;
			else{
				if (!me.moved){
					// printf("STOP %d in (%d,%d)(k=%d, vIndex=%d)  to (%d,%d)  \n",me.id, i,j,kme,v(i,j)*NUM_OBJ_X_CELL+kme, (i+me.dirY+NROWS)%NROWS,(j+me.dirX+NCOLS)%NCOLS);
					me.dirX=-me.dirX;
					me.dirY=-me.dirY;
				}
			}
			me.moved=false;
		}
		putPedestrian(i,j,kme,me);
	}	
}

inline void transFunc(int step){

	for(int i=0;i<NROWS;i++){
		for(int j=2;j<NCOLS/nProc+2;j++){
			if (step%2==0){
				transFuncCellDecide(i,j);
			}
			else
				transFuncCellMove(i,j);	

		}

	}
}

int main(int argc, char *argv[]) {


	MPI_Init(&argc, &argv);               /* Initialize MPI               */
	MPI_Comm_size(MPI_COMM_WORLD, &nProc); /* Get the number of processors */
	MPI_Comm_rank(MPI_COMM_WORLD, &rank); /* Get my number                */

	rankLeft = (rank-1+nProc)%nProc;
	rankRight = (rank+1)%nProc;

	init();
	
	double starttime = MPI_Wtime();

	for(int s=0;s<nsteps;s++){
		exchBord();
		print(s);
		transFunc(s);
		swap();
	}

	double endtime = MPI_Wtime();

	if (rank == 0){
		printf("Elapsed time: %f\n", 1000*(endtime - starttime));
	}
	
	delete[] writeM;
	delete[] readM;

	MPI_Finalize();

	return 0;
}
