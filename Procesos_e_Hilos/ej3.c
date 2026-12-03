/*
 * Ejercicio 3 - Contar primos entre 10 millones de enteros aleatorios (4 hilos + mutex)
 *
 * Compilar: gcc ejercicio3.c -o ejercicio3 -pthread -O2
 * Ejecutar: ./ejercicio3            (semilla aleatoria)
 *           ./ejercicio3 42         (semilla fija, resultado reproducible)
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define CANTIDAD   10000000   // 10 millones de numeros
#define NUM_HILOS  4
#define MAX_VALOR  10000000   // los numeros estaran entre 1 y 10 millones

/* ---- Variables GLOBALES compartidas por todos los hilos ---- */
int *numeros;                                   // el arreglo con los 10 millones de numeros
long total_primos = 0;                          // contador global (SECCION CRITICA)
pthread_mutex_t mutex_total = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int id;
    long inicio;   // primer indice que le toca al hilo
    long fin;      // indice final (no incluido)
} Rango;

// Division por tentativa: probamos divisores impares hasta la raiz cuadrada
int es_primo(int n) {
    if (n < 2) return 0;
    if (n < 4) return 1;          // 2 y 3
    if (n % 2 == 0) return 0;
    for (long d = 3; d * d <= n; d += 2)
        if (n % d == 0) return 0;
    return 1;
}

void *contar_primos(void *arg) {
    Rango *r = (Rango *)arg;
    long locales = 0;             // contador PRIVADO del hilo (no necesita proteccion)

    for (long i = r->inicio; i < r->fin; i++)
        if (es_primo(numeros[i])) locales++;

    printf("Hilo %d: reviso [%ld, %ld) y encontro %ld primos\n",
           r->id, r->inicio, r->fin, locales);

    /* ---- SECCION CRITICA ----
     * total_primos += locales NO es una operacion atomica (leer, sumar, escribir).
     * Si dos hilos lo hacen a la vez, se pierden sumas. El mutex deja pasar de a uno.
     */
    pthread_mutex_lock(&mutex_total);
    total_primos += locales;
    pthread_mutex_unlock(&mutex_total);

    return NULL;
}

int main(int argc, char *argv[]) {
    unsigned int semilla = (argc > 1) ? (unsigned int)atoi(argv[1]) : (unsigned int)time(NULL);
    srand(semilla);
    printf("Semilla: %u\n", semilla);

    numeros = malloc(sizeof(int) * CANTIDAD);
    if (numeros == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    // Se generan en el hilo principal: rand() no esta pensado para usarse en paralelo
    for (long i = 0; i < CANTIDAD; i++)
        numeros[i] = rand() % MAX_VALOR + 1;

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);

    pthread_t hilos[NUM_HILOS];
    Rango rangos[NUM_HILOS];
    long por_hilo = CANTIDAD / NUM_HILOS;

    for (int i = 0; i < NUM_HILOS; i++) {
        rangos[i].id = i + 1;
        rangos[i].inicio = i * por_hilo;
        rangos[i].fin = (i == NUM_HILOS - 1) ? CANTIDAD : (i + 1) * por_hilo;
        pthread_create(&hilos[i], NULL, contar_primos, &rangos[i]);
    }

    for (int i = 0; i < NUM_HILOS; i++)
        pthread_join(hilos[i], NULL);     // esperar a que todos terminen

    clock_gettime(CLOCK_MONOTONIC, &t1);
    double seg = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;

    printf("\nTotal de primos entre %d numeros aleatorios: %ld\n", CANTIDAD, total_primos);
    printf("Tiempo con %d hilos: %.2f segundos\n", NUM_HILOS, seg);

    pthread_mutex_destroy(&mutex_total);
    free(numeros);
    return 0;
}