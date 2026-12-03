#!/bin/bash

# Ejercicio 16: Virtualización de Windows XP con QEMU
# Ejecutar este script desde el directorio donde se encuentra la ISO.

set -e

ISO="Windows_XP_SP3.ISO.iso"
DISCO="windowsxp.qcow2"
RAM="1024"
CPU="1"

# Comprobar que QEMU está instalado.
if ! command -v qemu-system-i386 >/dev/null 2>&1; then
    echo "Error: qemu-system-i386 no está instalado."
    echo "Instala QEMU con: sudo apt update && sudo apt install qemu-system-x86 qemu-utils"
    exit 1
fi

if ! command -v qemu-img >/dev/null 2>&1; then
    echo "Error: qemu-img no está instalado."
    echo "Instala QEMU con: sudo apt update && sudo apt install qemu-system-x86 qemu-utils"
    exit 1
fi

# Comprobar que la ISO está en el mismo directorio que este script.
if [ ! -f "$ISO" ]; then
    echo "Error: no se encontró la imagen $ISO."
    echo "Coloca la ISO en el mismo directorio que Ejercicio16.sh."
    exit 1
fi

# Crear el disco virtual solamente si todavía no existe.
if [ ! -f "$DISCO" ]; then
    echo "Creando disco duro virtual de 20 GB..."
    qemu-img create -f qcow2 "$DISCO" 20G
else
    echo "Se utilizará el disco virtual existente: $DISCO"
fi

echo "Iniciando la máquina virtual de Windows XP..."

qemu-system-i386 \
    -machine pc \
    -m "$RAM" \
    -smp "$CPU" \
    -cpu qemu32 \
    -drive "file=$DISCO,format=qcow2,if=ide" \
    -cdrom "$ISO" \
    -boot order=d \
    -vga cirrus \
    -nic user,model=rtl8139 \
    -display gtk
