/*
 * Ejercicio 5 - Cuatro procesos con fork() y exec
 *
 *   Proceso 1: imprime "proceso 1"
 *   Proceso 2: ejecuta  ls -l
 *   Proceso 3: ejecuta  touch texto.txt
 *   Proceso 4: ejecuta  cat <este mismo archivo .c>
 *
 * Compilar: gcc ejercicio5.c -o ejercicio5
 * Ejecutar: ./ejercicio5        (ejecutalo desde la carpeta donde esta el .c)
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    for (int i = 1; i <= 4; i++) {
        pid_t pid = fork();

        if (pid < 0) {
            perror("Error en fork");
            exit(EXIT_FAILURE);
        }

        if (pid == 0) {
            /* ---------- HIJO ---------- */
            switch (i) {
                case 1:
                    printf("proceso 1\n");
                    exit(EXIT_SUCCESS);

                case 2:
                    // execlp(programa, argv[0], argv[1], ..., NULL)
                    // La "p" significa que busca el programa en el PATH (como la terminal).
                    execlp("ls", "ls", "-l", NULL);
                    break;

                case 3:
                    execlp("touch", "touch", "texto.txt", NULL);
                    break;

                case 4:
                    // __FILE__ es el nombre de este archivo fuente (lo pone el compilador)
                    execlp("cat", "cat", __FILE__, NULL);
                    break;
            }
            // Si exec() funciona, el hijo se REEMPLAZA por el otro programa y nunca llega aqui.
            // Si llegamos aqui, exec fallo.
            perror("Error en exec");
            exit(EXIT_FAILURE);
        }

        /* ---------- PADRE ---------- */
        // Esperamos a cada hijo antes de crear el siguiente para que
        // la salida salga en orden y no se mezcle (util para las capturas).
        waitpid(pid, NULL, 0);
    }

    printf("\nPadre: los 4 procesos terminaron.\n");
    return 0;
}