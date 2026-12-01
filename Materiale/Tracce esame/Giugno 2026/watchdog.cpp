#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_SENSORI 4
int periodo_watchdog = 5;     // secondi tra un controllo e l'altro
int timeout_sensore = 10;     // secondi massimi senza aggiornamento


int values[NUM_SENSORI];
unsigned int ultimo_tick[NUM_SENSORI];
unsigned int tick_corrente = 0;
pthread_mutex_t mutex;
int running = 1;

// Funzione chiamata dal sensore per aggiornare valore e timestamp (tick)
void newValue(int id_sensore, int value) {
    pthread_mutex_lock(&mutex);
    values[id_sensore] = value;
    ultimo_tick[id_sensore] = tick_corrente;
    pthread_mutex_unlock(&mutex);
}

// Thread sensore
void* sensore(void* arg) {
    int id = *(int*)arg;
    delete (int*)arg;

    while (running) {
        int valore = rand() % 100;
        newValue(id, valore);
        printf("Sensore %d ha prodotto %d\n", id, valore);

        // Il sensore dorme un tempo casuale tra 1 e (timeout_sensore + 5)
        // per simulare sia aggiornamenti rapidi che lenti
        int pausa = (rand() % (timeout_sensore + 5)) + 1;
        sleep(pausa);
    }
    return NULL;
}

// Thread watchdog
void* watchdog(void* arg) {
    while (running) {
        sleep(periodo_watchdog);

        pthread_mutex_lock(&mutex);
        tick_corrente++;   // ogni risveglio corrisponde a un nuovo tick

        for (int i = 0; i < NUM_SENSORI; i++) {
            int diff_tick = tick_corrente - ultimo_tick[i];
            // Allarme se il tempo trascorso supera il timeout
            if (diff_tick * periodo_watchdog > timeout_sensore) {
                printf("ALLARME: Sensore %d non ha prodotto nuovi valori "
                       "negli ultimi %d secondi (trascorsi %u sec)\n",
                       i, timeout_sensore, diff_tick * periodo_watchdog);
            }
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void init(){
    pthread_mutex_init(&mutex, NULL);

    // Inizializza i tick al valore corrente (0) per evitare falsi allarmi all'avvio
    for (int i = 0; i < NUM_SENSORI; i++) {
        values[i] = 0;
        ultimo_tick[i] = 0;
    }
}

int main(int argc, char* argv[]) {
    
    pthread_t tid_sensori[NUM_SENSORI];
    pthread_t tid_watchdog;

    init();
    // Creazione thread sensori
    for (int i = 0; i < NUM_SENSORI; i++) {
        int* id = new int(i);
        *id = i; // id del sensore
        pthread_create(&tid_sensori[i], NULL, sensore, id); 
    }

    // Creazione thread watchdog
    if (pthread_create(&tid_watchdog, NULL, watchdog, NULL) != 0) {
        perror("pthread_create watchdog");
        exit(1);
    }

    // Esecuzione per 60 secondi (simulazione)
    sleep(60);
    running = 0;                         // termina i thread

    // Attesa della terminazione
    for (int i = 0; i < NUM_SENSORI; i++) {
        pthread_join(tid_sensori[i], NULL);
    }
    pthread_join(tid_watchdog, NULL);

    pthread_mutex_destroy(&mutex);
    return 0;
}