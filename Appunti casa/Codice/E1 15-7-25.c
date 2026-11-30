#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#define MAXSIZE 1024  // soglia in numero di interi

/* Struttura che descrive lo stato di una send asincrona */
struct MPI_Request {
    pthread_t       thread;       // thread che esegue la send
    int            *buf;          // buffer interno (solo se bufferizzata)
    int             buffered;     // 1 = ha allocato buf internamente
    int             completed;    // 1 = send terminata
    pthread_mutex_t mutex;
    pthread_cond_t  cond;
};

/* Argomenti passati al thread worker */
typedef struct { // NomeTipo è una scorciatoia: crea un tipo nuovo che si può usare direttamente senza scrivere 
                 // struct ogni volta. Senza typedef dovresti scrivere struct SendArgs ovunque.
    int            *pointer;  // punta ai dati da inviare
    int             dim;
    int             dest;
    struct MPI_Request *req;
} SendArgs;

/* Funzione eseguita dal thread */
static void *send_worker(void *arg) {
    SendArgs *a = (SendArgs *)arg;

    MPI_SSend(a->pointer, a->dim, a->dest);  // bloccante, ma su thread separato

    /* Segnala completamento */
    pthread_mutex_lock(&a->req->mutex);
    a->req->completed = 1;
    pthread_cond_signal(&a->req->cond);
    pthread_mutex_unlock(&a->req->mutex);

    /* Libera il buffer interno se era stato allocato */
    if (a->req->buffered)
        free(a->req->buf);

    free(a);
    return NULL;
}

void MPI_ISend(int *pointer, int dim, int dest, struct MPI_Request *req) {
    /* Inizializza la struttura request */
    req->completed = 0;
    req->buffered  = 0;
    req->buf       = NULL;
    pthread_mutex_init(&req->mutex, NULL);
    pthread_cond_init(&req->cond, NULL);

    SendArgs *args = malloc(sizeof(SendArgs));
    /*  malloc(n): chiede al sistema operativo n byte sull'heap e ritorna il loro indirizzo (un void*). 
        sizeof(SendArgs) calcola automaticamente quanti byte occupa la struct — in questo modo il codice 
        è corretto anche se aggiungi campi alla struct in futuro. 
        Usiamo l'heap perché questa struct deve sopravvivere al ritorno di MPI_ISend: se la allocassimo 
        sullo stack, sparirebbe quando la funzione ritorna e il thread userebbe memoria invalida.*/
    args->dim  = dim;
    args->dest = dest;
    args->req  = req; // req è copiato come puntatore — il thread lavorerà sulla stessa struct del chiamante, non su una copia.

    if (dim <= MAXSIZE) {
        /*
         * Messaggio piccolo → send bufferizzata.
         * Copiamo i dati: il chiamante può riusare/liberare `pointer`
         * immediatamente dopo MPI_ISend, senza aspettare MPI_Wait.
         */
        req->buf      = malloc(dim * sizeof(int));
        req->buffered = 1;
        memcpy(req->buf, pointer, dim * sizeof(int));
        /*  memcpy(dest, src, n): copia esattamente n byte da src a dest, byte per byte. 
            È come una fotocopia dei dati: dopo questa riga req->buf contiene una copia indipendente 
            degli interi originali. 
            Il chiamante può ora fare quello che vuole con il suo array originale senza rischiare di corrompere 
            la send in corso.*/
        args->pointer = req->buf;   // il thread lavora sulla copia
    } else {
        /*
         * Messaggio grande → il buffer NON viene copiato.
         * Il chiamante NON deve toccare `pointer` fino a MPI_Wait!
         * (comportamento analogo alla MPI_ISend reale con grandi messaggi)
         */
        args->pointer = pointer;
    }

    /* Lancia il thread; il chiamante ritorna subito */
    pthread_create(&req->thread, NULL, send_worker, args);
}

void MPI_Wait(struct MPI_Request *req) {
    /* Aspetta che il thread segnali il completamento */
    pthread_mutex_lock(&req->mutex);
    while (!req->completed)
        pthread_cond_wait(&req->cond, &req->mutex);
    pthread_mutex_unlock(&req->mutex);

    /* Join del thread e pulizia */
    pthread_join(req->thread, NULL);
    pthread_mutex_destroy(&req->mutex);
    pthread_cond_destroy(&req->cond);
}