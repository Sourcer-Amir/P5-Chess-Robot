"""
Partida de ajedrez contra el robot. La visión la hace el programa de MATLAB (con su propia
ventana); aquí se juega. Se arranca con:  ./correr.sh [--sin-robot] [--sin-motor]
Teclas, con la ventana "Tablero 3D" seleccionada (con el mouse la puedes girar):
  i      : empezar con las piezas que se ven. El robot hace la primera jugada.
  ENTER  : haz tu jugada y presiona ENTER: la reconozco y el robot contesta.
           Si el robot falló a medio movimiento, ENTER lo vuelve a intentar.
  c      : si el robot falló, acomoda tú las piezas y presiona c para darla por hecha.
  q      : salir
"""

import sys

import cv2

import config
from juego import Juego
from vista3d import Vista3D


def mostrar_jugada(quien, r):
    """El texto de una jugada (o de por qué no se pudo) para la terminal y la ventana 3D."""
    errores = {
        "sin_cambio": "No veo ningun cambio. Haz tu jugada y vuelve a presionar ENTER.",
        "no_coincide": "Lo que veo no coincide con ninguna jugada legal. Revisa las piezas y presiona ENTER.",
        "ambigua": "Hay varias jugadas posibles con lo que veo. Acomoda bien las piezas y presiona ENTER.",
        "promocion_ambigua": "No distingo a que pieza promoviste.",
        "fallo_robot": "El robot no pudo completar su jugada. ENTER = reintentar, c = terminarla a mano.",
        "sin_motor": "No hay motor de ajedrez (corriste con --sin-motor).",
    }
    if r.get("ok"):
        txt = f"{quien}: {r['uci']} [{r['tipo']}]" + ("  (jaque)" if r.get("jaque") else "")
    else:
        txt = f"{quien}: {errores.get(r.get('error'), r.get('mensaje') or r)}"
        if r.get("error") == "no_coincide" and r.get("mas_parecida"):
            txt += f" (la jugada legal mas parecida seria {r['mas_parecida']})"
    print("  " + txt)
    return txt


def main():
    juego = Juego(con_robot="--sin-robot" not in sys.argv, con_motor="--sin-motor" not in sys.argv)
    print(__doc__)
    print(f"El robot juega con {'blancas' if config.ROBOT_JUEGA_BLANCAS else 'negras'} y mueve primero.\n")
    vista = Vista3D()
    mensaje, fin = "", None
    try:
        while fin is None:
            juego.actualizar()                      # lee la visión y actualiza los votos
            aviso = {1: "  [vision: SIN MARCO]", 2: "  [vision: sin pose]"}.get(juego.estado_vision, "")
            vista.mostrar(juego, mensaje + aviso)
            tecla = cv2.waitKey(30) & 0xFF          # la tecla se lee en la ventana 3D
            if tecla == ord("q"):
                break
            try:
                if tecla == ord("i"):
                    if juego.board is not None:
                        print("La partida ya empezo. Usa ENTER despues de tu jugada.")
                        continue
                    r = juego.iniciar()
                    if "inicio" in r:
                        print("Piezas:", r["inicio"]["piezas"])
                        mensaje = mostrar_jugada("Robot", r)
                        fin = r.get("mensaje_fin")
                    else:
                        mensaje = r.get("mensaje", str(r))
                        print(mensaje)
                elif tecla in (10, 13):             # ENTER
                    if juego.board is None:
                        print("Primero inicia la partida con i.")
                        continue
                    r = juego.turno()
                    if r["humano"].get("error") == "robot_pendiente":
                        mensaje = mostrar_jugada("Robot (reintento)", r["robot"])
                    else:
                        mensaje = mostrar_jugada("Tu", r["humano"])
                        if "robot" in r:
                            mensaje += " | " + mostrar_jugada("Robot", r["robot"])
                    fin = r.get("mensaje_fin")
                elif tecla == ord("c"):
                    if juego.pendiente is None:
                        print("No hay ninguna jugada pendiente del robot.")
                        continue
                    r = juego.completar_a_mano()
                    mensaje = f"Robot: {r['uci']} terminada a mano. Tu turno."
                    print("  " + mensaje)
                    fin = r.get("mensaje_fin")
            except Exception as e:
                print(f"Error: {e}")
        if fin:
            print("\n" + "=" * 50 + f"\n  {fin}\n" + "=" * 50)
            vista.mostrar(juego, fin)
            cv2.waitKey(5000)
    finally:
        juego.cerrar()
        cv2.destroyAllWindows()


if __name__ == "__main__":
    main()
