"""
Control del brazo UFactory Lite6.
- Convierte un punto del tablero enderezado (píxeles) a la posición del brazo, interpolando
  entre los 9 puntos de calibración. Así se corrigen errores del brazo que cambian según la
  zona del tablero.
- Mueve una pieza de un lugar a otro y, si algo falla, dice en qué paso fue.
Las posiciones van como [x, y, z, roll, pitch, yaw] en mm y grados (igual que en UFactory Studio).
"""

import math
import time
import numpy as np
from xarm.wrapper import XArmAPI

ALTURA_SEGURA = 40.0        # cuántos mm sube el brazo antes de moverse de lado
VEL_LINEAL = 80.0           # velocidad en línea recta (mm/s)
VEL_ARTICULAR_DEG = 30.0    # velocidad al girar las articulaciones (grados/s)
TOL_HOME_DEG = 1.0          # con menos de 1 grado de diferencia ya cuenta como en home


class ControladorLite6:
    def __init__(self, ip="172.23.254.167"):
        self.ip = ip
        self.arm = None
        self.malla = None          # los 9 puntos de calibración
        self.ultimo_error = None   # qué falló la última vez y en qué paso
        self.log = print           # juego.py lo cambia por su versión con la hora
        # La postura de descanso (home), en grados para cada articulación J1..J6.
        self.angulos_home = [0.0, 0.0, 2.5, 0.0, 0.0, 0.0]

    # ------------------------------------------------------------------ conexión
    def conectar(self, sensibilidad_colision=3):
        # se conecta, limpia errores viejos y deja el brazo listo para moverse
        self.arm = XArmAPI(self.ip)
        self.arm.clean_warn()
        self.arm.clean_error()
        self.arm.motion_enable(True)
        self.arm.set_mode(0)
        self.arm.set_state(0)
        time.sleep(1)
        self.arm.set_collision_sensitivity(sensibilidad_colision)

    def desconectar(self):
        if self.arm:
            self.arm.set_state(4)
            self.arm.disconnect()

    def _preparar(self):
        # limpia errores y vuelve a habilitar el brazo antes de cada movimiento
        self.arm.clean_warn()
        self.arm.clean_error()
        self.arm.motion_enable(True)
        self.arm.set_mode(0)
        self.arm.set_state(0)
        time.sleep(0.2)

    # ---------------------------------------------------------------- calibración
    def configurar_calibracion_9puntos(self, puntos):
        """
        Guarda los 9 puntos de calibración (config.PUNTOS_9): una malla de 3x3 sobre el tablero,
        con la posición del brazo ya a la altura para agarrar.
        """
        xs = sorted({float(p["px"]) for p in puntos})
        ys = sorted({float(p["py"]) for p in puntos})
        if len(xs) != 3 or len(ys) != 3 or len(puntos) != 9:
            raise ValueError("La calibracion de 9 puntos necesita una malla 3x3")
        poses = np.zeros((3, 3, 6))
        for p in puntos:
            pose = np.array(p["pose"], float)
            pose[3] %= 360.0                       # -180 y 180 son el mismo ángulo: así no se promedian mal
            poses[ys.index(float(p["py"])), xs.index(float(p["px"]))] = pose
        self.malla = (np.array(xs), np.array(ys), poses)

    def _pose_malla(self, px, py):
        """Busca en cuál de los 4 cuadros de la malla cae el punto y mezcla las posiciones de sus 4
        esquinas según qué tan cerca está de cada una. Las casillas de la orilla quedan un poco
        afuera de la malla y se calculan con el cuadro más cercano."""
        xs, ys, poses = self.malla
        i = 0 if px < xs[1] else 1
        j = 0 if py < ys[1] else 1
        tx = (px - xs[i]) / (xs[i + 1] - xs[i])
        ty = (py - ys[j]) / (ys[j + 1] - ys[j])
        p = ((1 - tx) * (1 - ty) * poses[j, i] + tx * (1 - ty) * poses[j, i + 1]
             + (1 - tx) * ty * poses[j + 1, i] + tx * ty * poses[j + 1, i + 1])
        return [float(v) for v in p]

    def pixel_a_pose(self, px, py):
        """A dónde mandar el brazo para un punto del tablero enderezado (en píxeles)."""
        x, y, z, roll, pitch, yaw = self._pose_malla(px, py)
        if roll > 180.0:
            roll -= 360.0
        return [x, y, z, roll, pitch, yaw]

    def casillero_a_pixel(self, fila, col, lado=800):
        # el centro de una casilla, en píxeles
        tam = lado / 8.0
        return (col * tam) + tam / 2.0, (fila * tam) + tam / 2.0

    # ------------------------------------------------------------------ movimiento
    @staticmethod
    def _a_rad(pose):
        return [pose[0], pose[1], pose[2]] + [math.radians(a) for a in pose[3:6]]

    @staticmethod
    def _arriba(pose, dz=ALTURA_SEGURA):
        # la misma posición pero 40 mm más arriba
        q = list(pose)
        q[2] += dz
        return q

    def _fallo(self, etapa, code, pose_rad=None, extra=""):
        """Guarda e imprime qué movimiento falló y los códigos de error del brazo."""
        err = getattr(self.arm, "error_code", None)
        warn = getattr(self.arm, "warn_code", None)
        estado = getattr(self.arm, "state", None)
        self.ultimo_error = {"etapa": etapa, "code": code, "error_code": err, "warn_code": warn, "estado": estado,
                             "pose": None if pose_rad is None else
                             [round(v, 1) for v in pose_rad[:3]] + [round(math.degrees(a), 1) for a in pose_rad[3:6]]}
        self.log(f"ROBOT FALLO en '{etapa}': code {code} | error_code {err} | warn_code {warn} | estado {estado}"
                 f"{' | ' + extra if extra else ''}")
        if self.ultimo_error["pose"]:
            self.log(f"   pose pedida [mm, grados]: {self.ultimo_error['pose']}")
        if err:
            self.log("   (error_code distinto de 0: buscar el codigo en UFactory Studio; un choque "
                     "suele aparecer como error de colision / corriente anormal)")

    def _mover(self, pose_rad, etapa="movimiento lineal"):
        """Mueve el brazo en línea recta (aquí los ángulos van en radianes)."""
        code = self.arm.set_position(x=pose_rad[0], y=pose_rad[1], z=pose_rad[2],
                                     roll=pose_rad[3], pitch=pose_rad[4], yaw=pose_rad[5],
                                     speed=VEL_LINEAL, is_radian=True, wait=True)
        if code != 0:
            self._fallo(etapa, code, pose_rad)
        return code == 0

    def _acercar(self, pose_rad, etapa):
        """Lleva el brazo desde home hasta arriba de la pieza. Primero intenta en línea recta (así la
        muñeca no gira); si no se puede, calcula los ángulos de las articulaciones."""
        code = self.arm.set_position(x=pose_rad[0], y=pose_rad[1], z=pose_rad[2],
                                     roll=pose_rad[3], pitch=pose_rad[4], yaw=pose_rad[5],
                                     speed=VEL_LINEAL, is_radian=True, wait=True)
        if code == 0:
            return True
        self.log(f"   acercamiento lineal no posible en '{etapa}' (code {code}); se usa cinematica inversa")
        self._preparar()
        return self._ir_articular(pose_rad, etapa)

    def _ir_articular(self, pose_rad, etapa="aproximacion articular"):
        """Llega a una posición calculando el ángulo de cada articulación (cinemática inversa).
        Si no encuentra solución, prueba inclinando la pinza un poquito; si aun así no, intenta en
        línea recta como último recurso."""
        variantes = [(0.0, 0.0), (1.0, 0.0), (-1.0, 0.0), (0.0, 3.0), (0.0, -3.0), (2.0, 5.0), (-2.0, -5.0)]
        for dpitch, dyaw in variantes:
            p = list(pose_rad)
            p[4] += math.radians(dpitch)
            p[5] += math.radians(dyaw)
            code_ik, angulos = self.arm.get_inverse_kinematics(p, input_is_radian=True, return_is_radian=True)
            if code_ik != 0:
                continue
            if (dpitch, dyaw) != (0.0, 0.0):
                self.log(f"   IK sin solucion exacta en '{etapa}'; se usa pitch {dpitch:+.0f} y yaw {dyaw:+.0f} grados")
            actual = self.angulos_actuales()
            if actual is not None:
                giros = [math.degrees(a) - b for a, b in zip(angulos[:6], actual)]
                grande = max(abs(g) for g in giros)
                self.log(f"   giro por articulacion en '{etapa}' (grados): "
                         + ", ".join(f"J{i + 1} {g:+.0f}" for i, g in enumerate(giros))
                         + ("   <-- GIRO GRANDE" if grande > 90 else ""))
            code = self.arm.set_servo_angle(angle=angulos, speed=math.radians(VEL_ARTICULAR_DEG),
                                            is_radian=True, wait=True)
            if code != 0:
                self._fallo(etapa, code, p, "movimiento articular")
                return False
            return True
        self.log(f"   IK sin solucion en '{etapa}' ni con orientacion ajustada; se intenta movimiento lineal")
        return self._mover(pose_rad, etapa + " (lineal)")

    def angulos_actuales(self):
        """Los ángulos actuales de las 6 articulaciones, en grados (None si no se pudieron leer)."""
        code, ang = self.arm.get_servo_angle(is_radian=False)
        if code != 0 or ang is None:
            return None
        return [float(a) for a in ang[:6]]

    def en_home(self, tol=TOL_HOME_DEG):
        # ¿el brazo está en su postura de descanso?
        ang = self.angulos_actuales()
        if ang is None:
            return False
        return max(abs(a - b) for a, b in zip(ang, self.angulos_home)) <= tol

    def ir_a_posicion_home(self, intentos=2):
        """Regresa a home y revisa que de verdad haya llegado."""
        if not self.arm:
            return False
        for k in range(intentos):
            self._preparar()
            code = self.arm.set_servo_angle(angle=self.angulos_home, speed=VEL_ARTICULAR_DEG,
                                            is_radian=False, wait=True)
            ang = self.angulos_actuales()
            dif = None if ang is None else max(abs(a - b) for a, b in zip(ang, self.angulos_home))
            if code == 0 and dif is not None and dif <= TOL_HOME_DEG:
                self.log(f"Home: OK (diferencia maxima {dif:.2f} grados)")
                return True
            self.log(f"Home: NO llego (intento {k + 1}/{intentos}) | code {code} | error_code "
                     f"{getattr(self.arm, 'error_code', None)} | diferencia maxima "
                     f"{'?' if dif is None else f'{dif:.2f}'} grados | angulos {None if ang is None else [round(a, 1) for a in ang]}")
        self.ultimo_error = {"etapa": "volver a home", "code": code,
                             "error_code": getattr(self.arm, "error_code", None), "lleva_pieza": False}
        return False

    def _revisar_llegada(self, pose_rad, etapa):
        """Imprime qué tan lejos quedó el brazo de donde le pedimos (en mm)."""
        code, pos = self.arm.get_position(is_radian=True)
        if code != 0 or pos is None:
            return
        d = [float(pos[i]) - float(pose_rad[i]) for i in range(3)]
        err = math.sqrt(sum(v * v for v in d))
        self.log(f"   llegada '{etapa}': error {err:.2f} mm (dx {d[0]:+.2f}, dy {d[1]:+.2f}, dz {d[2]:+.2f})"
                 + ("   <-- REVISAR" if err > 1.0 else ""))

    def mover_pieza(self, pose_origen, pose_destino):
        """Toma una pieza en pose_origen y la deja en pose_destino. Si algo falla, guarda en qué
        paso fue y si la pieza pudo haberse quedado en la pinza."""
        if not self.arm:
            self.log("Robot no conectado.")
            return False
        self.ultimo_error = None
        self._preparar()

        # 0. Siempre salimos desde home, para llegar con la misma postura con la que calibramos.
        if not self.en_home():
            self.log("   el robot no estaba en home: va primero a home")
            if not self.ir_a_posicion_home():
                return False

        o = self._a_rad(pose_origen)
        d = self._a_rad(pose_destino)
        o_up, d_up = self._arriba(o), self._arriba(d)

        def falla(lleva):
            if self.ultimo_error is not None:
                self.ultimo_error["lleva_pieza"] = lleva
            return False

        # 1. Abrimos la pinza y nos ponemos arriba de la pieza.
        self.abrir_gripper()
        if not self._acercar(o_up, "ir arriba del origen"):
            return falla(False)

        # 2. Bajamos y la agarramos.
        if not self._mover(o, "bajar al origen"):
            return falla(False)
        self._revisar_llegada(o, "origen")
        self.cerrar_gripper()

        # 3. Subimos, nos movemos arriba del destino y bajamos (la pinza sigue cerrada).
        for paso, etapa in ((o_up, "subir con la pieza"), (d_up, "trasladar arriba del destino"),
                            (d, "bajar al destino")):
            if not self._mover(paso, etapa):
                return falla(True)
        self._revisar_llegada(d, "destino")

        # 4. Soltamos y subimos.
        self.abrir_gripper()
        if not self._mover(d_up, "subir despues de soltar"):
            return falla(False)
        self.detener_gripper()

        # 5. Regresamos a home (si no llega, el siguiente movimiento lo vuelve a intentar).
        self.ir_a_posicion_home()
        return True

    # ------------------------------------------------------------------ gripper
    def abrir_gripper(self, espera=1.0):
        self.arm.open_lite6_gripper()
        time.sleep(espera)

    def cerrar_gripper(self, espera=1.5):
        self.arm.close_lite6_gripper()
        time.sleep(espera)

    def detener_gripper(self):
        self.arm.stop_lite6_gripper()