/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * homografia_verde.c
 *
 * Code generation for function 'homografia_verde'
 *
 */

/* Include files */
#include "homografia_verde.h"
#include "accumarray.h"
#include "any.h"
#include "bwlabel.h"
#include "eye.h"
#include "findHelper.h"
#include "hsv_mascara.h"
#include "minOrMax.h"
#include "mod.h"
#include "morf.h"
#include "ocv_aprox_poligono.h"
#include "ocv_transformacion_perspectiva.h"
#include "puntos_sin_distorsion.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include "sum.h"
#include "trazar_contorno.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static void b_primeros_grandes(const double L[2742336], double n,
                               emxArray_real_T *xs, emxArray_real_T *ys,
                               emxArray_real_T *cuenta);

static void primeros_grandes(const emxArray_real_T *L, double n,
                             emxArray_real_T *xs, emxArray_real_T *ys,
                             emxArray_real_T *cuenta);

/* Function Definitions */
static void b_primeros_grandes(const double L[2742336], double n,
                               emxArray_real_T *xs, emxArray_real_T *ys,
                               emxArray_real_T *cuenta)
{
  static bool B[2742336];
  emxArray_int32_T *r;
  emxArray_real_T *b_L;
  double b_dv[2];
  double *cuenta_data;
  double *xs_data;
  double *ys_data;
  int fy_data;
  int i;
  int k;
  int loop_ub;
  int partialTrueCount;
  int *r1;
  /*  Cuantos pixeles tiene cada etiqueta y, solo para las que tienen >= minimo,
   * su primer pixel */
  /*  en orden de lectura (fila por fila). xs, ys desde 1; 0 en las chicas. */
  b_dv[0] = n;
  fy_data = 0;
  for (i = 0; i < 2742336; i++) {
    if (L[i] > 0.0) {
      fy_data++;
    }
  }
  emxInit_int32_T(&r, 1);
  partialTrueCount = r->size[0];
  r->size[0] = fy_data;
  emxEnsureCapacity_int32_T(r, partialTrueCount);
  r1 = r->data;
  partialTrueCount = 0;
  for (i = 0; i < 2742336; i++) {
    if (L[i] > 0.0) {
      r1[partialTrueCount] = i;
      partialTrueCount++;
    }
  }
  emxInit_real_T(&b_L, 1);
  fy_data = r->size[0];
  partialTrueCount = b_L->size[0];
  b_L->size[0] = r->size[0];
  emxEnsureCapacity_real_T(b_L, partialTrueCount);
  cuenta_data = b_L->data;
  for (i = 0; i < fy_data; i++) {
    cuenta_data[i] = L[r1[i]];
  }
  emxFree_int32_T(&r);
  accumarray(b_L, b_dv, cuenta);
  cuenta_data = cuenta->data;
  emxFree_real_T(&b_L);
  loop_ub = (int)n;
  partialTrueCount = xs->size[0];
  xs->size[0] = (int)n;
  emxEnsureCapacity_real_T(xs, partialTrueCount);
  xs_data = xs->data;
  for (i = 0; i < loop_ub; i++) {
    xs_data[i] = 0.0;
  }
  partialTrueCount = ys->size[0];
  ys->size[0] = (int)n;
  emxEnsureCapacity_real_T(ys, partialTrueCount);
  ys_data = ys->data;
  for (i = 0; i < loop_ub; i++) {
    ys_data[i] = 0.0;
  }
  for (k = 0; k < loop_ub; k++) {
    if (!(cuenta_data[k] < 4000.0)) {
      for (i = 0; i < 2742336; i++) {
        B[i] = (L[i] == (double)k + 1.0);
      }
      bool b_bv[1242];
      b_any(B, b_bv);
      partialTrueCount = e_findHelper(b_bv, &fy_data);
      if (partialTrueCount != 0) {
        bool b_B[2208];
        for (i = 0; i < 2208; i++) {
          b_B[i] = B[(fy_data + 1242 * i) - 1];
        }
        int tmp_size[2];
        f_findHelper(b_B, &partialTrueCount, tmp_size);
        xs_data[k] = partialTrueCount;
        ys_data[k] = fy_data;
        /*  (1): escalar para Coder */
      }
    }
  }
}

static void primeros_grandes(const emxArray_real_T *L, double n,
                             emxArray_real_T *xs, emxArray_real_T *ys,
                             emxArray_real_T *cuenta)
{
  emxArray_boolean_T *B;
  emxArray_int32_T *r;
  emxArray_real_T *b_L;
  double b_dv[2];
  const double *L_data;
  double *cuenta_data;
  double *xs_data;
  double *ys_data;
  int B_size[2];
  int end;
  int fy_data;
  int i;
  int k;
  int loop_ub;
  int partialTrueCount;
  int *r1;
  bool tmp_data[1268];
  bool *B_data;
  L_data = L->data;
  /*  Cuantos pixeles tiene cada etiqueta y, solo para las que tienen >= minimo,
   * su primer pixel */
  /*  en orden de lectura (fila por fila). xs, ys desde 1; 0 en las chicas. */
  b_dv[0] = n;
  end = L->size[0] * L->size[1];
  fy_data = 0;
  for (i = 0; i < end; i++) {
    if (L_data[i] > 0.0) {
      fy_data++;
    }
  }
  emxInit_int32_T(&r, 1);
  partialTrueCount = r->size[0];
  r->size[0] = fy_data;
  emxEnsureCapacity_int32_T(r, partialTrueCount);
  r1 = r->data;
  partialTrueCount = 0;
  for (i = 0; i < end; i++) {
    if (L_data[i] > 0.0) {
      r1[partialTrueCount] = i;
      partialTrueCount++;
    }
  }
  emxInit_real_T(&b_L, 1);
  fy_data = r->size[0];
  partialTrueCount = b_L->size[0];
  b_L->size[0] = r->size[0];
  emxEnsureCapacity_real_T(b_L, partialTrueCount);
  cuenta_data = b_L->data;
  for (i = 0; i < fy_data; i++) {
    cuenta_data[i] = L_data[r1[i]];
  }
  emxFree_int32_T(&r);
  accumarray(b_L, b_dv, cuenta);
  cuenta_data = cuenta->data;
  emxFree_real_T(&b_L);
  loop_ub = (int)n;
  partialTrueCount = xs->size[0];
  xs->size[0] = (int)n;
  emxEnsureCapacity_real_T(xs, partialTrueCount);
  xs_data = xs->data;
  for (i = 0; i < loop_ub; i++) {
    xs_data[i] = 0.0;
  }
  partialTrueCount = ys->size[0];
  ys->size[0] = (int)n;
  emxEnsureCapacity_real_T(ys, partialTrueCount);
  ys_data = ys->data;
  for (i = 0; i < loop_ub; i++) {
    ys_data[i] = 0.0;
  }
  emxInit_boolean_T(&B, 2);
  for (k = 0; k < loop_ub; k++) {
    if (!(cuenta_data[k] < 4000.0)) {
      int b_loop_ub;
      partialTrueCount = B->size[0] * B->size[1];
      B->size[0] = L->size[0];
      b_loop_ub = L->size[1];
      B->size[1] = L->size[1];
      emxEnsureCapacity_boolean_T(B, partialTrueCount);
      B_data = B->data;
      for (i = 0; i < end; i++) {
        B_data[i] = (L_data[i] == (double)k + 1.0);
      }
      partialTrueCount = any(B, tmp_data);
      partialTrueCount = b_findHelper(tmp_data, partialTrueCount, &fy_data);
      if (partialTrueCount != 0) {
        bool b_B_data[2234];
        B_size[1] = L->size[1];
        for (i = 0; i < b_loop_ub; i++) {
          b_B_data[i] = B_data[(fy_data + B->size[0] * i) - 1];
        }
        int tmp_size[2];
        c_findHelper(b_B_data, B_size, &partialTrueCount, tmp_size);
        xs_data[k] = partialTrueCount;
        ys_data[k] = fy_data;
        /*  (1): escalar para Coder */
      }
    }
  }
  emxFree_boolean_T(&B);
}

bool b_homografia_verde(const unsigned char rgb[8227008], double M[9],
                        bool mask[2742336])
{
  static double L[2742336];
  static double b_L[2742336];
  static const signed char iv[8] = {1, 1, 0, -1, -1, -1, 0, 1};
  static const signed char iv1[8] = {0, -1, -1, -1, 0, 1, 1, 1};
  static bool mp[2749240];
  static bool b_bv[2742336];
  static bool b_mask[2742336];
  emxArray_boolean_T *borde;
  emxArray_int32_T *r2;
  emxArray_int32_T *r4;
  emxArray_real_T *P;
  emxArray_real_T *ap;
  emxArray_real_T *b_ap;
  emxArray_real_T *cnt;
  emxArray_real_T *hcnt;
  emxArray_real_T *hx;
  emxArray_real_T *hy;
  emxArray_real_T *r;
  emxArray_real_T *r1;
  emxArray_real_T *r3;
  emxArray_real_T *xs;
  emxArray_real_T *ys;
  double best_int[8];
  double g1[8];
  double g2[8];
  double a;
  double a_g1;
  double a_g2;
  double a_int;
  double n_gen;
  double nf;
  double total;
  double *P_data;
  double *ap_data;
  double *b_ap_data;
  double *cnt_data;
  double *hcnt_data;
  double *hx_data;
  double *hy_data;
  double *r6;
  double *xs_data;
  double *ys_data;
  int b_iindx;
  int i;
  int i1;
  int iindx;
  int k;
  int loop_ub;
  int pasada;
  int *r5;
  bool encontrado;
  bool guard1;
  bool tiene_padre;
  bool *borde_data;
  /*  Igual que vision.obtener_homografia_por_color: mascara del marco verde,
   * contornos con su */
  /*  jerarquia (RETR_TREE, CHAIN_APPROX_SIMPLE), el cuadrilatero interno mas
   * grande y la */
  /*  homografia imagen -> plano lado x lado. rgb: imagen uint8 RGB. */
  /*  Si dist no es cero, rgb es la imagen cruda: la mascara se calcula en ella
   * y cada contorno se */
  /*  pasa a la imagen corregida antes de buscar el cuadrilatero (M queda en
   * coordenadas de la */
  /*  imagen corregida). Asi no hay que corregir la imagen completa. */
  /*  desp = [dx dy]: si rgb es una ventana recortada de la imagen, su esquina
   * sup-izq (0-based) */
  /*  en la imagen completa; los contornos se pasan a coordenadas completas
   * antes de todo lo demas. */
  /*  encontrado = false si no hay marco (M = eye(3) en ese caso). */
  b_hsv_mascara(rgb, b_mask);
  /*  MORPH_CLOSE 7x7 con iterations=2 = 13x13 (OpenCV agranda el rectangulo) */
  e_morf(b_mask);
  /*  Dilatacion (erosionar = false) o erosion (true) binaria, como cv2.dilate /
   * cv2.erode */
  /*  (ancla al centro). Fuera de la imagen: 0 al dilatar, 1 al erosionar (igual
   * que OpenCV). */
  /*  Elemento rectangular lleno: por filas y columnas con sumas acumuladas (4
   * pasadas). */
  c_caja_filas(b_mask, true, b_bv);
  caja_columnas(b_bv, true, mask);
  eye(M);
  encontrado = false;
  /*  Un cuadrilatero de area > 10000 necesita miles de pixeles: las manchas
   * chicas (figuras o */
  /*  huecos) se saltan. No cambia el resultado, solo el tiempo. */
  nf = c_labelingWu_parallel(mask, L);
  memset(&mp[0], 0, 2749240U * sizeof(bool));
  for (i = 0; i < 2208; i++) {
    memcpy(&mp[i * 1244 + 1245], &mask[i * 1242], 1242U * sizeof(bool));
  }
  for (i = 0; i < 2742336; i++) {
    b_mask[i] = !mask[i];
  }
  a = d_labelingWu_parallel(b_mask, b_L);
  /*  fondo y huecos */
  emxInit_boolean_T(&borde, 1);
  loop_ub = (int)(a + 1.0);
  iindx = borde->size[0];
  borde->size[0] = (int)(a + 1.0);
  emxEnsureCapacity_boolean_T(borde, iindx);
  borde_data = borde->data;
  for (i = 0; i < loop_ub; i++) {
    borde_data[i] = false;
  }
  for (i = 0; i < 2208; i++) {
    borde_data[(int)(b_L[1242 * i] + 1.0) - 1] = true;
  }
  for (i = 0; i < 2208; i++) {
    borde_data[(int)(b_L[1242 * i + 1241] + 1.0) - 1] = true;
  }
  for (i = 0; i < 1242; i++) {
    borde_data[(int)(b_L[i] + 1.0) - 1] = true;
  }
  for (i = 0; i < 1242; i++) {
    borde_data[(int)(b_L[i + 2741094] + 1.0) - 1] = true;
  }
  /*  primer pixel (orden de lectura) solo de las regiones grandes: son pocas */
  emxInit_real_T(&xs, 1);
  emxInit_real_T(&ys, 1);
  emxInit_real_T(&cnt, 1);
  b_primeros_grandes(L, nf, xs, ys, cnt);
  cnt_data = cnt->data;
  ys_data = ys->data;
  xs_data = xs->data;
  emxInit_real_T(&hx, 1);
  emxInit_real_T(&hy, 1);
  emxInit_real_T(&hcnt, 1);
  b_primeros_grandes(b_L, a, hx, hy, hcnt);
  hcnt_data = hcnt->data;
  hy_data = hy->data;
  hx_data = hx->data;
  /*  mejores candidatos: el interno mas grande y los dos generales mas grandes.
   */
  /*  Orden: primero los internos (huecos y figuras dentro de un hueco). Las
   * figuras sin padre (p. ej. */
  /*  el borde exterior del marco) solo sirven si no hubo ningun interno, asi
   * que se trazan despues y */
  /*  solo en ese caso: mismo resultado, un contorno largo menos por frame. */
  a_int = -1.0;
  a_g1 = -1.0;
  memset(&best_int[0], 0, 8U * sizeof(double));
  memset(&g1[0], 0, 8U * sizeof(double));
  memset(&g2[0], 0, 8U * sizeof(double));
  a_g2 = -1.0;
  n_gen = 0.0;
  total = nf + a;
  pasada = 0;
  emxInit_real_T(&P, 2);
  emxInit_real_T(&ap, 2);
  emxInit_real_T(&r, 2);
  emxInit_real_T(&r1, 2);
  emxInit_int32_T(&r2, 1);
  emxInit_real_T(&r3, 2);
  emxInit_int32_T(&r4, 2);
  emxInit_real_T(&b_ap, 1);
  while ((pasada < 2) && ((pasada + 1 != 2) || !(a_int > 0.0))) {
    b_iindx = (int)total;
    for (k = 0; k < b_iindx; k++) {
      guard1 = false;
      if ((double)k + 1.0 <= nf) {
        if (!(cnt_data[k] < 4000.0)) {
          double x0;
          x0 = ys_data[k];
          if (ys_data[k] > 1.0) {
            a = b_L[((int)(ys_data[k] - 1.0) + 1242 * ((int)xs_data[k] - 1)) -
                    1];
            if ((a > 0.0) && !borde_data[(int)(a + 1.0) - 1]) {
              tiene_padre = true;
            } else {
              tiene_padre = false;
            }
          } else {
            tiene_padre = false;
          }
          if ((int)tiene_padre == (pasada == 0)) {
            double b_x0;
            double b_y1;
            double s;
            double x1;
            unsigned int cap;
            unsigned int n;
            bool b;
            b_x0 = xs_data[k] + 1.0;
            /*  Sigue un borde como cv2.findContours (icvFetchContour,
             * imgproc/src/contours.cpp): */
            /*  mismo punto inicial, mismo sentido y mismos puntos. */
            /*  m: mascara logica CON un pixel de ceros alrededor. (x0, y0):
             * pixel inicial en m (desde 1): */
            /*    borde externo -> primer pixel de la figura en orden de
             * lectura; */
            /*    borde de hueco -> el pixel de la figura justo a la izquierda
             * del primer pixel del hueco. */
            /*  simple = true: solo los puntos donde cambia la direccion
             * (CHAIN_APPROX_SIMPLE). */
            /*  P: puntos [x y] en coordenadas de la imagen original de OpenCV
             * (desde 0). */
            /*  codigos de cadena 0..7 (icvCodeDeltas) */
            cap = 1024U;
            iindx = P->size[0] * P->size[1];
            P->size[0] = 1024;
            P->size[1] = 2;
            emxEnsureCapacity_real_T(P, iindx);
            P_data = P->data;
            for (i = 0; i < 2048; i++) {
              P_data[i] = 0.0;
            }
            n = 0U;
            s = 4.0;
            do {
              s = b_mod(s - 1.0);
              x1 = b_x0 + (double)iv[(int)(s + 1.0) - 1];
              b_y1 = (x0 + 1.0) + (double)iv1[(int)(s + 1.0) - 1];
              b = mp[((int)b_y1 + 1244 * ((int)x1 - 1)) - 1];
            } while (!(b || (s == 4.0)));
            if ((s == 4.0) && !b) {
              /*  un solo pixel */
              iindx = P->size[0] * P->size[1];
              P->size[0] = 1;
              P->size[1] = 2;
              emxEnsureCapacity_real_T(P, iindx);
              P_data = P->data;
              P_data[0] = b_x0 - 2.0;
              P_data[1] = (ys_data[k] + 1.0) - 2.0;
            } else {
              double prev_s;
              double px;
              double py;
              double x3;
              double y3;
              x3 = b_x0;
              y3 = ys_data[k] + 1.0;
              px = b_x0;
              py = y3;
              prev_s = (double)((unsigned long long)s ^ 4ULL);
              double x4;
              int exitg1;
              bool exitg2;
              do {
                exitg1 = 0;
                x4 = x3;
                a = y3;
                exitg2 = false;
                while (!exitg2 && (s < 15.0)) {
                  s++;
                  a = b_mod(s);
                  x4 = x3 + (double)iv[(int)(a + 1.0) - 1];
                  a = y3 + (double)iv1[(int)(a + 1.0) - 1];
                  if (mp[((int)a + 1244 * ((int)x4 - 1)) - 1]) {
                    exitg2 = true;
                  }
                }
                s = b_mod(s);
                if (s != prev_s) {
                  if (n == cap) {
                    iindx = P->size[0] + (int)cap;
                    loop_ub = ap->size[0] * ap->size[1];
                    ap->size[0] = iindx;
                    ap->size[1] = 2;
                    emxEnsureCapacity_real_T(ap, loop_ub);
                    ap_data = ap->data;
                    loop_ub = P->size[0];
                    for (i = 0; i < 2; i++) {
                      for (i1 = 0; i1 < loop_ub; i1++) {
                        ap_data[i1 + ap->size[0] * i] =
                            P_data[i1 + P->size[0] * i];
                      }
                    }
                    loop_ub = (int)cap;
                    for (i = 0; i < 2; i++) {
                      for (i1 = 0; i1 < loop_ub; i1++) {
                        ap_data[(i1 + P->size[0]) + ap->size[0] * i] = 0.0;
                      }
                    }
                    loop_ub = P->size[0] * P->size[1];
                    P->size[0] = iindx;
                    P->size[1] = 2;
                    emxEnsureCapacity_real_T(P, loop_ub);
                    P_data = P->data;
                    loop_ub = ap->size[0] << 1;
                    for (i = 0; i < loop_ub; i++) {
                      P_data[i] = ap_data[i];
                    }
                    cap <<= 1;
                  }
                  n++;
                  P_data[(int)n - 1] = px - 2.0;
                  P_data[((int)n + P->size[0]) - 1] = py - 2.0;
                  prev_s = s;
                }
                px += (double)iv[(int)(s + 1.0) - 1];
                py += (double)iv1[(int)(s + 1.0) - 1];
                if ((x4 == b_x0) && (a == x0 + 1.0) && (x3 == x1) &&
                    (y3 == b_y1)) {
                  exitg1 = 1;
                } else {
                  x3 = x4;
                  y3 = a;
                  s = b_mod(s + 4.0);
                }
              } while (exitg1 == 0);
              if ((int)n < 1) {
                iindx = 0;
              } else {
                iindx = (int)n;
              }
              for (i = 0; i < 2; i++) {
                for (i1 = 0; i1 < iindx; i1++) {
                  P_data[i1 + iindx * i] = P_data[i1 + P->size[0] * i];
                }
              }
              loop_ub = P->size[0] * P->size[1];
              P->size[0] = iindx;
              P->size[1] = 2;
              emxEnsureCapacity_real_T(P, loop_ub);
              P_data = P->data;
            }
            guard1 = true;
          }
        }
      } else if (pasada + 1 != 2) {
        a = ((double)k + 1.0) - nf;
        if (!(hcnt_data[(int)a - 1] < 4000.0) &&
            !borde_data[(int)(a + 1.0) - 1]) {
          double b_x0;
          double b_y1;
          double s;
          double x0;
          double x1;
          unsigned int cap;
          unsigned int n;
          /*  el borde del hueco empieza en el pixel de la figura a la izquierda
           * de su primer pixel */
          x0 = hx_data[(int)a - 1];
          b_x0 = hy_data[(int)a - 1] + 1.0;
          /*  Sigue un borde como cv2.findContours (icvFetchContour,
           * imgproc/src/contours.cpp): */
          /*  mismo punto inicial, mismo sentido y mismos puntos. */
          /*  m: mascara logica CON un pixel de ceros alrededor. (x0, y0): pixel
           * inicial en m (desde 1): */
          /*    borde externo -> primer pixel de la figura en orden de lectura;
           */
          /*    borde de hueco -> el pixel de la figura justo a la izquierda del
           * primer pixel del hueco. */
          /*  simple = true: solo los puntos donde cambia la direccion
           * (CHAIN_APPROX_SIMPLE). */
          /*  P: puntos [x y] en coordenadas de la imagen original de OpenCV
           * (desde 0). */
          /*  codigos de cadena 0..7 (icvCodeDeltas) */
          cap = 1024U;
          iindx = P->size[0] * P->size[1];
          P->size[0] = 1024;
          P->size[1] = 2;
          emxEnsureCapacity_real_T(P, iindx);
          P_data = P->data;
          for (i = 0; i < 2048; i++) {
            P_data[i] = 0.0;
          }
          n = 0U;
          s = 0.0;
          do {
            s = b_mod(s - 1.0);
            x1 = x0 + (double)iv[(int)(s + 1.0) - 1];
            b_y1 = b_x0 + (double)iv1[(int)(s + 1.0) - 1];
            tiene_padre = mp[((int)b_y1 + 1244 * ((int)x1 - 1)) - 1];
          } while (!(tiene_padre || (s == 0.0)));
          if ((s == 0.0) && !tiene_padre) {
            /*  un solo pixel */
            iindx = P->size[0] * P->size[1];
            P->size[0] = 1;
            P->size[1] = 2;
            emxEnsureCapacity_real_T(P, iindx);
            P_data = P->data;
            P_data[0] = x0 - 2.0;
            P_data[1] = b_x0 - 2.0;
          } else {
            double prev_s;
            double px;
            double py;
            double x3;
            double y3;
            x3 = x0;
            y3 = b_x0;
            px = x0;
            py = b_x0;
            prev_s = (double)((unsigned long long)s ^ 4ULL);
            double x4;
            int exitg1;
            bool exitg2;
            do {
              exitg1 = 0;
              x4 = x3;
              a = y3;
              exitg2 = false;
              while (!exitg2 && (s < 15.0)) {
                s++;
                a = b_mod(s);
                x4 = x3 + (double)iv[(int)(a + 1.0) - 1];
                a = y3 + (double)iv1[(int)(a + 1.0) - 1];
                if (mp[((int)a + 1244 * ((int)x4 - 1)) - 1]) {
                  exitg2 = true;
                }
              }
              s = b_mod(s);
              if (s != prev_s) {
                if (n == cap) {
                  iindx = P->size[0] + (int)cap;
                  loop_ub = ap->size[0] * ap->size[1];
                  ap->size[0] = iindx;
                  ap->size[1] = 2;
                  emxEnsureCapacity_real_T(ap, loop_ub);
                  ap_data = ap->data;
                  loop_ub = P->size[0];
                  for (i = 0; i < 2; i++) {
                    for (i1 = 0; i1 < loop_ub; i1++) {
                      ap_data[i1 + ap->size[0] * i] =
                          P_data[i1 + P->size[0] * i];
                    }
                  }
                  loop_ub = (int)cap;
                  for (i = 0; i < 2; i++) {
                    for (i1 = 0; i1 < loop_ub; i1++) {
                      ap_data[(i1 + P->size[0]) + ap->size[0] * i] = 0.0;
                    }
                  }
                  loop_ub = P->size[0] * P->size[1];
                  P->size[0] = iindx;
                  P->size[1] = 2;
                  emxEnsureCapacity_real_T(P, loop_ub);
                  P_data = P->data;
                  loop_ub = ap->size[0] << 1;
                  for (i = 0; i < loop_ub; i++) {
                    P_data[i] = ap_data[i];
                  }
                  cap <<= 1;
                }
                n++;
                P_data[(int)n - 1] = px - 2.0;
                P_data[((int)n + P->size[0]) - 1] = py - 2.0;
                prev_s = s;
              }
              px += (double)iv[(int)(s + 1.0) - 1];
              py += (double)iv1[(int)(s + 1.0) - 1];
              if ((x4 == x0) && (a == b_x0) && (x3 == x1) && (y3 == b_y1)) {
                exitg1 = 1;
              } else {
                x3 = x4;
                y3 = a;
                s = b_mod(s + 4.0);
              }
            } while (exitg1 == 0);
            if ((int)n < 1) {
              iindx = 0;
            } else {
              iindx = (int)n;
            }
            for (i = 0; i < 2; i++) {
              for (i1 = 0; i1 < iindx; i1++) {
                P_data[i1 + iindx * i] = P_data[i1 + P->size[0] * i];
              }
            }
            loop_ub = P->size[0] * P->size[1];
            P->size[0] = iindx;
            P->size[1] = 2;
            emxEnsureCapacity_real_T(P, loop_ub);
            P_data = P->data;
          }
          tiene_padre = true;
          guard1 = true;
        }
      }
      if (guard1) {
        /*  de la ventana a la imagen completa */
        loop_ub = P->size[0];
        iindx = ap->size[0] * ap->size[1];
        ap->size[0] = P->size[0];
        ap->size[1] = 2;
        emxEnsureCapacity_real_T(ap, iindx);
        ap_data = ap->data;
        for (i = 0; i < loop_ub; i++) {
          ap_data[i] = P_data[i];
          ap_data[i + ap->size[0]] = P_data[i + P->size[0]];
        }
        puntos_sin_distorsion(ap, P);
        P_data = P->data;
        /*  el contorno, a la imagen corregida */
        /*  cv2.arcLength(P, True): perimetro del poligono cerrado. */
        if (P->size[0] < 2) {
          a = 0.0;
        } else {
          iindx = P->size[0];
          loop_ub = r2->size[0];
          r2->size[0] = P->size[0];
          emxEnsureCapacity_int32_T(r2, loop_ub);
          r5 = r2->data;
          for (i = 0; i <= iindx - 2; i++) {
            r5[i] = i + 1;
          }
          r5[P->size[0] - 1] = 0;
          loop_ub = ap->size[0] * ap->size[1];
          ap->size[0] = P->size[0];
          ap->size[1] = 2;
          emxEnsureCapacity_real_T(ap, loop_ub);
          ap_data = ap->data;
          for (i = 0; i < 2; i++) {
            for (i1 = 0; i1 < iindx; i1++) {
              ap_data[i1 + ap->size[0] * i] = P_data[r5[i1] + P->size[0] * i];
            }
          }
          iindx = r3->size[0] * r3->size[1];
          r3->size[0] = P->size[0];
          r3->size[1] = 2;
          emxEnsureCapacity_real_T(r3, iindx);
          r6 = r3->data;
          loop_ub = ap->size[0] << 1;
          for (i = 0; i < loop_ub; i++) {
            a = ap_data[i] - P_data[i];
            r6[i] = a * a;
          }
          sum(r3, b_ap);
          b_sqrt(b_ap);
          a = b_sum(b_ap);
        }
        ocv_aprox_poligono(P, 0.05 * a, ap);
        ap_data = ap->data;
        if (ap->size[0] == 4) {
          /*  cv2.contourArea: area del poligono (formula del cordon), sin
           * signo. */
          iindx = r4->size[0] * r4->size[1];
          r4->size[0] = 1;
          r4->size[1] = 4;
          emxEnsureCapacity_int32_T(r4, iindx);
          r5 = r4->data;
          r5[0] = 1;
          r5[1] = 2;
          r5[2] = 3;
          r5[3] = 0;
          iindx = r->size[0] * r->size[1];
          r->size[0] = 1;
          r->size[1] = 4;
          emxEnsureCapacity_real_T(r, iindx);
          P_data = r->data;
          for (i = 0; i < 4; i++) {
            P_data[i] = ap_data[r5[i] + ap->size[0]];
          }
          iindx = r4->size[0] * r4->size[1];
          r4->size[0] = 1;
          r4->size[1] = 4;
          emxEnsureCapacity_int32_T(r4, iindx);
          r5 = r4->data;
          r5[0] = 1;
          r5[1] = 2;
          r5[2] = 3;
          r5[3] = 0;
          iindx = r1->size[0] * r1->size[1];
          r1->size[0] = 1;
          r1->size[1] = 4;
          emxEnsureCapacity_real_T(r1, iindx);
          r6 = r1->data;
          for (i = 0; i < 4; i++) {
            r6[i] = ap_data[r5[i]];
          }
          iindx = b_ap->size[0];
          b_ap->size[0] = 4;
          emxEnsureCapacity_real_T(b_ap, iindx);
          b_ap_data = b_ap->data;
          b_ap_data[0] = ap_data[0] * P_data[0] - r6[0] * ap_data[ap->size[0]];
          b_ap_data[1] =
              P_data[1] * ap_data[1] - r6[1] * ap_data[ap->size[0] + 1];
          b_ap_data[2] =
              P_data[2] * ap_data[2] - r6[2] * ap_data[ap->size[0] + 2];
          b_ap_data[3] =
              P_data[3] * ap_data[3] - r6[3] * ap_data[ap->size[0] + 3];
          a = fabs(b_sum(b_ap)) / 2.0;
          if (!(a <= 10000.0)) {
            n_gen++;
            /*  tamano fijo 4x2 */
            if (a > a_g1) {
              memcpy(&g2[0], &g1[0], 8U * sizeof(double));
              a_g2 = a_g1;
              for (i = 0; i < 2; i++) {
                iindx = i << 2;
                g1[iindx] = ap_data[ap->size[0] * i];
                g1[iindx + 1] = ap_data[ap->size[0] * i + 1];
                g1[iindx + 2] = ap_data[ap->size[0] * i + 2];
                g1[iindx + 3] = ap_data[ap->size[0] * i + 3];
              }
              a_g1 = a;
            } else if (a > a_g2) {
              for (i = 0; i < 2; i++) {
                loop_ub = i << 2;
                g2[loop_ub] = ap_data[ap->size[0] * i];
                g2[loop_ub + 1] = ap_data[ap->size[0] * i + 1];
                g2[loop_ub + 2] = ap_data[ap->size[0] * i + 2];
                g2[loop_ub + 3] = ap_data[ap->size[0] * i + 3];
              }
              a_g2 = a;
            }
            if (tiene_padre && (a > a_int)) {
              for (i = 0; i < 2; i++) {
                loop_ub = i << 2;
                best_int[loop_ub] = ap_data[ap->size[0] * i];
                best_int[loop_ub + 1] = ap_data[ap->size[0] * i + 1];
                best_int[loop_ub + 2] = ap_data[ap->size[0] * i + 2];
                best_int[loop_ub + 3] = ap_data[ap->size[0] * i + 3];
              }
              a_int = a;
            }
          }
        }
      }
    }
    pasada++;
  }
  emxFree_real_T(&b_ap);
  emxFree_int32_T(&r4);
  emxFree_real_T(&r3);
  emxFree_int32_T(&r2);
  emxFree_real_T(&r1);
  emxFree_real_T(&r);
  emxFree_real_T(&hcnt);
  emxFree_real_T(&hy);
  emxFree_real_T(&hx);
  emxFree_real_T(&cnt);
  emxFree_real_T(&ys);
  emxFree_real_T(&xs);
  emxFree_real_T(&ap);
  emxFree_real_T(&P);
  emxFree_boolean_T(&borde);
  guard1 = false;
  if (a_int > 0.0) {
    memcpy(&g1[0], &best_int[0], 8U * sizeof(double));
    guard1 = true;
  } else if (n_gen >= 2.0) {
    memcpy(&g1[0], &g2[0], 8U * sizeof(double));
    guard1 = true;
  } else if (n_gen == 1.0) {
    guard1 = true;
  }
  if (guard1) {
    double dif[4];
    double suma[4];
    suma[0] = g1[0] + g1[4];
    dif[0] = g1[4] - g1[0];
    suma[1] = g1[1] + g1[5];
    dif[1] = g1[5] - g1[1];
    suma[2] = g1[2] + g1[6];
    dif[2] = g1[6] - g1[2];
    suma[3] = g1[3] + g1[7];
    dif[3] = g1[7] - g1[3];
    minimum(suma, &loop_ub);
    maximum(suma, &iindx);
    minimum(dif, &pasada);
    maximum(dif, &b_iindx);
    for (i = 0; i < 2; i++) {
      int best_int_tmp;
      best_int_tmp = i << 2;
      best_int[best_int_tmp] = g1[(loop_ub + best_int_tmp) - 1];
      best_int[best_int_tmp + 1] = g1[(pasada + best_int_tmp) - 1];
      best_int[best_int_tmp + 2] = g1[(iindx + best_int_tmp) - 1];
      best_int[best_int_tmp + 3] = g1[(b_iindx + best_int_tmp) - 1];
    }
    ocv_transformacion_perspectiva(best_int, M);
    encontrado = true;
  }
  return encontrado;
}

bool homografia_verde(const emxArray_uint8_T *rgb, const double desp[2],
                      emxArray_boolean_T *mask, double M[9])
{
  static const signed char iv[8] = {1, 1, 0, -1, -1, -1, 0, 1};
  static const signed char iv1[8] = {0, -1, -1, -1, 0, 1, 1, 1};
  emxArray_boolean_T *b_mask;
  emxArray_boolean_T *mp;
  emxArray_int32_T *r2;
  emxArray_int32_T *r4;
  emxArray_real_T *L;
  emxArray_real_T *Lf;
  emxArray_real_T *P;
  emxArray_real_T *ap;
  emxArray_real_T *b_ap;
  emxArray_real_T *cnt;
  emxArray_real_T *hcnt;
  emxArray_real_T *hx;
  emxArray_real_T *hy;
  emxArray_real_T *r;
  emxArray_real_T *r1;
  emxArray_real_T *r3;
  emxArray_real_T *xs;
  emxArray_real_T *ys;
  double best_int[8];
  double g1[8];
  double g2[8];
  double a;
  double a_g1;
  double a_g2;
  double a_int;
  double n_gen;
  double nf;
  double total;
  double *Lf_data;
  double *P_data;
  double *ap_data;
  double *b_ap_data;
  double *cnt_data;
  double *hcnt_data;
  double *hx_data;
  double *hy_data;
  double *r6;
  double *xs_data;
  double *ys_data;
  int tmp_data[2234];
  int b_tmp_data[1268];
  int b_loop_ub;
  int best_int_tmp;
  int cap_idx_0;
  int i;
  int i1;
  int k;
  int loop_ub;
  int pasada;
  int *r5;
  bool encontrado;
  bool guard1;
  bool tiene_padre;
  bool *b_mask_data;
  bool *mask_data;
  bool *mp_data;
  /*  Igual que vision.obtener_homografia_por_color: mascara del marco verde,
   * contornos con su */
  /*  jerarquia (RETR_TREE, CHAIN_APPROX_SIMPLE), el cuadrilatero interno mas
   * grande y la */
  /*  homografia imagen -> plano lado x lado. rgb: imagen uint8 RGB. */
  /*  Si dist no es cero, rgb es la imagen cruda: la mascara se calcula en ella
   * y cada contorno se */
  /*  pasa a la imagen corregida antes de buscar el cuadrilatero (M queda en
   * coordenadas de la */
  /*  imagen corregida). Asi no hay que corregir la imagen completa. */
  /*  desp = [dx dy]: si rgb es una ventana recortada de la imagen, su esquina
   * sup-izq (0-based) */
  /*  en la imagen completa; los contornos se pasan a coordenadas completas
   * antes de todo lo demas. */
  /*  encontrado = false si no hay marco (M = eye(3) en ese caso). */
  hsv_mascara(rgb, mask);
  /*  MORPH_CLOSE 7x7 con iterations=2 = 13x13 (OpenCV agranda el rectangulo) */
  morf(mask);
  b_morf(mask);
  mask_data = mask->data;
  eye(M);
  encontrado = false;
  /*  Un cuadrilatero de area > 10000 necesita miles de pixeles: las manchas
   * chicas (figuras o */
  /*  huecos) se saltan. No cambia el resultado, solo el tiempo. */
  emxInit_real_T(&L, 2);
  nf = bwlabel(mask, L);
  emxInit_boolean_T(&mp, 2);
  loop_ub = mp->size[0] * mp->size[1];
  mp->size[0] = (short)(mask->size[0] + 2);
  mp->size[1] = (short)(mask->size[1] + 2);
  emxEnsureCapacity_boolean_T(mp, loop_ub);
  mp_data = mp->data;
  loop_ub = (short)(mask->size[0] + 2) * (short)(mask->size[1] + 2);
  for (i = 0; i < loop_ub; i++) {
    mp_data[i] = false;
  }
  if ((short)(mask->size[0] + 2) - 1 < 2) {
    pasada = -1;
    loop_ub = 1;
  } else {
    pasada = 0;
    loop_ub = (short)(mask->size[0] + 2);
  }
  if ((short)(mask->size[1] + 2) - 1 < 2) {
    best_int_tmp = -1;
    b_loop_ub = 1;
  } else {
    best_int_tmp = 0;
    b_loop_ub = (short)(mask->size[1] + 2);
  }
  cap_idx_0 = (loop_ub - pasada) - 2;
  loop_ub = (b_loop_ub - best_int_tmp) - 2;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < cap_idx_0; i1++) {
      mp_data[((pasada + i1) + mp->size[0] * ((best_int_tmp + i) + 1)) + 1] =
          mask_data[i1 + cap_idx_0 * i];
    }
  }
  emxInit_boolean_T(&b_mask, 2);
  loop_ub = b_mask->size[0] * b_mask->size[1];
  b_mask->size[0] = mask->size[0];
  b_mask->size[1] = mask->size[1];
  emxEnsureCapacity_boolean_T(b_mask, loop_ub);
  b_mask_data = b_mask->data;
  loop_ub = mask->size[0] * mask->size[1];
  for (i = 0; i < loop_ub; i++) {
    b_mask_data[i] = !mask_data[i];
  }
  emxInit_real_T(&Lf, 2);
  a = b_bwlabel(b_mask, Lf);
  Lf_data = Lf->data;
  emxFree_boolean_T(&b_mask);
  /*  fondo y huecos */
  emxInit_boolean_T(&mask, 1);
  b_loop_ub = (int)(a + 1.0);
  loop_ub = mask->size[0];
  mask->size[0] = (int)(a + 1.0);
  emxEnsureCapacity_boolean_T(mask, loop_ub);
  mask_data = mask->data;
  for (i = 0; i < b_loop_ub; i++) {
    mask_data[i] = false;
  }
  loop_ub = Lf->size[1];
  for (i = 0; i < loop_ub; i++) {
    tmp_data[i] = (int)(Lf_data[Lf->size[0] * i] + 1.0);
  }
  for (i = 0; i < loop_ub; i++) {
    mask_data[tmp_data[i] - 1] = true;
  }
  for (i = 0; i < loop_ub; i++) {
    tmp_data[i] = (int)(Lf_data[(Lf->size[0] + Lf->size[0] * i) - 1] + 1.0);
  }
  for (i = 0; i < loop_ub; i++) {
    mask_data[tmp_data[i] - 1] = true;
  }
  loop_ub = Lf->size[0];
  for (i = 0; i < loop_ub; i++) {
    b_tmp_data[i] = (int)(Lf_data[i] + 1.0);
  }
  for (i = 0; i < loop_ub; i++) {
    mask_data[b_tmp_data[i] - 1] = true;
  }
  for (i = 0; i < loop_ub; i++) {
    b_tmp_data[i] = (int)(Lf_data[i + Lf->size[0] * (Lf->size[1] - 1)] + 1.0);
  }
  for (i = 0; i < loop_ub; i++) {
    mask_data[b_tmp_data[i] - 1] = true;
  }
  /*  primer pixel (orden de lectura) solo de las regiones grandes: son pocas */
  emxInit_real_T(&xs, 1);
  emxInit_real_T(&ys, 1);
  emxInit_real_T(&cnt, 1);
  primeros_grandes(L, nf, xs, ys, cnt);
  cnt_data = cnt->data;
  ys_data = ys->data;
  xs_data = xs->data;
  emxFree_real_T(&L);
  emxInit_real_T(&hx, 1);
  emxInit_real_T(&hy, 1);
  emxInit_real_T(&hcnt, 1);
  primeros_grandes(Lf, a, hx, hy, hcnt);
  hcnt_data = hcnt->data;
  hy_data = hy->data;
  hx_data = hx->data;
  /*  mejores candidatos: el interno mas grande y los dos generales mas grandes.
   */
  /*  Orden: primero los internos (huecos y figuras dentro de un hueco). Las
   * figuras sin padre (p. ej. */
  /*  el borde exterior del marco) solo sirven si no hubo ningun interno, asi
   * que se trazan despues y */
  /*  solo en ese caso: mismo resultado, un contorno largo menos por frame. */
  a_int = -1.0;
  a_g1 = -1.0;
  memset(&best_int[0], 0, 8U * sizeof(double));
  memset(&g1[0], 0, 8U * sizeof(double));
  memset(&g2[0], 0, 8U * sizeof(double));
  a_g2 = -1.0;
  n_gen = 0.0;
  total = nf + a;
  pasada = 0;
  emxInit_real_T(&P, 2);
  emxInit_real_T(&ap, 2);
  emxInit_real_T(&r, 2);
  emxInit_real_T(&r1, 2);
  emxInit_int32_T(&r2, 1);
  emxInit_real_T(&r3, 2);
  emxInit_int32_T(&r4, 2);
  emxInit_real_T(&b_ap, 1);
  while ((pasada < 2) && ((pasada + 1 != 2) || !(a_int > 0.0))) {
    best_int_tmp = (int)total;
    for (k = 0; k < best_int_tmp; k++) {
      guard1 = false;
      if ((double)k + 1.0 <= nf) {
        if (!(cnt_data[k] < 4000.0)) {
          if (ys_data[k] > 1.0) {
            a = Lf_data[((int)(ys_data[k] - 1.0) +
                         Lf->size[0] * ((int)xs_data[k] - 1)) -
                        1];
            if ((a > 0.0) && !mask_data[(int)(a + 1.0) - 1]) {
              tiene_padre = true;
            } else {
              tiene_padre = false;
            }
          } else {
            tiene_padre = false;
          }
          if ((int)tiene_padre == (pasada == 0)) {
            trazar_contorno(mp, xs_data[k] + 1.0, ys_data[k] + 1.0, P);
            P_data = P->data;
            guard1 = true;
          }
        }
      } else if (pasada + 1 != 2) {
        a = ((double)k + 1.0) - nf;
        if (!(hcnt_data[(int)a - 1] < 4000.0) &&
            !mask_data[(int)(a + 1.0) - 1]) {
          double b_y0;
          double b_y1;
          double s;
          double x0;
          double x1;
          unsigned int cap;
          unsigned int n;
          /*  el borde del hueco empieza en el pixel de la figura a la izquierda
           * de su primer pixel */
          x0 = hx_data[(int)a - 1];
          b_y0 = hy_data[(int)a - 1] + 1.0;
          /*  Sigue un borde como cv2.findContours (icvFetchContour,
           * imgproc/src/contours.cpp): */
          /*  mismo punto inicial, mismo sentido y mismos puntos. */
          /*  m: mascara logica CON un pixel de ceros alrededor. (x0, y0): pixel
           * inicial en m (desde 1): */
          /*    borde externo -> primer pixel de la figura en orden de lectura;
           */
          /*    borde de hueco -> el pixel de la figura justo a la izquierda del
           * primer pixel del hueco. */
          /*  simple = true: solo los puntos donde cambia la direccion
           * (CHAIN_APPROX_SIMPLE). */
          /*  P: puntos [x y] en coordenadas de la imagen original de OpenCV
           * (desde 0). */
          /*  codigos de cadena 0..7 (icvCodeDeltas) */
          cap = 1024U;
          loop_ub = P->size[0] * P->size[1];
          P->size[0] = 1024;
          P->size[1] = 2;
          emxEnsureCapacity_real_T(P, loop_ub);
          P_data = P->data;
          for (i = 0; i < 2048; i++) {
            P_data[i] = 0.0;
          }
          n = 0U;
          s = 0.0;
          do {
            s = b_mod(s - 1.0);
            x1 = x0 + (double)iv[(int)(s + 1.0) - 1];
            b_y1 = b_y0 + (double)iv1[(int)(s + 1.0) - 1];
            tiene_padre =
                mp_data[((int)b_y1 + mp->size[0] * ((int)x1 - 1)) - 1];
          } while (!(tiene_padre || (s == 0.0)));
          if ((s == 0.0) && !tiene_padre) {
            /*  un solo pixel */
            loop_ub = P->size[0] * P->size[1];
            P->size[0] = 1;
            P->size[1] = 2;
            emxEnsureCapacity_real_T(P, loop_ub);
            P_data = P->data;
            P_data[0] = x0 - 2.0;
            P_data[1] = b_y0 - 2.0;
          } else {
            double prev_s;
            double px;
            double py;
            double x3;
            double y3;
            x3 = x0;
            y3 = b_y0;
            px = x0;
            py = b_y0;
            prev_s = (double)((unsigned long long)s ^ 4ULL);
            double x4;
            int exitg1;
            bool exitg2;
            do {
              exitg1 = 0;
              x4 = x3;
              a = y3;
              exitg2 = false;
              while (!exitg2 && (s < 15.0)) {
                s++;
                a = b_mod(s);
                x4 = x3 + (double)iv[(int)(a + 1.0) - 1];
                a = y3 + (double)iv1[(int)(a + 1.0) - 1];
                if (mp_data[((int)a + mp->size[0] * ((int)x4 - 1)) - 1]) {
                  exitg2 = true;
                }
              }
              s = b_mod(s);
              if (s != prev_s) {
                if (n == cap) {
                  b_loop_ub = P->size[0] + (int)cap;
                  loop_ub = ap->size[0] * ap->size[1];
                  ap->size[0] = b_loop_ub;
                  ap->size[1] = 2;
                  emxEnsureCapacity_real_T(ap, loop_ub);
                  ap_data = ap->data;
                  loop_ub = P->size[0];
                  for (i = 0; i < 2; i++) {
                    for (i1 = 0; i1 < loop_ub; i1++) {
                      ap_data[i1 + ap->size[0] * i] =
                          P_data[i1 + P->size[0] * i];
                    }
                  }
                  loop_ub = (int)cap;
                  for (i = 0; i < 2; i++) {
                    for (i1 = 0; i1 < loop_ub; i1++) {
                      ap_data[(i1 + P->size[0]) + ap->size[0] * i] = 0.0;
                    }
                  }
                  loop_ub = P->size[0] * P->size[1];
                  P->size[0] = b_loop_ub;
                  P->size[1] = 2;
                  emxEnsureCapacity_real_T(P, loop_ub);
                  P_data = P->data;
                  loop_ub = ap->size[0] << 1;
                  for (i = 0; i < loop_ub; i++) {
                    P_data[i] = ap_data[i];
                  }
                  cap <<= 1;
                }
                n++;
                P_data[(int)n - 1] = px - 2.0;
                P_data[((int)n + P->size[0]) - 1] = py - 2.0;
                prev_s = s;
              }
              px += (double)iv[(int)(s + 1.0) - 1];
              py += (double)iv1[(int)(s + 1.0) - 1];
              if ((x4 == x0) && (a == b_y0) && (x3 == x1) && (y3 == b_y1)) {
                exitg1 = 1;
              } else {
                x3 = x4;
                y3 = a;
                s = b_mod(s + 4.0);
              }
            } while (exitg1 == 0);
            if ((int)n < 1) {
              b_loop_ub = 0;
            } else {
              b_loop_ub = (int)n;
            }
            for (i = 0; i < 2; i++) {
              for (i1 = 0; i1 < b_loop_ub; i1++) {
                P_data[i1 + b_loop_ub * i] = P_data[i1 + P->size[0] * i];
              }
            }
            loop_ub = P->size[0] * P->size[1];
            P->size[0] = b_loop_ub;
            P->size[1] = 2;
            emxEnsureCapacity_real_T(P, loop_ub);
            P_data = P->data;
          }
          tiene_padre = true;
          guard1 = true;
        }
      }
      if (guard1) {
        /*  de la ventana a la imagen completa */
        b_loop_ub = P->size[0];
        loop_ub = ap->size[0] * ap->size[1];
        ap->size[0] = P->size[0];
        ap->size[1] = 2;
        emxEnsureCapacity_real_T(ap, loop_ub);
        ap_data = ap->data;
        for (i = 0; i < b_loop_ub; i++) {
          ap_data[i] = P_data[i] + desp[0];
          ap_data[i + ap->size[0]] = P_data[i + P->size[0]] + desp[1];
        }
        puntos_sin_distorsion(ap, P);
        P_data = P->data;
        /*  el contorno, a la imagen corregida */
        /*  cv2.arcLength(P, True): perimetro del poligono cerrado. */
        if (P->size[0] < 2) {
          a = 0.0;
        } else {
          b_loop_ub = P->size[0];
          loop_ub = r2->size[0];
          r2->size[0] = P->size[0];
          emxEnsureCapacity_int32_T(r2, loop_ub);
          r5 = r2->data;
          for (i = 0; i <= b_loop_ub - 2; i++) {
            r5[i] = i + 1;
          }
          r5[P->size[0] - 1] = 0;
          loop_ub = ap->size[0] * ap->size[1];
          ap->size[0] = P->size[0];
          ap->size[1] = 2;
          emxEnsureCapacity_real_T(ap, loop_ub);
          ap_data = ap->data;
          for (i = 0; i < 2; i++) {
            for (i1 = 0; i1 < b_loop_ub; i1++) {
              ap_data[i1 + ap->size[0] * i] = P_data[r5[i1] + P->size[0] * i];
            }
          }
          loop_ub = r3->size[0] * r3->size[1];
          r3->size[0] = P->size[0];
          r3->size[1] = 2;
          emxEnsureCapacity_real_T(r3, loop_ub);
          r6 = r3->data;
          loop_ub = ap->size[0] << 1;
          for (i = 0; i < loop_ub; i++) {
            a = ap_data[i] - P_data[i];
            r6[i] = a * a;
          }
          sum(r3, b_ap);
          b_sqrt(b_ap);
          a = b_sum(b_ap);
        }
        ocv_aprox_poligono(P, 0.05 * a, ap);
        ap_data = ap->data;
        if (ap->size[0] == 4) {
          /*  cv2.contourArea: area del poligono (formula del cordon), sin
           * signo. */
          loop_ub = r4->size[0] * r4->size[1];
          r4->size[0] = 1;
          r4->size[1] = 4;
          emxEnsureCapacity_int32_T(r4, loop_ub);
          r5 = r4->data;
          r5[0] = 1;
          r5[1] = 2;
          r5[2] = 3;
          r5[3] = 0;
          loop_ub = r->size[0] * r->size[1];
          r->size[0] = 1;
          r->size[1] = 4;
          emxEnsureCapacity_real_T(r, loop_ub);
          P_data = r->data;
          for (i = 0; i < 4; i++) {
            P_data[i] = ap_data[r5[i] + ap->size[0]];
          }
          loop_ub = r4->size[0] * r4->size[1];
          r4->size[0] = 1;
          r4->size[1] = 4;
          emxEnsureCapacity_int32_T(r4, loop_ub);
          r5 = r4->data;
          r5[0] = 1;
          r5[1] = 2;
          r5[2] = 3;
          r5[3] = 0;
          loop_ub = r1->size[0] * r1->size[1];
          r1->size[0] = 1;
          r1->size[1] = 4;
          emxEnsureCapacity_real_T(r1, loop_ub);
          r6 = r1->data;
          for (i = 0; i < 4; i++) {
            r6[i] = ap_data[r5[i]];
          }
          loop_ub = b_ap->size[0];
          b_ap->size[0] = 4;
          emxEnsureCapacity_real_T(b_ap, loop_ub);
          b_ap_data = b_ap->data;
          b_ap_data[0] = ap_data[0] * P_data[0] - r6[0] * ap_data[ap->size[0]];
          b_ap_data[1] =
              P_data[1] * ap_data[1] - r6[1] * ap_data[ap->size[0] + 1];
          b_ap_data[2] =
              P_data[2] * ap_data[2] - r6[2] * ap_data[ap->size[0] + 2];
          b_ap_data[3] =
              P_data[3] * ap_data[3] - r6[3] * ap_data[ap->size[0] + 3];
          a = fabs(b_sum(b_ap)) / 2.0;
          if (!(a <= 10000.0)) {
            n_gen++;
            /*  tamano fijo 4x2 */
            if (a > a_g1) {
              memcpy(&g2[0], &g1[0], 8U * sizeof(double));
              a_g2 = a_g1;
              for (i = 0; i < 2; i++) {
                loop_ub = i << 2;
                g1[loop_ub] = ap_data[ap->size[0] * i];
                g1[loop_ub + 1] = ap_data[ap->size[0] * i + 1];
                g1[loop_ub + 2] = ap_data[ap->size[0] * i + 2];
                g1[loop_ub + 3] = ap_data[ap->size[0] * i + 3];
              }
              a_g1 = a;
            } else if (a > a_g2) {
              for (i = 0; i < 2; i++) {
                loop_ub = i << 2;
                g2[loop_ub] = ap_data[ap->size[0] * i];
                g2[loop_ub + 1] = ap_data[ap->size[0] * i + 1];
                g2[loop_ub + 2] = ap_data[ap->size[0] * i + 2];
                g2[loop_ub + 3] = ap_data[ap->size[0] * i + 3];
              }
              a_g2 = a;
            }
            if (tiene_padre && (a > a_int)) {
              for (i = 0; i < 2; i++) {
                loop_ub = i << 2;
                best_int[loop_ub] = ap_data[ap->size[0] * i];
                best_int[loop_ub + 1] = ap_data[ap->size[0] * i + 1];
                best_int[loop_ub + 2] = ap_data[ap->size[0] * i + 2];
                best_int[loop_ub + 3] = ap_data[ap->size[0] * i + 3];
              }
              a_int = a;
            }
          }
        }
      }
    }
    pasada++;
  }
  emxFree_real_T(&b_ap);
  emxFree_int32_T(&r4);
  emxFree_real_T(&r3);
  emxFree_int32_T(&r2);
  emxFree_real_T(&r1);
  emxFree_real_T(&r);
  emxFree_real_T(&hcnt);
  emxFree_real_T(&hy);
  emxFree_real_T(&hx);
  emxFree_real_T(&cnt);
  emxFree_real_T(&ys);
  emxFree_real_T(&xs);
  emxFree_real_T(&Lf);
  emxFree_real_T(&ap);
  emxFree_real_T(&P);
  emxFree_boolean_T(&mask);
  emxFree_boolean_T(&mp);
  guard1 = false;
  if (a_int > 0.0) {
    memcpy(&g1[0], &best_int[0], 8U * sizeof(double));
    guard1 = true;
  } else if (n_gen >= 2.0) {
    memcpy(&g1[0], &g2[0], 8U * sizeof(double));
    guard1 = true;
  } else if (n_gen == 1.0) {
    guard1 = true;
  }
  if (guard1) {
    double dif[4];
    double suma[4];
    suma[0] = g1[0] + g1[4];
    dif[0] = g1[4] - g1[0];
    suma[1] = g1[1] + g1[5];
    dif[1] = g1[5] - g1[1];
    suma[2] = g1[2] + g1[6];
    dif[2] = g1[6] - g1[2];
    suma[3] = g1[3] + g1[7];
    dif[3] = g1[7] - g1[3];
    minimum(suma, &loop_ub);
    maximum(suma, &b_loop_ub);
    minimum(dif, &cap_idx_0);
    maximum(dif, &pasada);
    for (i = 0; i < 2; i++) {
      best_int_tmp = i << 2;
      best_int[best_int_tmp] = g1[(loop_ub + best_int_tmp) - 1];
      best_int[best_int_tmp + 1] = g1[(cap_idx_0 + best_int_tmp) - 1];
      best_int[best_int_tmp + 2] = g1[(b_loop_ub + best_int_tmp) - 1];
      best_int[best_int_tmp + 3] = g1[(pasada + best_int_tmp) - 1];
    }
    ocv_transformacion_perspectiva(best_int, M);
    encontrado = true;
  }
  return encontrado;
}

/* End of code generation (homografia_verde.c) */
