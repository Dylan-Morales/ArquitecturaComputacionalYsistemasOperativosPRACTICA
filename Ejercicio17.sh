#!/bin/bash
# Ejercicio 17 - Android-x86 9.0-r2 virtualizado con QEMU
# Uso: ./Ejercicio17.sh install   (primera vez: descarga ISO, crea disco, abre el instalador)
#      ./Ejercicio17.sh run       (arranca Android ya instalado)

DIR=~/android
ISO="$DIR/android-x86_64-9.0-r2.iso"
DISK="$DIR/android.qcow2"
URL="https://downloads.sourceforge.net/project/android-x86/Release%209.0/android-x86_64-9.0-r2.iso"
OPTS="-enable-kvm -m 3072 -smp 2 -cpu host -vga qxl -usb -device usb-tablet"

# WSL: el permiso de /dev/kvm se resetea al apagar
[ -w /dev/kvm ] || sudo chmod 666 /dev/kvm

case "$1" in
  install)
    sudo apt update && sudo apt install -y qemu-system-x86 qemu-utils
    mkdir -p "$DIR"
    [ -f "$ISO" ] || wget "$URL" -O "$ISO"
    [ -f "$DISK" ] || qemu-img create -f qcow2 "$DISK" 16G
    qemu-system-x86_64 $OPTS -hda "$DISK" -cdrom "$ISO" -boot d
    ;;
  run)
    qemu-system-x86_64 $OPTS -hda "$DISK"
    ;;
  *)
    echo "Uso: $0 {install|run}"
    ;;
esac
