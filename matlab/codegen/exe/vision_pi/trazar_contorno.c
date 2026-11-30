/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * trazar_contorno.c
 *
 * Code generation for function 'trazar_contorno'
 *
 */

/* Include files */
#include "trazar_contorno.h"
#include "mod.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
void b_trazar_contorno(const emxArray_boolean_T *m, double x0, double b_y0,
                       emxArray_real_T *P)
{
  static const signed char iv[8] = {1, 1, 0, -1, -1, -1, 0, 1};
  static const signed char iv1[8] = {0, -1, -1, -1, 0, 1, 1, 1};
  emxArray_real_T *b_P;
  double b_y1;
  double s;
  double x1;
  double *P_data;
  double *b_P_data;
  unsigned int cap;
  int i;
  int i2;
  int loop_ub;
  unsigned int n;
  const bool *m_data;
  bool b;
  m_data = m->data;
  /*  Sigue un borde como cv2.findContours (icvFetchContour,
   * imgproc/src/contours.cpp): */
  /*  mismo punto inicial, mismo sentido y mismos puntos. */
  /*  m: mascara logica CON un pixel de ceros alrededor. (x0, y0): pixel inicial
   * en m (desde 1): */
  /*    borde externo -> primer pixel de la figura en orden de lectura; */
  /*    borde de hueco -> el pixel de la figura justo a la izquierda del primer
   * pixel del hueco. */
  /*  simple = true: solo los puntos donde cambia la direccion
   * (CHAIN_APPROX_SIMPLE). */
  /*  P: puntos [x y] en coordenadas de la imagen original de OpenCV (desde 0).
   */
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
  s = 4.0;
  do {
    s = b_mod(s - 1.0);
    x1 = x0 + (double)iv[(int)(s + 1.0) - 1];
    b_y1 = b_y0 + (double)iv1[(int)(s + 1.0) - 1];
    b = m_data[((int)b_y1 + 802 * ((int)x1 - 1)) - 1];
  } while (!(b || (s == 4.0)));
  emxInit_real_T(&b_P, 2);
  if ((s == 4.0) && !b) {
    /*  un solo pixel */
    loop_ub = P->size[0] * P->size[1];
    P->size[0] = 1;
    P->size[1] = 2;
    emxEnsureCapacity_real_T(P, loop_ub);
    P_data = P->data;
    P_data[0] = x0 - 2.0;
    P_data[1] = b_y0 - 2.0;
  } else {
    double px;
    double py;
    double x3;
    double y3;
    x3 = x0;
    y3 = b_y0;
    px = x0;
    py = b_y0;
    double x4;
    double y4;
    int exitg1;
    bool exitg2;
    do {
      exitg1 = 0;
      x4 = x3;
      y4 = y3;
      exitg2 = false;
      while (!exitg2 && (s < 15.0)) {
        s++;
        y4 = b_mod(s);
        x4 = x3 + (double)iv[(int)(y4 + 1.0) - 1];
        y4 = y3 + (double)iv1[(int)(y4 + 1.0) - 1];
        if (m_data[((int)y4 + 802 * ((int)x4 - 1)) - 1]) {
          exitg2 = true;
        }
      }
      s = b_mod(s);
      if (n == cap) {
        int i1;
        i1 = P->size[0] + (int)cap;
        loop_ub = b_P->size[0] * b_P->size[1];
        b_P->size[0] = i1;
        b_P->size[1] = 2;
        emxEnsureCapacity_real_T(b_P, loop_ub);
        b_P_data = b_P->data;
        loop_ub = P->size[0];
        for (i = 0; i < 2; i++) {
          for (i2 = 0; i2 < loop_ub; i2++) {
            b_P_data[i2 + b_P->size[0] * i] = P_data[i2 + P->size[0] * i];
          }
        }
        loop_ub = (int)cap;
        for (i = 0; i < 2; i++) {
          for (i2 = 0; i2 < loop_ub; i2++) {
            b_P_data[(i2 + P->size[0]) + b_P->size[0] * i] = 0.0;
          }
        }
        loop_ub = P->size[0] * P->size[1];
        P->size[0] = i1;
        P->size[1] = 2;
        emxEnsureCapacity_real_T(P, loop_ub);
        P_data = P->data;
        loop_ub = b_P->size[0] << 1;
        for (i = 0; i < loop_ub; i++) {
          P_data[i] = b_P_data[i];
        }
        cap <<= 1;
      }
      n++;
      P_data[(int)n - 1] = px - 2.0;
      P_data[((int)n + P->size[0]) - 1] = py - 2.0;
      px += (double)iv[(int)(s + 1.0) - 1];
      py += (double)iv1[(int)(s + 1.0) - 1];
      if ((x4 == x0) && (y4 == b_y0) && (x3 == x1) && (y3 == b_y1)) {
        exitg1 = 1;
      } else {
        x3 = x4;
        y3 = y4;
        s = b_mod(s + 4.0);
      }
    } while (exitg1 == 0);
    loop_ub = (int)n;
    for (i = 0; i < 2; i++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        P_data[i2 + (int)n * i] = P_data[i2 + P->size[0] * i];
      }
    }
    loop_ub = P->size[0] * P->size[1];
    P->size[0] = (int)n;
    P->size[1] = 2;
    emxEnsureCapacity_real_T(P, loop_ub);
  }
  emxFree_real_T(&b_P);
}

void trazar_contorno(const emxArray_boolean_T *m, double x0, double b_y0,
                     emxArray_real_T *P)
{
  static const signed char iv[8] = {1, 1, 0, -1, -1, -1, 0, 1};
  static const signed char iv1[8] = {0, -1, -1, -1, 0, 1, 1, 1};
  emxArray_real_T *b_P;
  double b_y1;
  double s;
  double x1;
  double *P_data;
  double *b_P_data;
  unsigned int cap;
  int i;
  int i1;
  int loop_ub;
  unsigned int n;
  const bool *m_data;
  bool b;
  m_data = m->data;
  /*  Sigue un borde como cv2.findContours (icvFetchContour,
   * imgproc/src/contours.cpp): */
  /*  mismo punto inicial, mismo sentido y mismos puntos. */
  /*  m: mascara logica CON un pixel de ceros alrededor. (x0, y0): pixel inicial
   * en m (desde 1): */
  /*    borde externo -> primer pixel de la figura en orden de lectura; */
  /*    borde de hueco -> el pixel de la figura justo a la izquierda del primer
   * pixel del hueco. */
  /*  simple = true: solo los puntos donde cambia la direccion
   * (CHAIN_APPROX_SIMPLE). */
  /*  P: puntos [x y] en coordenadas de la imagen original de OpenCV (desde 0).
   */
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
  s = 4.0;
  do {
    s = b_mod(s - 1.0);
    x1 = x0 + (double)iv[(int)(s + 1.0) - 1];
    b_y1 = b_y0 + (double)iv1[(int)(s + 1.0) - 1];
    b = m_data[((int)b_y1 + m->size[0] * ((int)x1 - 1)) - 1];
  } while (!(b || (s == 4.0)));
  emxInit_real_T(&b_P, 2);
  if ((s == 4.0) && !b) {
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
    int b_loop_ub;
    x3 = x0;
    y3 = b_y0;
    px = x0;
    py = b_y0;
    prev_s = (double)((unsigned long long)s ^ 4ULL);
    double x4;
    double y4;
    int exitg1;
    bool exitg2;
    do {
      exitg1 = 0;
      x4 = x3;
      y4 = y3;
      exitg2 = false;
      while (!exitg2 && (s < 15.0)) {
        s++;
        y4 = b_mod(s);
        x4 = x3 + (double)iv[(int)(y4 + 1.0) - 1];
        y4 = y3 + (double)iv1[(int)(y4 + 1.0) - 1];
        if (m_data[((int)y4 + m->size[0] * ((int)x4 - 1)) - 1]) {
          exitg2 = true;
        }
      }
      s = b_mod(s);
      if (s != prev_s) {
        if (n == cap) {
          b_loop_ub = P->size[0] + (int)cap;
          loop_ub = b_P->size[0] * b_P->size[1];
          b_P->size[0] = b_loop_ub;
          b_P->size[1] = 2;
          emxEnsureCapacity_real_T(b_P, loop_ub);
          b_P_data = b_P->data;
          loop_ub = P->size[0];
          for (i = 0; i < 2; i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              b_P_data[i1 + b_P->size[0] * i] = P_data[i1 + P->size[0] * i];
            }
          }
          loop_ub = (int)cap;
          for (i = 0; i < 2; i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              b_P_data[(i1 + P->size[0]) + b_P->size[0] * i] = 0.0;
            }
          }
          loop_ub = P->size[0] * P->size[1];
          P->size[0] = b_loop_ub;
          P->size[1] = 2;
          emxEnsureCapacity_real_T(P, loop_ub);
          P_data = P->data;
          loop_ub = b_P->size[0] << 1;
          for (i = 0; i < loop_ub; i++) {
            P_data[i] = b_P_data[i];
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
      if ((x4 == x0) && (y4 == b_y0) && (x3 == x1) && (y3 == b_y1)) {
        exitg1 = 1;
      } else {
        x3 = x4;
        y3 = y4;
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
  }
  emxFree_real_T(&b_P);
}

/* End of code generation (trazar_contorno.c) */
