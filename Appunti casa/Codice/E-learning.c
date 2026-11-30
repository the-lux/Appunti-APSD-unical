struct ant{
	int pos; 
	int dir; // -1 sinistra , 1 destra
	pthread_t thid;
};

ant* ants;
int nAnts;
int nCells;
pthread_cond_t cond;
pthread_mutex_t mutex;
bool start=false;

int* map;

void init(){
    map=new int[nCells];
    for (int i=0; i<nCells; i++){
        map[i] = 0;
    }
    for(int i=0; i<nAnts; i++){
        map[ants[i].pos] = 1;
    }
}

void move(ant& a){
    int nextMove = a.pos + a.dir;
    pthread_mutex_lock(&mutex);
    if (nextMove < nCells && nextMove >= 0){
        if (map[nextMove] == 0){
            map[a.pos] = 0;
            map[nextMove] = 1;
            a.pos = nextMove;
        }
        else{
            if (a.dir == 1) a.dir = -1;
            else a.dir = 1;
        }
    }
    else{
        if (a.dir == 1) a.dir = -1;
        else a.dir = 1;
    }
    pthread_mutex_unlock(&mutex);
}

void* antRun(void* arg) {
	ant* me = (ant*)arg;
	pthread_mutex_lock(&mutex);
	while(!start){
		pthread_cond_wait(&cond, &mutex);
	}
	pthread_mutex_unlock(&mutex);
	
	while(true){
		move(*me);
	}

}

int main(int argc, char* argv[]) {

	pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);
	setVariables(nAnts,nCells);
	ants = new ant[nAnts];

	for(int i=0; i<nAnts; i++){
		pthread_create(&ants[i].thid, NULL, &antRun, &ants[i]);
		setPosDir(i, ants[i].pos, ants[i].dir);
	}
    init(ants);
	start=true;
    pthread_cond_broadcast(&cond);

    for(int i=0; i<nAnts; i++){
    	pthread_join(ants[i].thid, NULL);
	}
    return 0;
}
