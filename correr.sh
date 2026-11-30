#!/bin/bash
# Arranca la vision compilada + el juego en la Raspberry Pi, a la primera.
# Uso (en la carpeta de p5 en la Pi):   ./correr.sh [--sin-robot] [--sin-motor]
#
# Por que antes habia que correrlo dos veces:
#  - quedaba un vision_pi viejo (el que arranca deploy, como root) con la camara ocupada;
#    (requiere v4l-utils: sudo apt install v4l-utils)
#  - al matar un programa que esta leyendo la ZED, el kernel la reinicia (error -71 en dmesg) y
#    durante unos segundos /dev/video* no existe: si el binario arranca en ese momento, falla;
#  - /dev/shm/plano_pi.rgb de root no se puede sobrescribir y Python lo ve viejo.
cd "$(dirname "$0")"
[ -z "$DISPLAY" ] && export DISPLAY=:0      # por SSH: las ventanas salen en la pantalla de la Pi

# 1. Detener cualquier vision_pi anterior (el de deploy corre como root y ocupa la camara)
if pgrep -f vision_pi.elf > /dev/null; then
    echo "Deteniendo un vision_pi anterior..."
    sudo pkill -f vision_pi.elf
fi

# 2. Esperar a que la ZED de de verdad un frame. Al cerrarse a la fuerza un programa que la
#    estaba leyendo, el kernel la reinicia (error -71 en dmesg) unos segundos DESPUES; que
#    exista /dev/video* no basta: se prueba capturar 1 frame hasta que funcione 2 veces seguidas.
zed_dev() {
    for f in /sys/class/video4linux/video*/name; do
        if grep -qs "ZED" "$f"; then
            d=/dev/$(basename "$(dirname "$f")")
            v4l2-ctl -d "$d" --all 2>/dev/null | grep -q "Video Capture" && { echo "$d"; return; }
        fi
    done
}
listos=0
for i in $(seq 1 40); do
    d=$(zed_dev)
    if [ -n "$d" ] && timeout 5 v4l2-ctl -d "$d" --stream-mmap --stream-count=1 --stream-to=/dev/null 2>/dev/null; then
        listos=$((listos + 1))
        [ "$listos" -ge 2 ] && break
    else
        listos=0
        [ "$i" -eq 1 ] && echo "Esperando a que la ZED este lista..."
    fi
    sleep 1
done
if [ "$listos" -lt 2 ]; then
    echo "La ZED no responde. Revisa el cable (puerto azul) y: sudo dmesg | tail"
    exit 1
fi
echo "ZED lista en $d"

ELF=$(find ~/MATLAB_ws -path "*p5*" -name vision_pi.elf | head -1)
if [ -z "$ELF" ]; then
    echo "No encuentro el vision_pi.elf de p5 en ~/MATLAB_ws (corre desplegar_pi desde p5/matlab en la laptop)"
    exit 1
fi
# entorno de Python: el de p5 si existe; si no, el del proyecto de siempre en la Pi
VENV=${VENV:-.venv}
[ -f "$VENV/bin/activate" ] || VENV=~/Documents/Chess-Lite6-and-vision/.venv
[ -f "$VENV/bin/activate" ] && source "$VENV/bin/activate"

"$ELF" | python3 main.py "$@"
