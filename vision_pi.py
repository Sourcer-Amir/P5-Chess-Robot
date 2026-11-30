"""
Recibe lo que manda la vision compilada (vision_pi.elf) por el tubo:  ./vision_pi.elf | python3 main.py
Una linea por frame:   S estado altura_mm c1 ... c64
  estado 0 ok, 1 sin marco, 2 fallo la pose; c = simbolo de cada casilla del plano (fila 0..7,
  columna 0..7, por filas): KQRBNP blancas, kqrbnp negras, '.' vacia.
"""

import re
import sys
import threading
import time
from collections import Counter

import config
from estado_tablero import celda_a_casilla

# el driver de la webcam del Blockset imprime avisos pegados a la linea: se busca la "S "
_LINEA = re.compile(r"S (\d) (-?[\d.]+)((?: \S){64})\s*$")


def parsear(linea):
    """Una linea -> (estado, altura_mm, {casilla: simbolo}) o None si no es una linea de vision."""
    m = _LINEA.search(linea)
    if not m:
        return None
    sim = m.group(3).split()
    obs = {}
    for i, s in enumerate(sim):
        if s != ".":
            obs[celda_a_casilla(i // 8, i % 8)] = s
    return int(m.group(1)), float(m.group(2)), obs


class Vision:
    """Lee el tubo en un hilo. leer() da el frame mas nuevo (o None si no hay uno nuevo);
    leer_estable() vota casilla por casilla entre varios frames nuevos."""

    def __init__(self, entrada=None):
        self._entrada = entrada or sys.stdin
        self._cv = threading.Condition()
        self._ultimo, self._num, self._visto, self._fin = None, 0, 0, False
        if self._entrada.isatty():
            print("AVISO: no llega nada por el tubo. Correr con ./correr.sh")
        threading.Thread(target=self._leer_tubo, daemon=True).start()

    def _leer_tubo(self):
        t0 = None
        for linea in self._entrada:
            r = parsear(linea)
            if r is None:
                if linea.strip() and "EXT_webcamCapture" not in linea:
                    print("vision_pi:", linea.rstrip())
                continue
            t0 = t0 or time.time()
            if time.time() - t0 < getattr(config, "CAM_CALENTAR_S", 2.0):
                continue                     # la ZED ajusta exposicion los primeros segundos
            with self._cv:
                self._ultimo, self._num = r, self._num + 1
                self._cv.notify_all()
        with self._cv:
            self._fin = True
            self._cv.notify_all()
        print("La vision dejo de mandar datos (se cerro vision_pi.elf?)")

    def leer(self, espera=0.0):
        """(estado, altura, obs) del frame mas nuevo que no se ha leido, o None."""
        with self._cv:
            if espera:
                self._cv.wait_for(lambda: self._num > self._visto or self._fin, espera)
            if self._num == self._visto:
                return None
            self._visto = self._num
            return self._ultimo

    def leer_estable(self, n=5, descartar=2, espera=5.0):
        """Vota casilla por casilla (incluido 'vacia') entre n frames nuevos con marco.
        Se descartan los primeros (pueden ser de antes de que el humano quitara la mano)."""
        for _ in range(descartar):
            self.leer(espera)
        obs_n = []
        intentos = 0
        while len(obs_n) < n and intentos < 3 * n:
            intentos += 1
            r = self.leer(espera)
            if r is not None and r[0] == 0:
                obs_n.append(r[2])
        if not obs_n:
            return None
        casillas = set().union(*obs_n)
        obs = {}
        for sq in casillas:
            s, _ = Counter(o.get(sq, ".") for o in obs_n).most_common(1)[0]
            if s != ".":
                obs[sq] = s
        return obs
