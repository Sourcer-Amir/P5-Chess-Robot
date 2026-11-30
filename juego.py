"""
p5: la partida. La vision llega ya resuelta del programa compilado de MATLAB (vision_pi.py):
cada frame trae el simbolo de cada casilla. Aqui se vota la identidad de cada pieza, se reconoce
la jugada del humano, el motor decide y el robot mueve. Sin logs: los mensajes van a la terminal.
"""

import time

import chess

import config
from estado_tablero import (CEMENTERIO, observacion_a_texto, tablero_desde_observacion,
                            inferir_jugada, secuencia_robot, tipo_jugada, casilla_a_celda)
from vision_pi import Vision


SIN_ID = ("*", "W*", "B*")


class Votacion:
    """
    Identidad de cada pieza por votacion en vivo, casilla por casilla.
    - La primera figura conocida manda hasta que otra la empata o la supera.
    - Si la casilla queda vacia HUECO frames seguidos (con el marco visible), se olvida:
      la pieza se movio o la capturaron, y la siguiente que aparezca empieza de cero.
    - Las lecturas '*' (desconocida) solo confirman que la casilla esta ocupada.
    """
    HUECO = 5

    def __init__(self):
        self.reiniciar()

    def reiniciar(self):
        self.votos, self.lider, self.vacias = {}, {}, {}

    def actualizar(self, obs):
        for sq, s in obs.items():
            self.vacias[sq] = 0
            c = self.votos.setdefault(sq, {})
            self.lider.setdefault(sq, None)
            if s in SIN_ID:
                continue
            c[s] = c.get(s, 0) + 1
            if self.lider[sq] is None or c[s] > c[self.lider[sq]]:
                self.lider[sq] = s
        for sq in list(self.votos):
            if sq not in obs:
                self.vacias[sq] = self.vacias.get(sq, 0) + 1
                if self.vacias[sq] >= self.HUECO:
                    del self.votos[sq], self.lider[sq], self.vacias[sq]

    def ocupadas(self):
        """{casilla: simbolo votado o None si nunca se identifico}."""
        return dict(self.lider)


class Juego:
    def log(self, msg):
        print(f"[{time.strftime('%H:%M:%S')}] {msg}", flush=True)

    def __init__(self, con_robot=True, con_motor=True):
        self.pendiente = None          # jugada del robot que fallo a medias: {move, pasos, hechos}
        self.vision = Vision()
        self.estado_vision, self.altura_mm = 1, 0.0
        self.robot = None
        self._yaw = -0.7
        if con_robot:
            from robot import ControladorLite6
            self.robot = ControladorLite6(ip=config.ROBOT_IP)
            self.robot.log = self.log
            if hasattr(config, "ANGULOS_HOME"):
                self.robot.angulos_home = [float(a) for a in config.ANGULOS_HOME]
            self.robot.conectar()
            self.robot.configurar_calibracion_9puntos(config.PUNTOS_9)
            self._yaw = float(config.PUNTOS_9[0]["pose"][5])
        self.motor = None
        if con_motor:
            from motor import Motor
            self.motor = Motor(config.STOCKFISH_RUTA, config.STOCKFISH_TIEMPO)
        self.board = None
        self.i_cementerio = 0
        self.i_banco = {}
        self.votos = Votacion()
        self.robot_blancas = config.ROBOT_JUEGA_BLANCAS

    # ------------------------------------------------------------ vision
    def actualizar(self):
        """Toma el frame nuevo de la vision (si llego uno) y vota cada casilla. Lo llama main."""
        r = self.vision.leer()
        if r is None:
            return False
        self.estado_vision, self.altura_mm, obs = r
        if self.estado_vision == 0:
            self.votos.actualizar(obs)
        return True

    def _observar(self):
        obs = self.vision.leer_estable(getattr(config, "CAM_FRAMES_MEDIANA", 5))
        if obs is None:
            raise RuntimeError("La vision no ve el marco verde (o no esta mandando datos)")
        return obs

    # ------------------------------------------------------------ partida
    def iniciar(self):
        """
        Arma la partida con la identidad votada de cada pieza y el ROBOT mueve primero.
        Se niega a jugar si alguna casilla ocupada nunca se identifico (ni una vez) o si la
        posicion no es valida.
        """
        ocupadas = self.votos.ocupadas()
        if not ocupadas:
            return {"ok": False, "error": "sin_piezas",
                    "mensaje": "No veo piezas en el tablero (o no veo el marco verde)."}
        faltan = sorted(chess.square_name(sq) for sq, s in ocupadas.items() if s is None)
        if faltan:
            self.log(f"Iniciar: casillas sin identificar {faltan}")
            return {"ok": False, "error": "piezas_sin_identificar", "casillas": faltan,
                    "mensaje": "No juego: estas casillas tienen una pieza que todavia no se ha "
                               "identificado ni una vez: " + ", ".join(faltan)}

        obs = {sq: s for sq, s in ocupadas.items()}
        board, avisos = tablero_desde_observacion(obs, blancas_mueven=self.robot_blancas)
        if avisos:
            avisos = self._explicar_status(board)
            self.log(f"Iniciar: posicion invalida ({', '.join(avisos)}) | votos {observacion_a_texto(obs)}")
            return {"ok": False, "error": "posicion_invalida", "avisos": avisos,
                    "piezas": observacion_a_texto(obs),
                    "mensaje": "No juego: " + ", ".join(avisos) + ". Lo que vote cada casilla: "
                               + str(observacion_a_texto(obs))}
        self.board = board
        self.i_cementerio, self.i_banco = 0, {}
        self.pendiente = None
        self.log(f"Partida iniciada | piezas: {observacion_a_texto(obs)} | FEN {board.fen()}")
        r = self.jugada_robot()
        r["inicio"] = {"fen": board.fen(), "piezas": observacion_a_texto(obs)}
        return r

    def jugada_humano(self):
        self._requiere_partida()
        obs = self._observar()
        esperado = {sq: p.symbol() for sq, p in self.board.piece_map().items()}
        cambios = sorted(chess.square_name(sq) for sq in set(esperado) | set(obs)
                         if esperado.get(sq) != obs.get(sq))
        self.log(f"Humano: la camara ve {len(obs)} piezas; casillas distintas a lo esperado: {cambios or 'ninguna'}")
        m, info = inferir_jugada(self.board, obs)
        if m is None:
            self.log(f"Humano: jugada NO reconocida ({info.get('error')}) | detalle: {info}")
            return {"ok": False, "cambios": cambios, **info}
        self.log(f"Humano: jugada reconocida {m.uci()} (costo {info.get('costo')})")
        return self._aplicar(m)

    def turno(self):
        """Reconoce la jugada del humano y, si es legal y la partida sigue, el robot contesta.
        Si el robot tiene una jugada pendiente (fallo a medias), primero la reintenta."""
        if self.pendiente is not None or (self.board is not None and self.board.turn == self.robot_blancas):
            self.log("Turno: el robot tiene una jugada pendiente; se reintenta antes de leer al humano")
            r = self.jugada_robot()
            return {"humano": {"ok": False, "error": "robot_pendiente"}, "robot": r, **self.estado()}
        h = self.jugada_humano()
        if not h["ok"] or h.get("terminada"):
            return {"humano": h, **({} if not h["ok"] else self.estado())}
        r = self.jugada_robot()
        return {"humano": h, "robot": r, **self.estado()}

    def confirmar_jugada(self, uci):
        """Para cuando la vision es ambigua (p. ej. a que pieza promovio el humano)."""
        self._requiere_partida()
        m = chess.Move.from_uci(uci)
        if m not in self.board.legal_moves:
            return {"ok": False, "error": "ilegal", "uci": uci}
        return self._aplicar(m)

    def jugada_robot(self, uci=None):
        """Decide y ejecuta la jugada del robot. Si un paso falla (p. ej. choque), la jugada queda
        PENDIENTE: el siguiente llamado continua desde el paso que fallo, o se termina a mano
        con completar_a_mano(). El tablero interno solo se actualiza cuando todos los pasos salieron."""
        self._requiere_partida()
        if self.pendiente is not None:
            m, pasos, inicio = self.pendiente["move"], self.pendiente["pasos"], self.pendiente["hechos"]
            self.log(f"Robot: reintentando {m.uci()} desde el paso {inicio + 1}/{len(pasos)}")
        else:
            if self.board.is_game_over():
                return {"ok": False, "error": "partida_terminada", **self.estado()}
            if uci is None:
                if self.motor is None:
                    return {"ok": False, "error": "sin_motor"}
                uci = self.motor.mejor_jugada(self.board)
            m = chess.Move.from_uci(uci)
            if m not in self.board.legal_moves:
                self.log(f"Robot: el motor propuso una jugada ilegal {uci}")
                return {"ok": False, "error": "ilegal", "uci": uci}
            pasos, inicio = secuencia_robot(self.board, m), 0
            self.log(f"Robot: juega {m.uci()} ({tipo_jugada(self.board, m)}); pasos: "
                     + " | ".join(f"{o}->{d}" for o, d in pasos))

        if self.robot is not None:
            for i in range(inicio, len(pasos)):
                ori, des = pasos[i]
                self.log(f"Robot: paso {i + 1}/{len(pasos)}: {ori} -> {des}")
                if not self._ejecutar_paso(ori, des):
                    self.pendiente = {"move": m, "pasos": pasos, "hechos": i}
                    err = getattr(self.robot, "ultimo_error", None) or {}
                    aviso = ("la pieza puede haber quedado EN EL GRIPPER o caida cerca"
                             if err.get("lleva_pieza") else f"la pieza deberia seguir en {ori}")
                    self.log(f"Robot: la jugada {m.uci()} quedo PENDIENTE en el paso {i + 1}/{len(pasos)} "
                             f"({ori} -> {des}); {aviso}.")
                    self.log("   Opciones: ENTER = reintentar desde ese paso (antes acomoda la pieza en "
                             f"{ori} si se movio) | c = terminar la jugada a mano")
                    return {"ok": False, "error": "fallo_robot", "paso": i, "pasos": pasos, "uci": m.uci(),
                            "detalle_robot": err}
                self.log(f"Robot: paso {i + 1}/{len(pasos)} completado")
        self.pendiente = None
        r = self._aplicar(m)
        r["pasos"] = pasos
        self.log(f"Robot: jugada {m.uci()} terminada | FEN {self.board.fen()}")
        return r

    def completar_a_mano(self):
        """El humano termino a mano la jugada pendiente del robot (deja las piezas como deben quedar)."""
        if self.pendiente is None:
            return {"ok": False, "error": "sin_pendiente"}
        m = self.pendiente["move"]
        self.pendiente = None
        self.log(f"Robot: la jugada {m.uci()} se termino A MANO; se aplica al tablero interno")
        r = self._aplicar(m)
        r["a_mano"] = True
        return r

    def estado(self):
        if self.board is None:
            return {"ok": True, "iniciada": False}
        b = self.board
        r = {"ok": True, "iniciada": True, "fen": b.fen(),
             "turno": "blancas" if b.turn else "negras", "jaque": b.is_check(),
             "terminada": b.is_game_over(), "resultado": b.result() if b.is_game_over() else "*"}
        if b.is_game_over():
            r["mensaje_fin"] = self._mensaje_fin()
        return r

    @staticmethod
    def _explicar_status(board):
        """Traduce los codigos de chess.Board.status() a texto."""
        st = board.status()
        textos = [(chess.STATUS_NO_WHITE_KING, "falta el rey blanco"),
                  (chess.STATUS_NO_BLACK_KING, "falta el rey negro"),
                  (chess.STATUS_TOO_MANY_KINGS, "hay mas de un rey del mismo color"),
                  (chess.STATUS_TOO_MANY_WHITE_PIECES, "demasiadas piezas blancas"),
                  (chess.STATUS_TOO_MANY_BLACK_PIECES, "demasiadas piezas negras"),
                  (chess.STATUS_PAWNS_ON_BACKRANK, "hay peones en la primera u octava fila"),
                  (chess.STATUS_OPPOSITE_CHECK, "el rey del bando que no mueve esta en jaque"),
                  (chess.STATUS_TOO_MANY_CHECKERS, "jaque imposible"),
                  (chess.STATUS_IMPOSSIBLE_CHECK, "jaque imposible")]
        salida = [t for f, t in textos if st & f]
        return salida or [f"codigo {int(st)}"]

    def _mensaje_fin(self):
        b = self.board
        if b.is_checkmate():
            gana_robot = (not b.turn) == self.robot_blancas   # gana quien acaba de mover
            return "Jaque mate. Perdiste, gano el robot." if gana_robot else "Jaque mate. Felicidades, ganaste!"
        motivos = {chess.Termination.STALEMATE: "ahogado",
                   chess.Termination.INSUFFICIENT_MATERIAL: "material insuficiente",
                   chess.Termination.SEVENTYFIVE_MOVES: "regla de 75 jugadas",
                   chess.Termination.FIVEFOLD_REPETITION: "quintuple repeticion"}
        t = b.outcome()
        return f"Tablas por {motivos.get(t.termination, str(t.termination))}."

    def home(self):
        if self.robot:
            self.robot.ir_a_posicion_home()
        return {"ok": True}

    def cerrar(self):
        """Cierra todo aunque alguna parte falle (p. ej. Stockfish ya muerto tras Ctrl+C)."""
        for nombre, fn in (("motor", self.motor.cerrar if self.motor else None),
                           ("robot", self.robot.desconectar if self.robot else None)):
            if fn is None:
                continue
            try:
                fn()
            except Exception as e:
                print(f"Aviso al cerrar {nombre}: {e}")

    # ------------------------------------------------------------ internos
    def _requiere_partida(self):
        if self.board is None:
            raise RuntimeError("Primero llama a iniciar()")

    def _aplicar(self, m):
        tipo = tipo_jugada(self.board, m)
        self.board.push(m)
        if self.board.is_game_over():
            self.log(f"Fin de partida: {self._mensaje_fin()}")
        return {"ok": True, "uci": m.uci(), "tipo": tipo, **self.estado()}

    def _pose(self, lugar, simbolo):
        """Pose [mm, grados] de una casilla, del cementerio o del banco, con el ajuste de Z de la pieza."""
        if lugar == CEMENTERIO:
            if not config.CEMENTERIO_POSES:
                raise RuntimeError("CEMENTERIO_POSES esta vacio en config.py")
            # si hay menos lugares que capturas, se reutiliza el ultimo (p. ej. una sola caja)
            pose = list(config.CEMENTERIO_POSES[min(self.i_cementerio, len(config.CEMENTERIO_POSES) - 1)])
        elif lugar.startswith("BANCO:"):
            s = lugar.split(":")[1]
            pose = list(config.BANCO_POSES[s][self.i_banco.get(s, 0)])
        else:
            fila, col = casilla_a_celda(chess.parse_square(lugar))
            px, py = self.robot.casillero_a_pixel(fila, col, config.LADO)
            pose = self.robot.pixel_a_pose(px, py)
        pose[2] += config.DZ_POR_PIEZA.get(simbolo.lower(), 0.0)
        # Gripper siempre perpendicular al tablero (a 90 grados) para tomar y sobre todo para dejar:
        # inclinado, la pieza cae corrida. Se puede fijar en config.ORIENTACION_AGARRE = [roll, pitch, yaw];
        # por defecto roll 180, pitch 0 y el yaw de la calibracion. ORIENTACION_AGARRE = False usa la interpolada.
        ori = getattr(config, "ORIENTACION_AGARRE", None)
        if ori is None:
            ori = [180.0, 0.0, self._yaw]
        if ori is not False:
            pose[3:6] = [float(a) for a in ori]
        return pose

    def _ejecutar_paso(self, ori, des):
        if ori.startswith("BANCO:"):
            simbolo = ori.split(":")[1]
        else:
            simbolo = self.board.piece_at(chess.parse_square(ori)).symbol()
        ok = self.robot.mover_pieza(self._pose(ori, simbolo), self._pose(des, simbolo))
        if ok and des == CEMENTERIO:
            self.i_cementerio += 1
        if ok and ori.startswith("BANCO:"):
            self.i_banco[simbolo] = self.i_banco.get(simbolo, 0) + 1
        return ok
