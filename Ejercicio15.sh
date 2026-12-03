#!/bin/bash

UMBRAL=85
LOG_FILE="alerta_ram.log"

# Procesos críticos comunes que no se deben matar automáticamente
EXCLUIR_REGEX="^(systemd|init|kthreadd|kworker|ksoftirqd|migration|rcu_|watchdog|sshd|bash|sh|nano|vim|Ejercicio15\.sh)"

echo "Monitoreando uso de RAM (umbral: ${UMBRAL}%)... Presiona Ctrl + C para detener."

while true; do
    # Calcular porcentaje de RAM usada usando 'free'
    USO_RAM=$(free | awk '/^Mem:/ { printf "%.0f", ($3 / $2) * 100 }')

    if [ "$USO_RAM" -gt "$UMBRAL" ]; then
        # Obtener proceso con mayor %MEM excluyendo procesos críticos y al propio script
        PROC_LINE=$(ps -eo pid,comm,%mem --sort=-%mem --no-headers | awk -v pat="$EXCLUIR_REGEX" '$2 !~ pat && $2 != "ps" && $2 != "awk" { print $1, $2, $3; exit }')

        PID=$(echo "$PROC_LINE" | awk '{print $1}')
        NOMBRE=$(echo "$PROC_LINE" | awk '{print $2}')
        MEM_PCT=$(echo "$PROC_LINE" | awk '{print $3}')

        FECHA=$(date "+%Y-%m-%d")
        HORA=$(date "+%H:%M:%S")

        if [ -n "$PID" ]; then
            echo "[$FECHA $HORA] RAM: ${USO_RAM}% | Proceso: $NOMBRE | PID: $PID | %MEM: ${MEM_PCT}%" >> "$LOG_FILE"

            echo ""
            echo "=========================================================="
            echo "ALERTA: Uso de RAM en ${USO_RAM}% (supera ${UMBRAL}%)"
            echo "Proceso con mayor consumo: $NOMBRE (PID: $PID, %MEM: ${MEM_PCT}%)"
            echo "Registro guardado en: $LOG_FILE"
            echo "=========================================================="
            read -t 5 -p "¿Deseas finalizar el proceso $NOMBRE (PID $PID) con kill -9? [s/N]: " RESPUESTA
            echo ""

            if [[ "$RESPUESTA" =~ ^[sS]$ ]]; then
                if kill -9 "$PID" 2>/dev/null; then
                    echo "Proceso $NOMBRE (PID $PID) finalizado con kill -9."
                else
                    echo "No se pudo finalizar el proceso (puede requerir permisos o ya haber terminado)."
                fi
            else
                echo "No se finalizó el proceso (sin respuesta o cancelado)."
            fi
        fi
    fi

    sleep 3
done
