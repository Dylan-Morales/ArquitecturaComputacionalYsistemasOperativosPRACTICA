/*
 * Ejercicio 1 - Un padre y tres hijos con fork()
 *
 * Compilar: gcc ejercicio1.c -o ejercicio1
 * Ejecutar: ./ejercicio1
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define NUM_HIJOS 3

int main(void) {
    pid_t pids[NUM_HIJOS];   // el padre guarda el PID de cada hijo

    printf("Padre: mi PID es %d\n\n", getpid());
    fflush(stdout);          // vaciar el buffer ANTES de fork (evita salidas duplicadas)

    for (int i = 0; i < NUM_HIJOS; i++) {
        pid_t pid = fork();  // a partir de aqui hay DOS procesos ejecutando este codigo

        if (pid < 0) {
            perror("Error en fork");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) {
            /* ---------- CODIGO DEL HIJO (fork devuelve 0) ---------- */

            // Semilla distinta por proceso; si no, todos sacarian el mismo "azar"
            srand(time(NULL) ^ getpid());
            int segundos = rand() % 3 + 1;     // 1, 2 o 3
            int codigo   = (i + 1) * 10;       // 10, 20, 30 -> codigo distinto por hijo

            printf("Hijo %d: mi PID = %d, el PID de mi padre = %d, dormire %d s\n",
                   i + 1, getpid(), getppid(), segundos);
            fflush(stdout);

            sleep(segundos);
            exit(codigo);   // IMPORTANTE: el hijo termina aqui; si no, seguiria el for y crearia nietos
        }

        /* ---------- CODIGO DEL PADRE (fork devuelve el PID del hijo) ---------- */
        pids[i] = pid;
    }

    printf("\nPadre: esperando a que terminen mis hijos...\n\n");

    // wait() bloquea hasta que UN hijo termina y devuelve su PID.
    // Al llamarlo 3 veces obtenemos los hijos en el orden real en que terminaron.
    for (int k = 1; k <= NUM_HIJOS; k++) {
        int estado;
        pid_t terminado = wait(&estado);

        if (WIFEXITED(estado)) {   // el hijo termino normalmente con exit()
            int num_hijo = 0;
            for (int i = 0; i < NUM_HIJOS; i++)
                if (pids[i] == terminado) num_hijo = i + 1;

            printf("Termino en posicion %d: Hijo %d (PID %d) con codigo de salida %d\n",
                   k, num_hijo, terminado, WEXITSTATUS(estado));
        }
    }
    return 0;
}