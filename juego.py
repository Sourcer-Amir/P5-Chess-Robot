"""
La partida. La visión ya llega resuelta desde MATLAB: en cada foto viene qué pieza hay en cada
casilla. Aquí votamos esas piezas, reconocemos tu jugada, Stockfish decide y el robot mueve.
"""

import time

import chess

import config
from estado_tablero import (CEMENTERIO, observacion_a_texto, tablero_desde_observacion,
                            inferir_jugada, secuencia_robot, tipo_jugada, casilla_a_celda)
from vision_pi import Vision



class Votacion:
    """
    Decide qué pieza hay en cada casilla por votación, foto tras foto, para que un error de
    visión en una sola foto no cambie nada.
    - La primera pieza que se vio se queda hasta que otra la empata o la supera en votos.
    - Si una casilla sale vacía 5 fotos seguidas, se olvida (la pieza se movió o se la comieron)
      y la que llegue después empieza de cero.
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
            c[s] = c.get(s, 0) + 1
            if self.lider[sq] is None or c[s] > c[self.lider[sq]]:
                self.lider[sq] = s
        for sq in list(self.votos):
            if sq not in obs:
                self.vacias[sq] = self.vacias.get(sq, 0) + 1
                if self.vacias[sq] >= self.HUECO:
                    del self.votos[sq], self.lider[sq], self.vacias[sq]

    def ocupadas(self):
        """Las casillas ocupadas con la pieza que ganó la votación."""
        return dict(self.lider)


class Juego:
    def log(self, msg):
        print(f"[{time.strftime('%H:%M:%S')}] {msg}", flush=True)

    def __init__(self, con_robot=True, con_motor=True):
        self.pendiente = None          # si el robot falló a medio movimiento, aquí queda qué le faltó
        self.vision = Vision()
        self.estado_vision = 1          # lo que dijo la visión en la última foto (0 = bien)
        self.robot = None
        self._yaw = -0.7
        if con_robot:
            from robot import ControladorLite6
            self.robot = ControladorLite6(ip=config.ROBOT_IP)
            self.robot.log = self.log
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

    # ------------------------------------------------------------ visión
    def actualizar(self):
        """Si llegó una foto nueva de la visión, cuenta sus votos. main lo llama todo el tiempo."""
        r = self.vision.leer()
        if r is None:
            return False
        self.estado_vision, _, obs = r
        if self.estado_vision == 0:
            self.votos.actualizar(obs)
        return True

    def _observar(self):
        # una lectura confiable para reconocer tu jugada (votando varias fotos)
        obs = self.vision.leer_estable(config.CAM_FRAMES_MEDIANA)
        if obs is None:
            raise RuntimeError("La vision no ve el marco verde (o no esta mandando datos)")
        return obs

    # ------------------------------------------------------------ partida
    def iniciar(self):
        """
        Empieza la partida con las piezas que se ven y el robot hace la primera jugada.
        Si la posición no es válida (por ejemplo, dos reyes del mismo color), no juega.
        """
        ocupadas = self.votos.ocupadas()
        if not ocupadas:
            return {"ok": False, "error": "sin_piezas",
                    "mensaje": "No veo piezas en el tablero (o no veo el marco verde)."}
        obs = dict(ocupadas)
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
        """Reconoce tu jugada y, si la partida sigue, el robot contesta. Si el robot se había
        quedado a medias, primero termina lo suyo."""
        if self.pendiente is not None or (self.board is not None and self.board.turn == self.robot_blancas):
            self.log("Turno: el robot tiene una jugada pendiente; se reintenta antes de leer al humano")
            r = self.jugada_robot()
            return {"humano": {"ok": False, "error": "robot_pendiente"}, "robot": r, **self.estado()}
        h = self.jugada_humano()
        if not h["ok"] or h.get("terminada"):
            return {"humano": h, **({} if not h["ok"] else self.estado())}
        r = self.jugada_robot()
        return {"humano": h, "robot": r, **self.estado()}

    def jugada_robot(self):
        """Stockfish elige la jugada y el robot la hace. Si un movimiento falla (por ejemplo, un
        choque), la jugada queda pendiente: la próxima vez sigue desde donde se quedó, o la
        terminas tú a mano con completar_a_mano(). El tablero solo se actualiza al terminar."""
        self._requiere_partida()
        if self.pendiente is not None:
            m, pasos, inicio = self.pendiente["move"], self.pendiente["pasos"], self.pendiente["hechos"]
            self.log(f"Robot: reintentando {m.uci()} desde el paso {inicio + 1}/{len(pasos)}")
        else:
            if self.board.is_game_over():
                return {"ok": False, "error": "partida_terminada", **self.estado()}
            if self.motor is None:
                return {"ok": False, "error": "sin_motor"}
            m = chess.Move.from_uci(self.motor.mejor_jugada(self.board))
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
        """Acomodaste a mano la jugada que el robot no terminó: la damos por hecha."""
        if self.pendiente is None:
            return {"ok": False, "error": "sin_pendiente"}
        m = self.pendiente["move"]
        self.pendiente = None
        self.log(f"Robot: la jugada {m.uci()} se termino A MANO; se aplica al tablero interno")
        r = self._aplicar(m)
        r["a_mano"] = True
        return r

    def estado(self):
        # cómo va la partida (posición, turno, jaque, si ya terminó)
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
        """Explica en palabras por qué la posición no es válida."""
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
        # el mensaje cuando se acaba la partida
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

    def cerrar(self):
        """Cierra Stockfish y el robot, aunque alguno ya se haya cerrado solo (por ejemplo, con Ctrl+C)."""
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
        # mete la jugada al tablero y avisa si se acabó la partida
        tipo = tipo_jugada(self.board, m)
        self.board.push(m)
        if self.board.is_game_over():
            self.log(f"Fin de partida: {self._mensaje_fin()}")
        return {"ok": True, "uci": m.uci(), "tipo": tipo, **self.estado()}

    def _pose(self, lugar, simbolo):
        """A dónde mandar el brazo para una casilla, el cementerio o el banco (mm y grados)."""
        if lugar == CEMENTERIO:
            if not config.CEMENTERIO_POSES:
                raise RuntimeError("CEMENTERIO_POSES esta vacio en config.py")
            # si hay menos lugares que piezas comidas, se repite el último
            pose = list(config.CEMENTERIO_POSES[min(self.i_cementerio, len(config.CEMENTERIO_POSES) - 1)])
        elif lugar.startswith("BANCO:"):
            s = lugar.split(":")[1]
            pose = list(config.BANCO_POSES[s][self.i_banco.get(s, 0)])
        else:
            fila, col = casilla_a_celda(chess.parse_square(lugar))
            px, py = self.robot.casillero_a_pixel(fila, col, config.LADO)
            pose = self.robot.pixel_a_pose(px, py)
        pose[2] += config.DZ_POR_PIEZA.get(simbolo.lower(), 0.0)
        # La pinza siempre derecha, apuntando hacia abajo: si va inclinada, la pieza cae corrida.
        pose[3:6] = [180.0, 0.0, self._yaw]
        return pose

    def _ejecutar_paso(self, ori, des):
        # un movimiento del brazo: tomar en ori y soltar en des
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
