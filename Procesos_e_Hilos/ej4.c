/*
 * Ejercicio 4 - Estacionamiento: 3 plazas, 8 autos (hilos), control con semaforo
 *
 * Compilar: gcc ejercicio4.c -o ejercicio4 -pthread
 * Ejecutar: ./ejercicio4
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define PLAZAS 3
#define AUTOS  8

sem_t plazas;   // semaforo contador: su valor = plazas libres

void *auto_hilo(void *arg) {
    int id = *(int *)arg;

    printf("Auto %d llego y esta esperando una plaza...\n", id);

    sem_wait(&plazas);      // Resta 1. Si el valor es 0, el hilo se BLOQUEA hasta que haya plaza.

    printf("Auto %d estacionado\n", id);
    sleep(2);               // permanece 2 segundos
    printf("Auto %d saliendo\n", id);

    sem_post(&plazas);      // Suma 1: libera la plaza y despierta a un auto que espera.
    return NULL;
}

int main(void) {
    pthread_t hilos[AUTOS];
    int ids[AUTOS];

    // sem_init(semaforo, 0 = compartido entre hilos, valor inicial)
    sem_init(&plazas, 0, PLAZAS);

    for (int i = 0; i < AUTOS; i++) {
        ids[i] = i + 1;     // cada hilo recibe un puntero a SU propio id (no a la variable i)
        pthread_create(&hilos[i], NULL, auto_hilo, &ids[i]);
    }

    for (int i = 0; i < AUTOS; i++)
        pthread_join(hilos[i], NULL);

    sem_destroy(&plazas);
    printf("\nTodos los autos fueron atendidos.\n");
    return 0;
}