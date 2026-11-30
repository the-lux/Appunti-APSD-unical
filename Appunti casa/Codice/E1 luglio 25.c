#define mainThreads 2
#define maxThreads 2
#define numTasks 8

struct task {
	//do not modify!!!
	int id;
	void doJob()
};

task tasks[numTasks];

void init(task* v){}

// Argomento passato a ogni sotto-thread
struct subTaskArg {
    task* t;
};

void* runSubTask(void* arg) {
    subTaskArg* a = (subTaskArg*)arg;
    a->t->doJob();
    delete a;
    return NULL;
}

struct mainThreadInfo {
	pthread_t subThreads[maxThreads];   // pool di thread secondari
    int       activeCount; 
};

void initMainThread(mainThreadInfo* info) {
	info->activeCount = 0;
}

void executeTask(task* t, mainThreadInfo* info ) {
	// Lancia il task su un sotto-thread nel batch corrente
    subTaskArg* arg = new subTaskArg;
    arg->t = t;

    pthread_create(
        &info->subThreads[info->activeCount],
        NULL,
        &runSubTask,
        arg
    );
    info->activeCount++;

    // Se il batch è pieno, aspetta tutti i sotto-thread prima di continuare
    if (info->activeCount == maxThreads) {
        for (int i = 0; i < maxThreads; i++) {
            pthread_join(info->subThreads[i], NULL);
        }
        info->activeCount = 0;
    }
}

void endMainThread(mainThreadInfo* info) {
    // Aspetta eventuali sotto-thread dell'ultimo batch incompleto
    for (int i = 0; i < info->activeCount; i++) {
        pthread_join(info->subThreads[i], NULL);
    }
    info->activeCount = 0;
}

void* run(void* arg)
{
	int i = *(int*)arg;
	int start=i*numTasks/mainThreads;
	int end=(i+1)*numTasks/mainThreads;
	
	mainThreadInfo info = {i,start,end};
	initMainThread(&info);// creo e inizializzo ogni figlio 
	
	for (i = start; i < end; i++)
		executeTask(&tasks[i],&info);//Divido e distribuisco il lavoro
	
	endMainThread(&info); //Distruggo tutti i figli e mutex
	delete (int*)arg;
	
	return NULL;
}

int main(int argc, char* argv[])
{
	pthread_t pth[mainThreads];
	init(tasks);
	
	for (int i = 0; i < mainThreads; i++) {
		int* p=new int;
		*p=i;
		pthread_create(&pth[i], NULL, &run, p);
	}
	
	for (int i = 0; i < mainThreads; i++)
		pthread_join(pth[i], NULL);
	
	return 0;
}