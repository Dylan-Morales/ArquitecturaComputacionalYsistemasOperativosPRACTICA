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
| **18** | `Ejercicio18.sh` / `macOS-Simple-KVM` | Dylan Ariel Morales Su | En progreso |

## Cómo ejecutar el Ejercicio 1 (Procesos padre e hijos)

**Descripción:** un proceso padre crea tres procesos hijos con `fork()`. Cada hijo imprime su propio PID y el de su padre, duerme un tiempo aleatorio entre 1 y 3 segundos y termina con un código de salida distinto (10, 20 y 30). El padre espera a todos con `wait()` e imprime el orden en que finalizaron junto con su código de salida.

gcc -Wall -Wextra Ejercicio1.c -o Ejercicio1
./Ejercicio1

El orden de finalización cambia entre ejecuciones, porque depende del tiempo aleatorio que duerme cada hijo.

## Cómo ejecutar el Ejercicio 2 (Tuberías)

**Descripción:** un proceso padre genera un arreglo de 10 números enteros aleatorios y los envía a un proceso hijo a través de una tubería (`pipe`). El hijo lee los números, calcula el promedio y lo devuelve al padre por una segunda tubería. Finalmente el padre imprime el resultado recibido.

gcc -Wall -Wextra Ejercicio2.c -o Ejercicio2
./Ejercicio2

## Cómo ejecutar el Ejercicio 3 (Números primos con hilos y mutex)

**Descripción:** genera 10 millones de números enteros aleatorios (entre 1 y 10 millones) y cuenta cuántos son primos usando cuatro hilos, cada uno encargado de una cuarta parte del arreglo. Cada hilo cuenta sus primos en una variable local y luego los suma al contador global dentro de una sección crítica protegida con un mutex.

gcc -Wall -Wextra -pthread -O2 Ejercicio3.c -o Ejercicio3
./Ejercicio3

Opcionalmente se puede indicar una semilla (`./Ejercicio3 42`) para obtener siempre el mismo resultado. Puede tardar unos segundos en terminar.

## Cómo ejecutar el Ejercicio 4 (Estacionamiento con semáforo)

**Descripción:** simula un estacionamiento de tres plazas al que intentan entrar ocho autos (hilos) al mismo tiempo. Un semáforo iniciado en 3 controla el acceso: cuando un auto logra entrar imprime `Auto X estacionado`, espera dos segundos y al salir imprime `Auto X saliendo` y libera la plaza.

gcc -Wall -Wextra -pthread Ejercicio4.c -o Ejercicio4
./Ejercicio4

## Cómo ejecutar el Ejercicio 5 (fork y exec)

**Descripción:** crea cuatro procesos con `fork()`. El primero imprime `proceso 1` y los otros tres llaman a `execlp` para ejecutar `ls -l`, `touch texto.txt` y `cat` del propio archivo `.c` del programa. El padre espera a cada hijo antes de crear el siguiente para que la salida salga en orden.

gcc -Wall -Wextra Ejercicio5.c -o Ejercicio5
./Ejercicio5

Debe ejecutarse desde la carpeta donde está `Ejercicio5.c`, ya que `cat` busca el archivo por su nombre. Crea el archivo `texto.txt`, que aparece en el listado de `ls -l` a partir de la segunda ejecución.

## Cómo ejecutar el Ejercicio 6 (Cálculo de pi con la serie de Leibniz)

**Descripción:** calcula una aproximación de π con la serie de Leibniz (arcotangente de 1): π/4 = 1 - 1/3 + 1/5 - 1/7 + ... Reparte mil millones de términos entre cuatro hilos; cada hilo guarda su suma parcial y el programa principal las suma, multiplica por 4 y compara el resultado con el valor real de π.

gcc -Wall -Wextra -pthread -O2 Ejercicio6.c -o Ejercicio6 -lm
./Ejercicio6

Opcionalmente se puede indicar la cantidad de términos (`./Ejercicio6 100000000`). Requiere `-lm` para enlazar la librería matemática.

## Cómo ejecutar el Ejercicio 7 (Procesos e hilos)

**Descripción:** un proceso padre crea dos procesos hijos con `fork()`. El primer hijo crea dos hilos: uno muestra la fecha por consola cada 2 segundos y el otro la escribe en el archivo `fecha.txt` cada 3 segundos. El segundo hijo genera un array de 10 millones de enteros aleatorios y crea dos hilos que buscan un número `x`, introducido por teclado, cada uno en una mitad del array. El programa dura más de 20 segundos.

gcc -Wall -Wextra -pthread Ejercicio7.c -o Ejercicio7
./Ejercicio7

El programa pide el número `x` a buscar (entre 0 y 999999). Al terminar se puede ver el archivo generado con `cat fecha.txt`.

## Cómo ejecutar el Ejercicio 8 (Productor-consumidor)

**Descripción:** implementa un buffer circular de tamaño 5 con dos hilos productores, que generan números aleatorios y los insertan, y dos hilos consumidores, que los extraen y los imprimen. Usa dos semáforos (uno iniciado en 5 y otro en 0) para controlar el flujo, y un mutex que protege la lectura y escritura del buffer.

gcc -Wall -Wextra -pthread Ejercicio8.c -o Ejercicio8
./Ejercicio8

## Cómo ejecutar el Ejercicio 9 (Slotmap genérico)

**Descripción:** optimizador de memoria slotmap genérico con las funciones `insert`, `erase`, `get` y `destroy`, y una función que visualiza el estado interno de la memoria (slots, arreglo denso y lista libre) con colores ANSI. El programa de demostración avanza paso a paso al presionar Enter.

gcc -Wall -Wextra Ejercicio9.c -o Ejercicio9
./Ejercicio9

Se debe ejecutar en una terminal con soporte de colores ANSI, como la de Ubuntu.

## Cómo ejecutar el Ejercicio 10 (zsh / Powerlevel10k / Neovim)

**Descripción:** instala zsh, Neovim, bat, lsd, Oh My Zsh y el tema Powerlevel10k, con los plugins `sudo`, autocompletado de comandos (zsh-autosuggestions) y resaltador de sintaxis (zsh-syntax-highlighting). Define además los alias `cat` (con bat) y `ls` (con lsd).

chmod +x Ejercicio10.sh
./Ejercicio10.sh

Requiere permisos de administrador (`sudo`) y conexión a internet. Al terminar, el último paso es manual: abrir `zsh` y ejecutar `p10k configure`.

## Cómo ejecutar el Ejercicio 11 (Usuarios y grupos)

**Descripción:** crea los grupos `dev`, `design` e `IA` y los 9 usuarios del diagrama del enunciado. Cada usuario tiene como grupo principal el de su recuadro, y `robert0` y `hopeX` pertenecen además a otros grupos. Al final muestra los grupos de cada usuario para comprobar el resultado.

chmod +x Ejercicio11.sh
./Ejercicio11.sh

Requiere `sudo`. El script crea usuarios y grupos en el sistema, por lo que debe ejecutarse en una máquina de pruebas.

## Cómo ejecutar el Ejercicio 12 (Estructura de archivos y permisos)

**Descripción:** crea los grupos y usuarios necesarios y genera, dentro de `~/ejercicio12`, la estructura de directorios y archivos del enunciado (`obj`, `source`, `css`, `html`, `code`, `resource` y `config.rc`). Asigna a cada elemento su propietario, su grupo y sus permisos con `chown` y `chmod`, y agrega el segundo grupo de los archivos que tienen dos mediante ACL. Al final muestra el resultado con `tree`, `find` y `getfacl`.

chmod +x Ejercicio12.sh
./Ejercicio12.sh

Requiere `sudo` y debe ejecutarse en el sistema de archivos de Linux, no en `/mnt/c`, para que `chown` y `chmod` funcionen. También crea usuarios y grupos en el sistema, por lo que debe ejecutarse en una máquina de pruebas.

## Cómo ejecutar el Ejercicio 13 (TTL / SO)

chmod +x ejercicio_13.sh
./ejercicio_13.sh 8.8.8.8

## Cómo ejecutar el Ejercicio 14 (Monitor de criptomonedas con alertas por color)

**Descripción:** consulta precios de criptomonedas mediante `curl` y los procesa con `jq` para mostrar el estado y alertas visuales con colores ANSI según las condiciones configuradas.

chmod +x Ejercicio14.sh
./Ejercicio14.sh

Requiere conexión a internet y tener instalados `curl` y `jq`.

## Cómo ejecutar el Ejercicio 15 (Monitor de uso de RAM con alerta y registro)

**Descripción:** monitorea el porcentaje de uso de memoria RAM del sistema frente a un umbral configurable (por defecto `85%`), identifica el proceso de mayor consumo, guarda el evento en `alerta_ram.log` y pregunta durante 5 segundos (`read -t 5`) si se desea finalizar el proceso con `kill -9`.

chmod +x Ejercicio15.sh
./Ejercicio15.sh

Para probar la alerta cuando el uso de RAM está por debajo del umbral, se puede ajustar temporalmente la variable `UMBRAL` dentro del script y restaurarla luego a `85`.

## Cómo ejecutar el Ejercicio 16 (Virtualización de Windows XP con QEMU)

**Descripción:** utiliza QEMU para crear y ejecutar una máquina virtual de Windows XP SP3 dentro de Ubuntu en WSL. El script comprueba que QEMU esté instalado y que la imagen ISO `Windows_XP_SP3.ISO.iso` se encuentre en el mismo directorio. Si el disco virtual todavía no existe, lo crea con un tamaño de 20 GB en formato QCOW2. Después inicia la máquina virtual con 1 GB de memoria RAM, un procesador, BIOS tradicional, gráficos Cirrus y una tarjeta de red RTL8139.

chmod +x Ejercicio16.sh
./Ejercicio16.sh

La primera ejecución inicia el instalador de Windows XP desde la imagen ISO. Se debe seguir el asistente de instalación y seleccionar el disco virtual creado. Una vez instalado el sistema, el archivo `windowsxp.qcow2` conserva el disco duro virtual y la información del sistema operativo. Para ejecutar el ejercicio se necesita tener QEMU instalado, la ISO en el mismo directorio que el script y soporte gráfico de WSLg para mostrar la ventana de la máquina virtual.

## Cómo ejecutar el Ejercicio 17 (Virtualización de Android con QEMU)

**Descripción:** utiliza QEMU para crear y ejecutar una máquina virtual de Android-x86 9.0-r2 (Android 9) dentro de Ubuntu en WSL. El script tiene dos modos: `install` instala QEMU, descarga la ISO de Android-x86 si todavía no existe, crea un disco virtual de 16 GB en formato QCOW2 e inicia el instalador; `run` arranca el Android ya instalado. La máquina virtual usa 3 GB de memoria RAM, dos procesadores, gráficos QXL y un tablet USB para que el mouse funcione bien dentro de la ventana. La ISO y el disco virtual se guardan en `~/android`.

chmod +x Ejercicio17.sh
./Ejercicio17.sh install
./Ejercicio17.sh run

`install` se ejecuta solo la primera vez. En el instalador de Android-x86 se elige Installation, luego Create/Modify partitions, GPT: No, New, Primary, Bootable, Write (yes) y Quit; después se selecciona `sda1`, se formatea como ext4, se instala GRUB, se deja /system como lectura y escritura y se hace Reboot. Una vez instalado, el archivo `android.qcow2` conserva el sistema y se usa `run` para abrirlo. Se necesita acceso a `/dev/kvm` (el script ajusta el permiso con `sudo`) y soporte gráfico de WSLg para mostrar la ventana de la máquina virtual. La ISO (unos 900 MB) y el disco virtual no se suben al repositorio.

## Cómo ejecutar el Ejercicio 18 (Virtualización de macOS con KVM y QEMU)

**Descripción:** configura y arranca una máquina virtual de macOS en Ubuntu usando KVM/QEMU a partir de `macOS-Simple-KVM`, descargando la imagen base con `jumpstart.sh`, creando un disco virtual en formato `qcow2` (`MyDisk.qcow2`) y ajustando permisos de acceso a `/dev/kvm` y parámetros en `basic.sh`.

chmod +x Ejercicio18.sh
./Ejercicio18.sh

Si lo ejecutaste paso a paso con `macOS-Simple-KVM`, los comandos principales fueron `./jumpstart.sh`, `qemu-img create -f qcow2 MyDisk.qcow2 40G` y `./basic.sh` (previo ajuste de permisos en `/dev/kvm`).
