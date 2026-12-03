#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define TAM_BUFFER     5    
#define NUM_PRODUCTORES 2
#define NUM_CONSUMIDORES 2
#define ITEMS_POR_HILO 10    

int buffer[TAM_BUFFER];
int entrada = 0;           
int salida  = 0;             

sem_t vacios;            
sem_t llenos;            
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

static void pausa_ms(long ms) {
    struct timespec ts;
    ts.tv_sec = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}

void *productor(void *arg) {
    int id = *(int *)arg;
    unsigned int semilla = (unsigned int)time(NULL) ^ (unsigned int)(id * 7919);

    for (int i = 0; i < ITEMS_POR_HILO; i++) {
        int dato = rand_r(&semilla) % 1000;      

        sem_wait(&vacios);                       
        pthread_mutex_lock(&mutex);            

        buffer[entrada] = dato;
        printf("Productor %d inserto %3d en posicion %d\n", id, dato, entrada);
        fflush(stdout);
        entrada = (entrada + 1) % TAM_BUFFER;

        pthread_mutex_unlock(&mutex);            
        sem_post(&llenos);                    

        pausa_ms(100 + rand_r(&semilla) % 200);
    }
    return NULL;
}

void *consumidor(void *arg) {
    int id = *(int *)arg;
    unsigned int semilla = (unsigned int)time(NULL) ^ (unsigned int)(id * 104729);

    for (int i = 0; i < ITEMS_POR_HILO; i++) {
        sem_wait(&llenos);                      
        pthread_mutex_lock(&mutex);              

        int dato = buffer[salida];
        printf("    Consumidor %d extrajo %3d de posicion %d\n", id, dato, salida);
        fflush(stdout);
        salida = (salida + 1) % TAM_BUFFER;

        pthread_mutex_unlock(&mutex);           
        sem_post(&vacios);                       

        pausa_ms(150 + rand_r(&semilla) % 300);
    }
    return NULL;
}

int main(void) {
    pthread_t prod[NUM_PRODUCTORES], cons[NUM_CONSUMIDORES];
    int id_prod[NUM_PRODUCTORES], id_cons[NUM_CONSUMIDORES];

    sem_init(&vacios, 0, TAM_BUFFER);   
    sem_init(&llenos, 0, 0);            

    for (int i = 0; i < NUM_PRODUCTORES; i++) {
        id_prod[i] = i + 1;
        pthread_create(&prod[i], NULL, productor, &id_prod[i]);
    }
    for (int i = 0; i < NUM_CONSUMIDORES; i++) {
        id_cons[i] = i + 1;
        pthread_create(&cons[i], NULL, consumidor, &id_cons[i]);
    }
    for (int i = 0; i < NUM_PRODUCTORES; i++)
        pthread_join(prod[i], NULL);
    for (int i = 0; i < NUM_CONSUMIDORES; i++)
        pthread_join(cons[i], NULL);

    sem_destroy(&vacios);
    sem_destroy(&llenos);
    pthread_mutex_destroy(&mutex);

    printf("\nFin: se produjeron y consumieron %d datos.\n",
           NUM_PRODUCTORES * ITEMS_POR_HILO);
    return 0;
}