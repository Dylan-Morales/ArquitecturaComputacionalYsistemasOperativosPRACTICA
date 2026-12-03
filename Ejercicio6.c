/*
 * Ejercicio 6 - Calcular pi con la serie de Leibniz usando 4 hilos
 *
 * arctan(1) = pi/4 = 1 - 1/3 + 1/5 - 1/7 + 1/9 - ...
 *           = suma de (-1)^k / (2k+1)   para k = 0, 1, 2, ...
 *  =>  pi = 4 * (esa suma)
 *
 * Compilar: gcc ejercicio6.c -o ejercicio6 -pthread -lm -O2
 * Ejecutar: ./ejercicio6              (1,000,000,000 de terminos)
 *           ./ejercicio6 100000000    (otra cantidad de terminos)
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define NUM_HILOS 4

typedef struct {
    int id;
    long inicio;    // primer k que le toca al hilo
    long fin;       // ultimo k (no incluido)
    double suma;    // resultado parcial de ESTE hilo
} Tarea;

void *calcular_parcial(void *arg) {
    Tarea *t = (Tarea *)arg;
    double suma = 0.0;

    for (long k = t->inicio; k < t->fin; k++) {
        double termino = 1.0 / (2.0 * k + 1.0);
        suma += (k % 2 == 0) ? termino : -termino;   // signo alterno: +, -, +, -...
    }

    // Cada hilo escribe en SU PROPIA estructura, asi que no hace falta mutex.
    t->suma = suma;
    return NULL;
}

int main(int argc, char *argv[]) {
    long n = (argc > 1) ? atol(argv[1]) : 1000000000L;

    pthread_t hilos[NUM_HILOS];
    Tarea tareas[NUM_HILOS];
    long por_hilo = n / NUM_HILOS;

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    for (int i = 0; i < NUM_HILOS; i++) {
        tareas[i].id = i + 1;
        tareas[i].inicio = i * por_hilo;
        tareas[i].fin = (i == NUM_HILOS - 1) ? n : (i + 1) * por_hilo;
        pthread_create(&hilos[i], NULL, calcular_parcial, &tareas[i]);
    }

    double total = 0.0;
    for (int i = 0; i < NUM_HILOS; i++) {
        pthread_join(hilos[i], NULL);
        printf("Hilo %d: k en [%ld, %ld) -> suma parcial = %.10f\n",
               tareas[i].id, tareas[i].inicio, tareas[i].fin, tareas[i].suma);
        total += tareas[i].suma;
    }

    double pi = 4.0 * total;

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double seg = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;

    printf("\nTerminos usados : %ld\n", n);
    printf("pi aproximado   : %.10f\n", pi);
    printf("pi real (M_PI)  : %.10f\n", M_PI);
    printf("Error           : %.10f\n", fabs(pi - M_PI));
    printf("Tiempo          : %.2f segundos\n", seg);
    return 0;
}