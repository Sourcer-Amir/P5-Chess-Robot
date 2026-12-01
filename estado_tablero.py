"""
Solo reglas de ajedrez: no usa ni la cámara ni el robot, así que se puede probar sin equipo.
- Pasa de (fila, columna) de la imagen a casillas de ajedrez y arma el tablero.
- Reconoce qué jugada hiciste comparando lo que se ve con cómo quedaría cada jugada legal.
- Convierte una jugada en movimientos del brazo (capturas, enroque, al paso, coronación).
"""

import chess
import config

CEMENTERIO = "CEMENTERIO"
# Cuánto pesa cada diferencia entre lo que se ve y un tablero: lo más grave es que una casilla
# esté ocupada o vacía cuando no debería; luego el color y al final el tipo de pieza.
COSTO_OCUPACION, COSTO_COLOR, COSTO_TIPO = 3, 2, 1


# ------------------------------------------------------------------ orientación
def celda_a_casilla(fila, col):
    # (fila, columna) de la imagen -> casilla de ajedrez
    rango = fila if config.FILA0_ES_RANGO_1 else 7 - fila
    columna = col if config.COL0_ES_A else 7 - col
    return chess.square(columna, rango)


def casilla_a_celda(sq):
    # casilla de ajedrez -> (fila, columna) de la imagen
    rango, columna = chess.square_rank(sq), chess.square_file(sq)
    fila = rango if config.FILA0_ES_RANGO_1 else 7 - rango
    col = columna if config.COL0_ES_A else 7 - columna
    return fila, col


def observacion_a_texto(obs):
    return {chess.square_name(sq): s for sq, s in sorted(obs.items())}


# ------------------------------------------------------------------ tablero inicial
def tablero_desde_observacion(obs, blancas_mueven=True):
    """
    Arma el tablero con lo que se ve (no tiene que ser la posición inicial).
    Se permite enrocar si el rey y la torre siguen en su casilla de inicio.
    Regresa el tablero y una lista de avisos si la posición no es válida.
    """
    b = chess.Board(None)
    for sq, s in obs.items():
        b.set_piece_at(sq, chess.Piece.from_symbol(s))
    b.turn = chess.WHITE if blancas_mueven else chess.BLACK

    reglas = (("K", "e1", "h1", "K", "R"), ("Q", "e1", "a1", "K", "R"),
              ("k", "e8", "h8", "k", "r"), ("q", "e8", "a8", "k", "r"))
    enroques = "".join(
        letra for letra, rey, torre, sr, st in reglas
        if b.piece_at(chess.parse_square(rey)) == chess.Piece.from_symbol(sr)
        and b.piece_at(chess.parse_square(torre)) == chess.Piece.from_symbol(st))
    b.set_castling_fen(enroques or "-")

    avisos = [] if b.is_valid() else [str(b.status())]
    return b, avisos


# ------------------------------------------------------------------ tu jugada
def _costo(pieza, o):
    # qué tan distinta es una casilla entre el tablero (pieza) y lo que se ve (o)
    if pieza is None and o is None:
        return 0
    if pieza is None or o is None:
        return COSTO_OCUPACION
    p = chess.Piece.from_symbol(o)
    return (COSTO_COLOR if p.color != pieza.color else 0) + \
           (COSTO_TIPO if p.piece_type != pieza.piece_type else 0)


def diferencia(board, obs):
    # la suma de las diferencias en todas las casillas
    mapa = board.piece_map()
    return sum(_costo(mapa.get(sq), obs.get(sq)) for sq in set(mapa) | set(obs))


def inferir_jugada(board, obs, tolerancia=config.TOLERANCIA_JUGADA):
    """
    Prueba todas las jugadas legales y se queda con la que deja el tablero más parecido a lo
    que se ve. Si nada cambió, si la mejor tiene demasiadas diferencias o si hay un empate,
    no adivina y regresa el error ('sin_cambio', 'no_coincide', 'ambigua', ...).
    """
    base = diferencia(board, obs)                 # cómo se ve contra no mover nada
    cands = []
    for m in list(board.legal_moves):
        board.push(m)
        cands.append((diferencia(board, obs), m))
        board.pop()
    if not cands:
        return None, {"error": "sin_jugadas"}
    cands.sort(key=lambda x: x[0])
    mejor = cands[0][0]
    if base <= mejor:
        return None, {"error": "sin_cambio", "costo_sin_mover": base}
    if mejor > tolerancia:
        return None, {"error": "no_coincide", "costo": mejor, "mas_parecida": cands[0][1].uci()}
    empatadas = [m for d, m in cands if d == mejor]
    if len(empatadas) > 1:
        mismas = {(m.from_square, m.to_square) for m in empatadas}
        error = "promocion_ambigua" if all(m.promotion for m in empatadas) and len(mismas) == 1 else "ambigua"
        return None, {"error": error, "opciones": [m.uci() for m in empatadas]}
    return empatadas[0], {"costo": mejor}


# ------------------------------------------------------------------ la jugada del robot
def tipo_jugada(board, move):
    if board.is_castling(move):
        return "enroque"
    if move.promotion:
        return "promocion"
    if board.is_en_passant(move):
        return "al_paso"
    if board.is_capture(move):
        return "captura"
    return "normal"


def secuencia_robot(board, move):
    """
    Los movimientos del brazo (de dónde, a dónde) para hacer la jugada. Hay que llamarla antes
    de aplicar la jugada al tablero. Cada lugar es una casilla ('e4'), 'CEMENTERIO' o
    'BANCO:<pieza>'. Si come, primero se lleva la pieza comida al cementerio.
    """
    n = chess.square_name
    pasos = []

    if board.is_en_passant(move):
        # Al paso: el peón comido no está en la casilla de destino sino a un lado.
        capturado = chess.square(chess.square_file(move.to_square), chess.square_rank(move.from_square))
        pasos.append((n(capturado), CEMENTERIO))
    elif board.is_capture(move):
        pasos.append((n(move.to_square), CEMENTERIO))

    if board.is_castling(move):                    # enroque: primero el rey, luego la torre
        rango = chess.square_rank(move.from_square)
        t_ori, t_des = (7, 5) if board.is_kingside_castling(move) else (0, 3)
        pasos.append((n(move.from_square), n(move.to_square)))
        pasos.append((n(chess.square(t_ori, rango)), n(chess.square(t_des, rango))))
    elif move.promotion:                           # coronar: se quita el peón y se trae la pieza nueva
        simbolo = chess.Piece(move.promotion, board.turn).symbol()
        pasos.append((n(move.from_square), CEMENTERIO))
        pasos.append(("BANCO:" + simbolo, n(move.to_square)))
    else:
        pasos.append((n(move.from_square), n(move.to_square)))
    return pasos
