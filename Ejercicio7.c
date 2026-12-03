#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/wait.h>

#define DURACION   22              
#define TAM_ARRAY  10000000        
#define MAX_VALOR  1000000         
#define ARCHIVO    "fecha.txt"

static void fecha_actual(char *buf, size_t n) {
    time_t t = time(NULL);
    struct tm tm_local;
    localtime_r(&t, &tm_local);
    strftime(buf, n, "%Y-%m-%d %H:%M:%S", &tm_local);
}

static time_t fin_hijo1;   

void *hilo_fecha_consola(void *arg) {
    (void)arg;
    char buf[64];
    while (time(NULL) < fin_hijo1) {
        fecha_actual(buf, sizeof(buf));
        printf("[Hijo 1 - consola] Fecha: %s\n", buf);
        fflush(stdout);
        sleep(2);
    }
    return NULL;
}

void *hilo_fecha_archivo(void *arg) {
    (void)arg;
    char buf[64];
    FILE *f = fopen(ARCHIVO, "w");
    if (f == NULL) {
        perror("No se pudo abrir fecha.txt");
        return NULL;
    }
    while (time(NULL) < fin_hijo1) {
        fecha_actual(buf, sizeof(buf));
        fprintf(f, "Fecha: %s\n", buf);
        fflush(f);                     
        sleep(3);
    }
    fclose(f);
    return NULL;
}
void proceso_hijo1(void) {
    pthread_t h1, h2;
    fin_hijo1 = time(NULL) + DURACION;

    pthread_create(&h1, NULL, hilo_fecha_consola, NULL);
    pthread_create(&h2, NULL, hilo_fecha_archivo, NULL);

    pthread_join(h1, NULL);
    pthread_join(h2, NULL);
    printf("[Hijo 1] Terminado (PID %d)\n", getpid());
}
typedef struct {
    int id;
    const int *arreglo;
    long inicio;      
    long fin;       
    int x;          
    long encontrados;  
    long primera_pos;  
} DatosBusqueda;

void *hilo_busqueda(void *arg) {
    DatosBusqueda *d = (DatosBusqueda *)arg;
    d->encontrados = 0;
    d->primera_pos = -1;

    for (long i = d->inicio; i < d->fin; i++) {
        if (d->arreglo[i] == d->x) {
            if (d->primera_pos == -1)
                d->primera_pos = i;
            d->encontrados++;
        }
    }
    return NULL;
}

void proceso_hijo2(int x) {
    time_t inicio = time(NULL);

    int *arreglo = malloc(sizeof(int) * (size_t)TAM_ARRAY);
    if (arreglo == NULL) {
        perror("malloc");
        exit(1);
    }

    srand((unsigned)(time(NULL) ^ getpid()));
    for (long i = 0; i < TAM_ARRAY; i++)
        arreglo[i] = rand() % MAX_VALOR;

    printf("[Hijo 2] Array de %d enteros generado. Buscando x = %d...\n",
           TAM_ARRAY, x);
    fflush(stdout);

    pthread_t h[2];
    DatosBusqueda d[2];
    long mitad = TAM_ARRAY / 2;

    for (int i = 0; i < 2; i++) {
        d[i].id = i + 1;
        d[i].arreglo = arreglo;
        d[i].inicio = i * mitad;
        d[i].fin = (i == 1) ? TAM_ARRAY : (i + 1) * mitad;
        d[i].x = x;
        pthread_create(&h[i], NULL, hilo_busqueda, &d[i]);
    }

    long total = 0;
    for (int i = 0; i < 2; i++) {
        pthread_join(h[i], NULL);
        if (d[i].encontrados > 0)
            printf("[Hijo 2 - hilo %d] Encontrado %ld vez/veces (primera posicion: %ld)\n",
                   d[i].id, d[i].encontrados, d[i].primera_pos);
        else
            printf("[Hijo 2 - hilo %d] No encontro el numero en su mitad\n", d[i].id);
        total += d[i].encontrados;
    }

    if (total > 0)
        printf("[Hijo 2] El numero %d aparece %ld veces en total.\n", x, total);
    else
        printf("[Hijo 2] El numero %d NO esta en el array.\n", x);
    fflush(stdout);

    free(arreglo);

    long restante = DURACION - (long)(time(NULL) - inicio);
    if (restante > 0)
        sleep((unsigned)restante);

    printf("[Hijo 2] Terminado (PID %d)\n", getpid());
}

int main(void) {
    int x;

    printf("Ingrese el numero x a buscar (0 a %d): ", MAX_VALOR - 1);
    fflush(stdout);
    if (scanf("%d", &x) != 1) {
        fprintf(stderr, "Entrada invalida.\n");
        return 1;
    }
    time_t inicio = time(NULL);

    pid_t pid1 = fork();
    if (pid1 < 0) {
        perror("fork");
        return 1;
    }
    if (pid1 == 0) {          
        proceso_hijo1();
        exit(0);
    }

    pid_t pid2 = fork();
    if (pid2 < 0) {
        perror("fork");
        return 1;
    }
    if (pid2 == 0) {         
        proceso_hijo2(x);
        exit(0);
    }

    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);

    printf("[Padre] Ambos hijos terminaron. Duracion total: %ld segundos.\n",
           (long)(time(NULL) - inicio));
    return 0;
}