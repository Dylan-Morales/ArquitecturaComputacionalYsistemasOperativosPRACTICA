# Trabajo Práctico Grupal - SIS-133 (Arquitectura Computacional y Sistemas Operativos)

Repositorio modelo del grupo para los códigos y prácticas de la materia en Linux.

## Integrantes del Grupo
* Alejandro García Salazar
* Abner Andre Ayllon Antezana
* Dylan Ariel Morales Su

## Estado de los Ejercicios

| Ejercicio | Archivo / Carpeta | Responsable | Estado |
| :--- | :--- | :--- | :--- |
| **1–6** | — | — | — |
| **7** | `Ejercicio7.c` | Abner Andre Ayllon Antezana | Subido |
| **8** | `Ejercicio8.c` | Abner Andre Ayllon Antezana | Subido |
| **9** | `Ejercicio9.c` | Abner Andre Ayllon Antezana | Subido |
| **10** | `Ejercicio10.sh` | Abner Andre Ayllon Antezana | Subido |
| **11** | `Ejercicio11.sh` | Abner Andre Ayllon Antezana | Subido |
| **12** | `Ejercicio12.sh` | Abner Andre Ayllon Antezana | Subido |
| **13** | `ejercicio_13.sh` | Dylan Ariel Morales Su | Subido |
| **14–18** | — | — | — |

## Cómo ejecutar el Ejercicio 7 (Procesos e hilos)

**Descripción:** un proceso padre crea dos procesos hijos con `fork()`. El primer hijo crea dos hilos: uno muestra la fecha por consola cada 2 segundos y el otro la escribe en el archivo `fecha.txt` cada 3 segundos. El segundo hijo genera un array de 10 millones de enteros aleatorios y crea dos hilos que buscan un número `x`, introducido por teclado, cada uno en una mitad del array. El programa dura más de 20 segundos.

```bash
gcc -Wall -Wextra -pthread Ejercicio7.c -o Ejercicio7
./Ejercicio7
```

El programa pide el número `x` a buscar (entre 0 y 999999). Al terminar se puede ver el archivo generado con `cat fecha.txt`.

## Cómo ejecutar el Ejercicio 8 (Productor-consumidor)

**Descripción:** implementa un buffer circular de tamaño 5 con dos hilos productores, que generan números aleatorios y los insertan, y dos hilos consumidores, que los extraen y los imprimen. Usa dos semáforos (uno iniciado en 5 y otro en 0) para controlar el flujo, y un mutex que protege la lectura y escritura del buffer.

```bash
gcc -Wall -Wextra -pthread Ejercicio8.c -o Ejercicio8
./Ejercicio8
```

## Cómo ejecutar el Ejercicio 9 (Slotmap genérico)

**Descripción:** optimizador de memoria slotmap genérico con las funciones `insert`, `erase`, `get` y `destroy`, y una función que visualiza el estado interno de la memoria (slots, arreglo denso y lista libre) con colores ANSI. El programa de demostración avanza paso a paso al presionar Enter.

```bash
gcc -Wall -Wextra Ejercicio9.c -o Ejercicio9
./Ejercicio9
```

Se debe ejecutar en una terminal con soporte de colores ANSI, como la de Ubuntu.

## Cómo ejecutar el Ejercicio 10 (zsh / Powerlevel10k / Neovim)

**Descripción:** instala zsh, Neovim, bat, lsd, Oh My Zsh y el tema Powerlevel10k, con los plugins `sudo`, autocompletado de comandos (zsh-autosuggestions) y resaltador de sintaxis (zsh-syntax-highlighting). Define además los alias `cat` (con bat) y `ls` (con lsd).

```bash
chmod +x Ejercicio10.sh
./Ejercicio10.sh
```

Requiere permisos de administrador (`sudo`) y conexión a internet. Al terminar, el último paso es manual: abrir `zsh` y ejecutar `p10k configure`.

## Cómo ejecutar el Ejercicio 11 (Usuarios y grupos)

**Descripción:** crea los grupos `dev`, `design` e `IA` y los 9 usuarios del diagrama del enunciado. Cada usuario tiene como grupo principal el de su recuadro, y `robert0` y `hopeX` pertenecen además a otros grupos. Al final muestra los grupos de cada usuario para comprobar el resultado.

```bash
chmod +x Ejercicio11.sh
./Ejercicio11.sh
```

Requiere `sudo`. El script crea usuarios y grupos en el sistema, por lo que debe ejecutarse en una máquina de pruebas.

## Cómo ejecutar el Ejercicio 12 (Estructura de archivos y permisos)

**Descripción:** crea los grupos y usuarios necesarios y genera, dentro de `~/ejercicio12`, la estructura de directorios y archivos del enunciado (`obj`, `source`, `css`, `html`, `code`, `resource` y `config.rc`). Asigna a cada elemento su propietario, su grupo y sus permisos con `chown` y `chmod`, y agrega el segundo grupo de los archivos que tienen dos mediante ACL. Al final muestra el resultado con `tree`, `find` y `getfacl`.

```bash
chmod +x Ejercicio12.sh
./Ejercicio12.sh
```

Requiere `sudo` y debe ejecutarse en el sistema de archivos de Linux, no en `/mnt/c`, para que `chown` y `chmod` funcionen. También crea usuarios y grupos en el sistema, por lo que debe ejecutarse en una máquina de pruebas.

## Cómo ejecutar el Ejercicio 13 (TTL / SO)

```bash
chmod +x ejercicio_13.sh
./ejercicio_13.sh 8.8.8.8
```
