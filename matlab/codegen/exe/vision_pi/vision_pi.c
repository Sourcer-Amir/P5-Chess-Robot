/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * vision_pi.c
 *
 * Code generation for function 'vision_pi'
 *
 */

/* Include files */
#include "vision_pi.h"
#include "dibujar_vista.h"
#include "procesar_frame.h"
#include "raspi.h"
#include "rt_nonfinite.h"
#include "tic.h"
#include "toc.h"
#include "vision_pi_data.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_initialize.h"
#include "vision_pi_internal_types.h"
#include "vision_pi_types.h"
#include "webcam.h"
#include <stdio.h>
#include <string.h>

/* Function Definitions */
void vision_pi(void)
{
  static const char cv[6] = {'K', 'B', 'P', 'N', 'Q', 'R'};
  static unsigned char img[16454016];
  static unsigned char izq[8227008];
  static unsigned char uv[1080000];
  raspi r;
  raspi_internal_codegen_webcam w;
  raspi_internal_codegen_webcam *b_r;
  struct_T expl_temp;
  double dt;
  double fps;
  int i;
  int k;
  bool cfg_reiniciar;
  if (!isInitialized_vision_pi) {
    vision_pi_initialize();
  }
  w.matlabCodegenIsDeleted = true;
  /*  p5: programa que se compila y corre en la Raspberry Pi (sin MATLAB en la
   * Pi). */
  /*    - captura la ZED, hace toda la vision (procesar_frame) y decide la pieza
   * de cada casilla; */
  /*    - manda a Python UNA linea por frame por la salida estandar: */
  /*          S estado altura_mm c1 c2 ... c64 */
  /*      estado: 0 ok, 1 sin marco, 2 fallo la pose. c = simbolo de la casilla
   * (fila 0..7, columna */
  /*      0..7 del plano rectificado, por filas): KQRBNP blancas (azul), kqrbnp
   * negras, '.' vacia. */
  /*    - muestra en la pantalla de la Pi lo que procesa (dibujar_vista +
   * displayImage). */
  /*  Uso en la Pi:  ./correr.sh   (= vision_pi.elf | python3 main.py) */
  /*  Parametros (K, distorsion, colores, umbrales): parametros_pi.m (fijo,
   * copiado de p4). */
  /*  fflush (fuera de cualquier if: Coder lo exige) */
  cfg_reiniciar = true;
  raspi_raspi(&r);
  b_r = &w;
  raspi_webcam(&b_r);
  /*  la ZED: los dos ojos lado a lado */
  fps = 0.0;
  emxInitStruct_struct_T(&expl_temp);
  while (1) {
    double t0_tv_sec;
    char s[64];
    t0_tv_sec = tic(&dt);
    webcam_snapshot(&w, img);
    for (k = 0; k < 3; k++) {
      for (i = 0; i < 2208; i++) {
        memcpy(&izq[k * 2742336 + i * 1242], &img[k * 5484672 + i * 1242],
               1242U * sizeof(unsigned char));
      }
    }
    /*  ojo izquierdo */
    procesar_frame(izq, cfg_reiniciar, &expl_temp);
    cfg_reiniciar = false;
    /*  Las 64 casillas como texto (fila 0..7 del plano, columna 0..7, por
     * filas): '.' vacia, */
    /*  o el simbolo de la pieza (simbolo_pieza). Sin marco o sin pose: todo
     * '.'. */
    for (k = 0; k < 64; k++) {
      s[k] = '.';
    }
    if (!(expl_temp.estado != 0.0)) {
      int i1;
      i1 = (int)expl_temp.n;
      for (k = 0; k < i1; k++) {
        double d;
        d = expl_temp.datos[k];
        if ((d >= 0.0) && (d <= 7.0)) {
          double d1;
          d1 = expl_temp.datos[k + 32];
          if ((d1 >= 0.0) && (d1 <= 7.0)) {
            double d2;
            char c;
            /*  Forma -> pieza y color -> bando (igual que
             * vision.PIEZA_POR_FORMA y BANDO_POR_COLOR de p4): */
            /*    1 cruz = Rey (K) | 2 triangulo = Alfil (B) | 3 cuadrado = Peon
             * (P) */
            /*    4 circulo = Caballo (N) | 5 pentagono = Dama (Q) | 6 y = Torre
             * (R) */
            /*  color 9 (azul) = blancas (mayuscula); 4, 5, 6 (rojo, naranja,
             * amarillo) = negras (minuscula). */
            d2 = expl_temp.datos[k + 64];
            if ((d2 < 1.0) || (d2 > 6.0)) {
              c = '*';
            } else {
              c = cv[(int)d2 - 1];
              if (expl_temp.datos[k + 384] != 9.0) {
                c = (char)(c + 32);
                /*  minuscula */
              }
            }
            s[(int)((d * 8.0 + d1) + 1.0) - 1] = c;
          }
        }
      }
    }
    printf("S %d %.1f", (int)expl_temp.estado, expl_temp.altura_mm);
    fflush(stdout);
    for (k = 0; k < 64; k++) {
      printf(" %c", s[k]);
      fflush(stdout);
    }
    printf("\n");
    fflush(stdout);
    fflush(stdout);
    /*  que Python la reciba ya */
    dibujar_vista(izq, expl_temp.estado, expl_temp.marco, expl_temp.M,
                  expl_temp.plano, expl_temp.altura_mm, expl_temp.n,
                  expl_temp.datos, expl_temp.cont_xy, expl_temp.cont_ini,
                  expl_temp.cont_n, s, fps, uv);
    raspi_displayImage(&r, uv);
    dt = toc(t0_tv_sec, dt);
    if (dt > 0.0) {
      fps = 0.7 * fps + 0.3 / dt;
    }
  }
}

/* End of code generation (vision_pi.c) */
