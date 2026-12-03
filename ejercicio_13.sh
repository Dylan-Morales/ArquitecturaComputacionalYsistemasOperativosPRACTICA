#!/bin/bash

# Verificar que se haya pasado una IP como argumento
if [ -z "$1" ]; then
    echo "Uso: $0 <direccion_ip>"
    exit 1
fi

IP="$1"

# Enviar 1 paquete ping con timeout de 2 segundos y extraer el valor TTL
TTL=$(ping -c 1 -W 2 "$IP" 2>/dev/null | grep -i -o "ttl=[0-9]*" | cut -d'=' -f2)

# Validar si se obtuvo un valor TTL
if [ -z "$TTL" ]; then
    echo "No se pudo obtener respuesta (TTL) de $IP. Verifica la IP o si bloquea ICMP."
    exit 1
fi

echo "IP: $IP | TTL recibido: $TTL"

# Estimar el sistema operativo según el TTL
if [ "$TTL" -le 64 ]; then
    echo "Sistema operativo estimado: Linux / Unix / macOS"
elif [ "$TTL" -le 128 ]; then
    echo "Sistema operativo estimado: Windows"
else
    echo "Sistema operativo estimado: Dispositivo de red / Router / Solaris"
fi
