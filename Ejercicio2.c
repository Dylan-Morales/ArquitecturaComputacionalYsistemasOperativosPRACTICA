/*
 * Ejercicio 2 - Comunicacion padre <-> hijo con DOS tuberias (pipes)
 *
 * Padre --(10 enteros)--> Hijo --(promedio)--> Padre
 *
 * Compilar: gcc ejercicio2.c -o ejercicio2
 * Ejecutar: ./ejercicio2
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

#define N 10

int main(void) {
    // Una tuberia es un par de descriptores: [0] = leer, [1] = escribir
    int tuberia_ph[2];   // padre -> hijo
    int tuberia_hp[2];   // hijo  -> padre

    if (pipe(tuberia_ph) == -1 || pipe(tuberia_hp) == -1) {
        perror("Error creando tuberias");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("Error en fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        /* ================= HIJO ================= */
        // Cerramos los extremos que NO usamos
        close(tuberia_ph[1]);   // el hijo no escribe en padre->hijo
        close(tuberia_hp[0]);   // el hijo no lee de hijo->padre

        int numeros[N];
        ssize_t leidos = read(tuberia_ph[0], numeros, sizeof(numeros));
        if (leidos != sizeof(numeros)) {
            perror("Hijo: error leyendo la tuberia");
            exit(EXIT_FAILURE);
        }

        long suma = 0;
        for (int i = 0; i < N; i++) suma += numeros[i];
        double promedio = (double)suma / N;

        printf("Hijo: recibi %d numeros, suma = %ld, promedio = %.2f\n", N, suma, promedio);

        write(tuberia_hp[1], &promedio, sizeof(promedio));

        close(tuberia_ph[0]);
        close(tuberia_hp[1]);
        exit(EXIT_SUCCESS);
    }

    /* ================= PADRE ================= */
    close(tuberia_ph[0]);   // el padre no lee de padre->hijo
    close(tuberia_hp[1]);   // el padre no escribe en hijo->padre

    srand(time(NULL));
    int numeros[N];
    printf("Padre: enviando los numeros: ");
    for (int i = 0; i < N; i++) {
        numeros[i] = rand() % 100 + 1;   // entre 1 y 100
        printf("%d ", numeros[i]);
    }
    printf("\n");
    fflush(stdout);

    write(tuberia_ph[1], numeros, sizeof(numeros));   // se envia todo el arreglo de una vez
    close(tuberia_ph[1]);

    double resultado;
    if (read(tuberia_hp[0], &resultado, sizeof(resultado)) != sizeof(resultado)) {
        perror("Padre: error leyendo la tuberia");
        exit(EXIT_FAILURE);
    }
    close(tuberia_hp[0]);

    wait(NULL);   // esperamos al hijo para no dejar un proceso "zombie"
    printf("Padre: el promedio recibido del hijo es %.2f\n", resultado);
    return 0;
}