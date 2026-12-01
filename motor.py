"""Stockfish, el motor que decide las jugadas del robot. En la Pi: sudo apt install stockfish."""

import chess
import chess.engine


class Motor:
    def __init__(self, ruta="stockfish", tiempo=1.0):
        self.tiempo = tiempo
        self.eng = chess.engine.SimpleEngine.popen_uci(ruta)

    def mejor_jugada(self, board):
        """La mejor jugada que encuentra en el tiempo dado, en texto UCI (por ejemplo "e2e4")."""
        return self.eng.play(board, chess.engine.Limit(time=self.tiempo)).move.uci()

    def cerrar(self):
        self.eng.quit()
