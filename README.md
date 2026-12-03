# Trabajo Práctico Grupal - SIS-133 (Arquitectura Computacional y Sistemas Operativos)

Repositorio modelo del grupo para los códigos y prácticas de la materia en Linux.

## Integrantes del Grupo
- Alejandro García Salazar
- Abner Andre Ayllon Antezana
- Dylan Ariel Morales Su

## Estado de los Ejercicios

| Ejercicio | Archivo / Carpeta | Responsable | Estado |
| :--- | :--- | :--- | :--- |
| **1** | `Ejercicio1.c` | Alejandro García Salazar | Subido |
| **2** | `Ejercicio2.c` | Alejandro García Salazar | Subido |
| **3** | `Ejercicio3.c` | Alejandro García Salazar | Subido |
| **4** | `Ejercicio4.c` | Alejandro García Salazar | Subido |
| **5** | `Ejercicio5.c` | Alejandro García Salazar | Subido |
| **6** | `Ejercicio6.c` | Alejandro García Salazar | Subido |
| **7** | `Ejercicio7.c` | Abner Andre Ayllon Antezana | Subido |
| **8** | `Ejercicio8.c` | Abner Andre Ayllon Antezana | Subido |
| **9** | `Ejercicio9.c` | Abner Andre Ayllon Antezana | Subido |
| **10** | `Ejercicio10.sh` | Abner Andre Ayllon Antezana | Subido |
| **11** | `Ejercicio11.sh` | Abner Andre Ayllon Antezana | Subido |
| **12** | `Ejercicio12.sh` | Abner Andre Ayllon Antezana | Subido |
| **13** | `ejercicio_13.sh` | Dylan Ariel Morales Su | Subido |
| **14** | `Ejercicio14.sh` | Dylan Ariel Morales Su | Subido |
| **15** | `Ejercicio15.sh` | Dylan Ariel Morales Su | Subido |
| **16** | `Ejercicio16.sh` | Abner Andre Ayllon Antezana | Subido |
| **17** | `Ejercicio17.sh` | Alejandro García Salazar | Subido |
| **18** | `Ejercicio18.sh` | Dylan Ariel Morales Su | Subido |

## Cómo ejecutar el Ejercicio 1 (Procesos padre e hijos)

**Descripción:** un proceso padre crea tres procesos hijos con `fork()`. Cada hijo imprime su propio PID y el de su padre, duerme un tiempo aleatorio entre 1 y 3 segundos y termina con un código de salida distinto (10, 20 y 30). El padre espera a todos con `wait()` e imprime el orden en que finalizaron junto con su código de salida.

```bash
gcc -Wall -Wextra Ejercicio1.c -o Ejercicio1
./Ejercicio1
