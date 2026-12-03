#!/bin/bash
crear_grupo() {
  getent group "$1" > /dev/null || sudo groupadd "$1"
}

crear_usuario() {
  if id "$1" > /dev/null 2>&1; then
    echo "El usuario $1 ya existe"
  elif [ -n "$3" ]; then
    sudo useradd -m -s /bin/bash -g "$2" -G "$3" "$1"
  else
    sudo useradd -m -s /bin/bash -g "$2" "$1"
  fi
}

echo "=== Grupos ==="
crear_grupo dev
crear_grupo design
crear_grupo IA

echo "=== Usuarios ==="
crear_usuario juanx   dev
crear_usuario maria12 dev

crear_usuario jose9   design
crear_usuario arkan1  design
crear_usuario robert0 design IA

crear_usuario hopeX   IA dev,design
crear_usuario julia20 IA
crear_usuario s4m     IA
crear_usuario gr1c1a  IA

echo
echo "=== Comprobaciones ==="
getent group dev design IA
echo
for u in juanx maria12 robert0 jose9 arkan1 hopeX julia20 s4m gr1c1a; do
  echo "$u -> $(id -nG "$u")"
done
