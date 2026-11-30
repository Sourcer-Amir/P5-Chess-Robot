/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * separar_pegadas.c
 *
 * Code generation for function 'separar_pegadas'
 *
 */

/* Include files */
#include "separar_pegadas.h"
#include "bwlabel.h"
#include "findHelper.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static double cuello(const double cuenta_data[], int cuenta_size, double x0,
                     double linea);

/* Function Definitions */
static double cuello(const double cuenta_data[], int cuenta_size, double x0,
                     double linea)
{
  double d;
  double mejor_d;
  double mejor_s;
  double pos;
  int i;
  int p;
  /*  Igual que vision._cuello: posicion 0-based del corte de 2 px con menos
   * pixeles en linea +- 30; */
  /*  empate -> el mas cercano a la linea. cuenta(1) corresponde a x0. */
  pos = -1.0;
  mejor_s = rtInf;
  mejor_d = rtInf;
  d = fmax(x0 + 1.0, linea - 30.0);
  i = (int)(fmin((x0 + (double)cuenta_size) - 2.0, linea + 30.0) + (1.0 - d));
  for (p = 0; p < i; p++) {
    double b_d;
    double b_p;
    double s;
    b_p = d + (double)p;
    s = b_p - x0;
    s = cuenta_data[(int)(s + 1.0) - 1] + cuenta_data[(int)(s + 2.0) - 1];
    b_d = fabs(b_p - linea);
    if ((s < mejor_s) || ((s == mejor_s) && (b_d < mejor_d))) {
      mejor_s = s;
      mejor_d = b_d;
      pos = b_p;
    }
  }
  return pos;
}

void separar_pegadas(emxArray_boolean_T *mask)
{
  emxArray_int32_T *ii;
  emxArray_int32_T *jj;
  emxArray_int32_T *x2;
  emxArray_int32_T *y2;
  emxArray_real_T *L;
  emxArray_real_T *b_y1;
  emxArray_real_T *x1;
  double cols_data[800];
  double nl;
  double *L_data;
  double *x1_data;
  double *y1_data;
  int b_r;
  int i;
  int k;
  int r;
  int *ii_data;
  int *jj_data;
  int *x2_data;
  int *y2_data;
  bool *b_L_data;
  bool *mask_data;
  mask_data = mask->data;
  /*  Igual que vision.separar_pegadas. Dos piezas vecinas que se tocan salen
   * como una sola mancha */
  /*  (p. ej. Rey y Dama azules: se leia una "y"). Ninguna pieza sola pasa de
   * ~85 px y una casilla */
  /*  mide 100, asi que una mancha de mas de 1.15 casillas de ancho (o alto) son
   * dos piezas. Solo esa */
  /*  se corta (2 px) en su parte mas angosta a +-30 px de la linea de casilla
   * que la atraviesa: ahi */
  /*  se tocan. Cortar justo en la linea dejaba pegado al vecino el pedazo que
   * se sale de su casilla. */
  /*  Coordenadas: en Python x0 (0-based); aqui x = x0 + 1. */
  emxInit_real_T(&L, 2);
  nl = bwlabel(mask, L);
  L_data = L->data;
  if (!(nl == 0.0)) {
    int b_loop_ub;
    int c_loop_ub;
    int loop_ub;
    emxInit_real_T(&x1, 1);
    loop_ub = (int)nl;
    b_loop_ub = x1->size[0];
    x1->size[0] = (int)nl;
    emxEnsureCapacity_real_T(x1, b_loop_ub);
    x1_data = x1->data;
    for (i = 0; i < loop_ub; i++) {
      x1_data[i] = rtInf;
    }
    emxInit_int32_T(&x2, 1);
    b_loop_ub = x2->size[0];
    x2->size[0] = loop_ub;
    emxEnsureCapacity_int32_T(x2, b_loop_ub);
    x2_data = x2->data;
    for (i = 0; i < loop_ub; i++) {
      x2_data[i] = 0;
    }
    emxInit_real_T(&b_y1, 1);
    b_loop_ub = b_y1->size[0];
    b_y1->size[0] = loop_ub;
    emxEnsureCapacity_real_T(b_y1, b_loop_ub);
    y1_data = b_y1->data;
    for (i = 0; i < loop_ub; i++) {
      y1_data[i] = rtInf;
    }
    emxInit_int32_T(&y2, 1);
    b_loop_ub = y2->size[0];
    y2->size[0] = loop_ub;
    emxEnsureCapacity_int32_T(y2, b_loop_ub);
    y2_data = y2->data;
    for (i = 0; i < loop_ub; i++) {
      y2_data[i] = 0;
    }
    /*  caja (1-based) */
    emxInit_boolean_T(&mask, 2);
    b_loop_ub = mask->size[0] * mask->size[1];
    mask->size[0] = 800;
    mask->size[1] = 800;
    emxEnsureCapacity_boolean_T(mask, b_loop_ub);
    b_L_data = mask->data;
    for (i = 0; i < 640000; i++) {
      b_L_data[i] = (L_data[i] > 0.0);
    }
    emxInit_int32_T(&ii, 1);
    emxInit_int32_T(&jj, 1);
    h_findHelper(mask, ii, jj);
    jj_data = jj->data;
    ii_data = ii->data;
    emxFree_boolean_T(&mask);
    /*  solo los pixeles de piezas */
    b_loop_ub = ii->size[0];
    for (i = 0; i < b_loop_ub; i++) {
      c_loop_ub =
          (int)L_data[(ii_data[i] + L->size[0] * (jj_data[i] - 1)) - 1] - 1;
      if (jj_data[i] < x1_data[c_loop_ub]) {
        x1_data[c_loop_ub] = jj_data[i];
      }
      if (jj_data[i] > x2_data[c_loop_ub]) {
        x2_data[c_loop_ub] = jj_data[i];
      }
      if (ii_data[i] < y1_data[c_loop_ub]) {
        y1_data[c_loop_ub] = ii_data[i];
      }
      if (ii_data[i] > y2_data[c_loop_ub]) {
        y2_data[c_loop_ub] = ii_data[i];
      }
    }
    emxFree_int32_T(&jj);
    emxFree_int32_T(&ii);
    for (k = 0; k < loop_ub; k++) {
      double alto;
      double ancho;
      double c;
      double cc;
      double p;
      double y;
      int alto_tmp;
      int ancho_tmp;
      int cols_tmp;
      ancho_tmp = x2_data[k];
      ancho = ((double)ancho_tmp - x1_data[k]) + 1.0;
      alto_tmp = y2_data[k];
      alto = ((double)alto_tmp - y1_data[k]) + 1.0;
      if (ancho > 114.99999999999999) {
        b_loop_ub = (int)ancho;
        memset(&cols_data[0], 0, (unsigned int)b_loop_ub * sizeof(double));
        /*  pixeles de la mancha por columna */
        b_loop_ub = (int)((double)ancho_tmp + (1.0 - x1_data[k]));
        for (i = 0; i < b_loop_ub; i++) {
          c = x1_data[k] + (double)i;
          c_loop_ub = (int)((double)alto_tmp + (1.0 - y1_data[k]));
          for (r = 0; r < c_loop_ub; r++) {
            if (L_data[((int)(y1_data[k] + (double)r) +
                        L->size[0] * ((int)c - 1)) -
                       1] == (double)k + 1.0) {
              cols_tmp = (int)((c - x1_data[k]) + 1.0) - 1;
              cols_data[cols_tmp]++;
            }
          }
        }
        nl = x1_data[k] - 1.0;
        y = floor(nl / 100.0);
        b_loop_ub =
            (int)(floor(((double)ancho_tmp - 1.0) / 100.0) + (1.0 - (y + 1.0)));
        for (i = 0; i < b_loop_ub; i++) {
          p = cuello(cols_data, (int)ancho, nl,
                     100.0 * ((y + 1.0) + (double)i));
          /*  0-based, como Python */
          if (p >= 0.0) {
            c_loop_ub = (int)((p + 2.0) + (1.0 - (p + 1.0)));
            for (r = 0; r < c_loop_ub; r++) {
              cc = (p + 1.0) + (double)r;
              cols_tmp = (int)((double)alto_tmp + (1.0 - y1_data[k]));
              for (b_r = 0; b_r < cols_tmp; b_r++) {
                c = y1_data[k] + (double)b_r;
                if (L_data[((int)c + L->size[0] * ((int)cc - 1)) - 1] ==
                    (double)k + 1.0) {
                  mask_data[((int)c + 800 * ((int)cc - 1)) - 1] = false;
                }
              }
            }
          }
        }
      }
      if (alto > 114.99999999999999) {
        c_loop_ub = (int)alto;
        if (c_loop_ub - 1 >= 0) {
          memset(&cols_data[0], 0, (unsigned int)c_loop_ub * sizeof(double));
        }
        b_loop_ub = (int)((double)alto_tmp + (1.0 - y1_data[k]));
        for (i = 0; i < b_loop_ub; i++) {
          c = y1_data[k] + (double)i;
          c_loop_ub = (int)((double)ancho_tmp + (1.0 - x1_data[k]));
          for (r = 0; r < c_loop_ub; r++) {
            if (L_data[((int)c +
                        L->size[0] * ((int)(x1_data[k] + (double)r) - 1)) -
                       1] == (double)k + 1.0) {
              cols_tmp = (int)((c - y1_data[k]) + 1.0) - 1;
              cols_data[cols_tmp]++;
            }
          }
        }
        nl = y1_data[k] - 1.0;
        y = floor(nl / 100.0);
        b_loop_ub =
            (int)(floor(((double)alto_tmp - 1.0) / 100.0) + (1.0 - (y + 1.0)));
        for (i = 0; i < b_loop_ub; i++) {
          p = cuello(cols_data, (int)alto, nl, 100.0 * ((y + 1.0) + (double)i));
          if (p >= 0.0) {
            c_loop_ub = (int)((p + 2.0) + (1.0 - (p + 1.0)));
            for (r = 0; r < c_loop_ub; r++) {
              cc = (p + 1.0) + (double)r;
              cols_tmp = (int)((double)ancho_tmp + (1.0 - x1_data[k]));
              for (b_r = 0; b_r < cols_tmp; b_r++) {
                c = x1_data[k] + (double)b_r;
                if (L_data[((int)cc + L->size[0] * ((int)c - 1)) - 1] ==
                    (double)k + 1.0) {
                  mask_data[((int)cc + 800 * ((int)c - 1)) - 1] = false;
                }
              }
            }
          }
        }
      }
    }
    emxFree_int32_T(&y2);
    emxFree_real_T(&b_y1);
    emxFree_int32_T(&x2);
    emxFree_real_T(&x1);
  }
  emxFree_real_T(&L);
}

/* End of code generation (separar_pegadas.c) */
