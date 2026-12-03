#!/bin/bash

if [ "$#" -lt 2 ]; then
    echo "Uso: $0 <bitcoin|ethereum> <cantidad>"
    echo "Ejemplo: $0 bitcoin 0.5"
    exit 1
fi

MONEDA=$(echo "$1" | tr '[:upper:]' '[:lower:]')
CANTIDAD="$2"

if [ "$MONEDA" != "bitcoin" ] && [ "$MONEDA" != "ethereum" ]; then
    echo "Error: solo se admite 'bitcoin' o 'ethereum'."
    exit 1
fi

VERDE="\033[0;32m"
ROJO="\033[0;31m"
RESET="\033[0m"

PRECIO_ANTERIOR=""

echo "Monitoreando $MONEDA (cantidad: $CANTIDAD) cada 10 segundos... (Ctrl + C para detener)"

while true; do
    PRECIO_ACTUAL=$(curl -s "https://api.coingecko.com/api/v3/simple/price?ids=${MONEDA}&vs_currencies=usd" | jq -r ".${MONEDA}.usd")

    if [ -z "$PRECIO_ACTUAL" ] || [ "$PRECIO_ACTUAL" = "null" ]; then
        echo "No se pudo obtener el precio actual. Reintentando en 10 segundos..."
        sleep 10
        continue
    fi

    VALOR_TOTAL=$(awk -v p="$PRECIO_ACTUAL" -v c="$CANTIDAD" 'BEGIN { printf "%.2f", p * c }')
    HORA=$(date "+%H:%M:%S")

    if [ -z "$PRECIO_ANTERIOR" ]; then
        echo "[$HORA] $MONEDA | Precio USD: \$$PRECIO_ACTUAL | Total ($CANTIDAD): \$$VALOR_TOTAL"
    else
        SUBIO=$(awk -v act="$PRECIO_ACTUAL" -v ant="$PRECIO_ANTERIOR" 'BEGIN { print (act > ant) ? 1 : 0 }')
        BAJO=$(awk -v act="$PRECIO_ACTUAL" -v ant="$PRECIO_ANTERIOR" 'BEGIN { print (act < ant) ? 1 : 0 }')

        if [ "$SUBIO" -eq 1 ]; then
            echo -e "[$HORA] ${VERDE}$MONEDA SUBIO | Precio USD: \$$PRECIO_ACTUAL | Total ($CANTIDAD): \$$VALOR_TOTAL${RESET}"
        elif [ "$BAJO" -eq 1 ]; then
            echo -e "[$HORA] ${ROJO}$MONEDA BAJO | Precio USD: \$$PRECIO_ACTUAL | Total ($CANTIDAD): \$$VALOR_TOTAL${RESET}"
        else
            echo "[$HORA] $MONEDA SIN CAMBIO | Precio USD: \$$PRECIO_ACTUAL | Total ($CANTIDAD): \$$VALOR_TOTAL"
        fi
    fi

    PRECIO_ANTERIOR="$PRECIO_ACTUAL"
    sleep 10
done
