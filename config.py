"""
p5: configuracion. Lo de vision (camara, colores, umbrales, K) esta en matlab/parametros_pi.m
y se compila dentro del binario; aqui solo queda lo del juego y el robot.
"""

# ------------------------------------------------------------------ robot
ROBOT_IP = "172.23.254.167"
ROBOT_JUEGA_BLANCAS = True          # el robot juega con las piezas azules y mueve primero

# Calibracion fija de 9 puntos (calibracion9.json del 2026-11-24, modo jog vertical):
# pixel del plano 800x800 -> pose [x, y, z, roll, pitch, yaw] en mm y grados.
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

# Ajuste de Z segun la pieza que se carga (mm)
DZ_POR_PIEZA = {"p": 0.0, "n": 0.0, "b": 0.0, "r": 0.0, "q": 0.0, "k": 0.0}

# Fuera del tablero: poses [x, y, z, roll, pitch, yaw]. Todas las capturas van al mismo lugar.
CEMENTERIO_POSES = [[200.4, 252.1, 186.5, 180.0, 0.0, -0.7]]
BANCO_POSES = {                     # piezas de reserva para promocion, por simbolo
    "Q": [], "R": [], "B": [], "N": [],
    "q": [], "r": [], "b": [], "n": [],
}

# ------------------------------------------------------------------ tablero
LADO = 800                          # lado del plano rectificado (igual que en parametros_pi.m)
FILA0_ES_RANGO_1 = True             # fila 0 del plano = rango 1
COL0_ES_A = False                   # columna 0 del plano = columna h

# ------------------------------------------------------------------ juego
CAM_FRAMES_MEDIANA = 5              # frames que se votan al leer tu jugada
TOLERANCIA_JUGADA = 2               # errores de vision tolerados al reconocer tu jugada
STOCKFISH_RUTA = "stockfish"
STOCKFISH_TIEMPO = 1.0              # segundos por jugada
