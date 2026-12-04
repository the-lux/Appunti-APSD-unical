# Pthread
Si vuole simulare il movimento di formiche lungo un percorso unidimensionale. Si immagini che le formiche siano all’interno di celle di un array (**ogni cella può contenere al massimo 1 formica**), come nella seguente figura:  

![[image-4.png]]

Ogni formica ha una posizione ed una direzione iniziale (destra o sinistra) e procede lungo tale direzione una cella per volta. Ogni volta che una formica si “scontra” con l’estremitá sinistra o destra o con un’altra formica cambia la sua direzione.

Si consideri il seguente codice nel quale ogni formica è associata ad un diverso thread:

Le funzioni setVariables() e setPosDir() servono per il setup iniziale, ovvero stabilire quante formiche e quante celle ci sono, e la posizione e la direzione iniziale di ciascuna formica. Si consideri tali funzioni come giá implementate. In pratica, prima dell’invocazione della funzione init() nel main(), l’array ants conterrá le informazioni di tutte le formiche (la posizione , la direzione iniziale e l’id del thread associato). Implementare le funzioni init() e move() (ed eventuali dichiarazioni di variabili) in modo da riprodurre il movimento delle formiche sopradescritto. La condition cond e la mutex mutex (insieme alla variabile booleana start), presenti nel codice, servono per garantire che i thread partano tutti solo dopo che l’inizializzazione è terminata. (Suggerimento: prestare particolare attenzione al caso in cui 2 formiche “competano” per occupare la stessa cella) 

```c
struct ant{
	int pos; 
	int dir; 
	pthread_t thid;
};

ant* ants;
int nAnts;
int nCells;
pthread_cond_t cond;
pthread_mutex_t mutex;
bool start=false;

...


void init(){
	...
}

void move(ant& a){
	...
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
    init();
	start=true;
    	pthread_cond_broadcast(&cond);
    	for(int i=0; i<nAnts; i++){
    		pthread_join(ants[i].thid, NULL);
	}
    return 0;
}

```

Soluzione:
[[E-learning.c]]

# MPI
Si vuole simulare il movimento di formiche lungo un percorso unidimensionale. Si immagini che le formiche siano all’interno di celle di un array (**ogni cella può contenere al massimo 1 formica**), come nella seguente figura:  

Ogni formica ha una posizione ed una direzione iniziale (destra o sinistra) e procede lungo tale direzione una cella per volta. Ogni volta che una formica si “scontra” con l’estremitá sinistra o destra dell’array, o si scontra con un’altra formica, cambia la sua direzione. Di seguito una possibile implementazione non parallela che riproduce il comportamento sopradescritto:

Le funzioni setVariables() e  setPosDir() (omesse per brevitá ) servono per  il setup iniziale, ovvero stabilire quante formiche e quante celle  ci sono, e la posizione e la direzione iniziale di ciascuna formica. In pratica, prima dell’invocazione della funzione init(), nel main(), l’array ants conterrá   le informazioni di tutte le formiche (ovvero la posizione e la direzione iniziale).

Modificare il codice riportato in modo da realizzare una versione parallela in MPI, nella quale l’array contenente le formiche è suddiviso tra i vari processi MPI che dovranno gestire la loro porzione dell’array e le formiche ivi contenute (le formiche muovendosi possono passare da un processo all’altro).

In particolare si richiede l’implementazione delle funzioni init() e move()  (ed eventuali dichiarazioni di variabili). Si aggiungano, inoltre, le inizializzazioni MPI necessarie all’inizio del main() (ovvero prima dell’invocazione della funzione setVariables()).