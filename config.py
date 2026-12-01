"""
Configuración del juego y del robot. Lo de la visión (cámara, colores, umbrales) está en
matlab/parametros_pi.m, porque va dentro del programa compilado.
"""

# ------------------------------------------------------------------ robot
ROBOT_IP = "172.23.254.167"
ROBOT_JUEGA_BLANCAS = True          # el robot juega con las azules y abre la partida

# Calibración de 9 puntos: para 9 lugares del tablero enderezado (en píxeles) guardamos a dónde
# hay que mandar el brazo [x, y, z, roll, pitch, yaw] (mm y grados). Los demás puntos se
# interpolan entre estos.
PUNTOS_9 = [
    {"px": 100, "py": 100, "pose": [210.86, -98.86, 82.03, 179.61, 0.25, -0.69]},
    {"px": 400, "py": 100, "pose": [212.36, -1.86, 82.03, -180, 0, -0.7]},
    {"px": 700, "py": 100, "pose": [209.86, 92.14, 82.03, -180, 0, -0.7]},
    {"px": 100, "py": 400, "pose": [300.36, -94.36, 82.03, -180, 0, -0.7]},
    {"px": 400, "py": 400, "pose": [300.36, -2.36, 82.03, -180, 0, -0.7]},
    {"px": 700, "py": 400, "pose": [299.86, 91.14, 82.03, -180, 0, -0.7]},
    {"px": 100, "py": 700, "pose": [388.86, -92.36, 82.03, -180, 0, -0.7]},
    {"px": 400, "py": 700, "pose": [388.86, -0.36, 82.03, -180, 0, -0.7]},
    {"px": 700, "py": 700, "pose": [388.36, 91.14, 82.03, -180, 0, -0.7]},
]

# Cuánto subir o bajar la pinza según la pieza (mm). Por ahora todas igual.
DZ_POR_PIEZA = {"p": 0.0, "n": 0.0, "b": 0.0, "r": 0.0, "q": 0.0, "k": 0.0}

# A dónde van las piezas comidas (fuera del tablero). Todas van al mismo lugar.
CEMENTERIO_POSES = [[200.4, 252.1, 186.5, 180.0, 0.0, -0.7]]
BANCO_POSES = {                     # dónde hay piezas extra para coronar (vacío: no hay)
    "Q": [], "R": [], "B": [], "N": [],
    "q": [], "r": [], "b": [], "n": [],
}

# ------------------------------------------------------------------ tablero
LADO = 800                          # tamaño del tablero enderezado (igual que en parametros_pi.m)
FILA0_ES_RANGO_1 = True             # la fila 0 de la imagen es la fila 1 del tablero
COL0_ES_A = False                   # la columna 0 de la imagen es la columna h

# ------------------------------------------------------------------ juego
CAM_FRAMES_MEDIANA = 5              # cuántas fotos se votan para leer tu jugada
TOLERANCIA_JUGADA = 2               # cuántos errores de visión aguantamos al reconocer tu jugada
STOCKFISH_RUTA = "stockfish"
STOCKFISH_TIEMPO = 1.0              # segundos que piensa Stockfish por jugada
