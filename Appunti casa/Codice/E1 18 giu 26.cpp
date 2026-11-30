#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#define NUM_SENSORI 10

int periodo_watchdog = 5;        // secondi tra un controllo e l'altro
int timeout_sensore = 3;         // secondi massimi senza aggiornamento

int values[NUM_SENSORI];

// ...
pthread_t timer_sensor[NUM_SENSORI];
bool timeout_refresh[NUM_SENSORI];
bool timeout_expired[NUM_SENSORI];
pthread_mutex_t mutex_timer;
pthread_mutex_t mutex_sensor;

void newValue(int id_sensore, int value)// Qui gestisco la concorrenza sulla scrittura e aggiorno timeout_refresh
{
    pthread_mutex_lock(&mutex_sensor);
    values[id_sensore] = value;
    pthread_mutex_unlock(&mutex_sensor);

    pthread_mutex_lock(&mutex_timer);
    timeout_refresh[id_sensore] = true;
    pthread_mutex_unlock(&mutex_timer);
}

void* sensore(void* arg)
{
    // verra chiamato newValue()
    // ...
}

// Thread watchdog
void* watchdog(void* arg)// Qui controllo ogni tot se è cambiato il valore nel vet di bool
{
    bool err = false;
    while (!err)
    {
        sleep(periodo_watchdog);
        pthread_mutex_lock(&mutex_timer);        
        for (int i=0; i < NUM_SENSORI; i++){
           if (timeout_expired[i]){
            std::cout << "Timeot sensore N " << i
            err=true;
           } 
        }
        pthread_mutex_unlock(&mutex_timer);
    }
    for (int i = 0; i < NUM_SENSORI; i++)
    {
        pthread_join(timer_sensor[i], NULL);
    }
    pthread_mutex_destroy(&mutex_timer);
    pthread_mutex_destroy(&mutex_sensor);
}

void init()
{
    pthread_mutex_init(&mutex_timer, NULL);
    pthread_mutex_init(&mutex_sensor, NULL);
    for (int i=0; i < NUM_SENSORI; i++){
        timeout_refresh[i] = true;
        timeout_expired[i] = false;
        int* id = new int(i);
        *id = i;  // id del sensore
        pthread_create(&timer_sensor[i], NULL, timer, id);
    }
}

void* timer(void* arg)
{
    int id = *(int*)arg;
    while (timeout_refresh[id])
    {
        pthread_mutex_lock(&mutex_timer);
        timeout_refresh[id] = false;
        pthread_mutex_unlock(&mutex_timer);
        sleep(timeout_sensore);
    }
    pthread_mutex_lock(&mutex_timer);
    timeout_expired[id] = true;
    pthread_mutex_unlock(&mutex_timer);
}

int main(int argc, char* argv[])
{
    pthread_t tid_sensori[NUM_SENSORI];
    pthread_t tid_watchdog;
    
    init();
    
    // Creazione thread sensori
    for (int i = 0; i < NUM_SENSORI; i++)
    {
        int* id = new int(i);
        *id = i;  // id del sensore
        pthread_create(&tid_sensori[i], NULL, sensore, id);
    }
    
    // Creazione thread watchdog
    pthread_create(&tid_watchdog, NULL, watchdog, NULL)
    
    for (int i = 0; i < NUM_SENSORI; i++)
    {
        pthread_join(tid_sensori[i], NULL);
    }
    
    pthread_join(tid_watchdog, NULL);
    
    return 0;
}