#!/bin/bash
crear_grupo() {
  getent group "$1" > /dev/null || sudo groupadd "$1"
}
crear_usuario() {
  id "$1" > /dev/null 2>&1 || sudo useradd -M "$1"
}

echo "=== Grupos ==="
for g in programacion desarrollo backend config configu disenio frontend codificacion; do
  crear_grupo "$g"
done

echo "=== Usuarios ==="
for u in jos123 kat3 vert4 luck5 morX fros1; do
  crear_usuario "$u"
done

echo "=== Directorios y archivos ==="
mkdir -p ~/ejercicio12
cd ~/ejercicio12 || exit 1
mkdir -p obj source css html code resource

touch obj/program1.ooo obj/main.oo
touch source/main.c source/generate.c source/loads.c
touch css/style.css
touch html/index.html html/dashboard.html html/login.html
touch code/process.cpp code/bsp.java code/clear.py
touch resource/image1.png resource/image2.jpeg resource/image3.gif
touch config.rc

echo "=== Propietarios y grupos ==="
sudo chown jos123:programacion obj
sudo chown jos123:desarrollo obj/program1.ooo
sudo chown kat3:backend obj/main.oo

sudo chown vert4:backend source
sudo chown luck5:backend source/main.c
sudo chown vert4:backend source/generate.c
sudo chown morX:programacion source/loads.c

sudo chown luck5:disenio css
sudo chown jos123:disenio css/style.css

sudo chown kat3:frontend html
sudo chown kat3:frontend html/index.html
sudo chown luck5:frontend html/dashboard.html
sudo chown vert4:frontend html/login.html

sudo chown fros1:codificacion code
sudo chown luck5:programacion code/process.cpp
sudo chown jos123:programacion code/bsp.java
sudo chown fros1:programacion code/clear.py

sudo chown morX:disenio resource
sudo chown fros1:programacion resource/image1.png
sudo chown kat3:disenio resource/image2.jpeg
sudo chown morX:disenio resource/image3.gif

sudo chown vert4:configu config.rc

echo "=== Permisos ==="
sudo chmod 777 obj
sudo chmod 775 obj/program1.ooo
sudo chmod 764 obj/main.oo

sudo chmod 744 source
sudo chmod 770 source/main.c
sudo chmod 755 source/generate.c
sudo chmod 665 source/loads.c

sudo chmod 756 css
sudo chmod 534 css/style.css

sudo chmod 755 html
sudo chmod 666 html/index.html
sudo chmod 764 html/dashboard.html
sudo chmod 655 html/login.html

sudo chmod 556 code
sudo chmod 766 code/process.cpp
sudo chmod 766 code/bsp.java
sudo chmod 765 code/clear.py

sudo chmod 732 resource
sudo chmod 654 resource/image1.png
sudo chmod 567 resource/image2.jpeg
sudo chmod 654 resource/image3.gif

sudo chmod 724 config.rc

echo "=== Segundo grupo con ACL ==="
sudo apt install -y acl
sudo setfacl -m g:config:r-x source/generate.c
sudo setfacl -m g:disenio:r-x html/login.html
sudo setfacl -m g:configu:r-x resource/image1.png
sudo setfacl -m g:programacion:-w- config.rc

echo
echo "=== Comprobaciones ==="
sudo apt install -y tree
sudo tree -pug
sudo find . -printf '%M %u:%g %p\n' | sort -k3
sudo getfacl source/generate.c html/login.html resource/image1.png config.rc
