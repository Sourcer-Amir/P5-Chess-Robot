#!/bin/bash
# Arranca todo en la Raspberry Pi: la visión de MATLAB y el juego de Python, conectados por un tubo.
# Se usa así, desde la carpeta p5 en la Pi:   ./correr.sh [--sin-robot] [--sin-motor]
# Necesita v4l-utils (sudo apt install v4l-utils) para revisar que la cámara esté lista.
cd "$(dirname "$0")"
[ -z "$DISPLAY" ] && export DISPLAY=:0      # si entraste por SSH, las ventanas salen en la pantalla de la Pi

# 1. Si quedó corriendo una visión anterior (deploy deja una abierta), la cerramos porque ocupa la cámara.
if pgrep -f vision_pi.elf > /dev/null; then
    echo "Deteniendo un vision_pi anterior..."
    sudo pkill -f vision_pi.elf
fi

# 2. Esperamos a que la ZED de verdad mande fotos. Cuando se cierra a la fuerza un programa que
#    la estaba usando, Linux reinicia la cámara unos segundos después, así que probamos tomar
#    una foto hasta que funcione 2 veces seguidas.
zed_dev() {
    # busca cuál /dev/video* es la ZED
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

# 3. Buscamos el programa de visión que dejó desplegar_pi.
ELF=$(find ~/MATLAB_ws -path "*p5*" -name vision_pi.elf | head -1)
if [ -z "$ELF" ]; then
    echo "No encuentro el vision_pi.elf de p5 en ~/MATLAB_ws (corre desplegar_pi desde p5/matlab en la laptop)"
    exit 1
fi
# 4. El entorno de Python: el de p5 si existe; si no, el que ya teníamos en la Pi.
VENV=${VENV:-.venv}
[ -f "$VENV/bin/activate" ] || VENV=~/Documents/Chess-Lite6-and-vision/.venv
[ -f "$VENV/bin/activate" ] && source "$VENV/bin/activate"

# 5. La visión le pasa sus líneas a Python por el tubo.
"$ELF" | python3 main.py "$@"
