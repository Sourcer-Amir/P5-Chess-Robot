/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * rasgos_forma.c
 *
 * Code generation for function 'rasgos_forma'
 *
 */

/* Include files */
#include "rasgos_forma.h"
#include "abs.h"
#include "colon.h"
#include "combineVectorElements.h"
#include "diff.h"
#include "minOrMax.h"
#include "mod.h"
#include "norm.h"
#include "ocv_aprox_poligono.h"
#include "rt_nonfinite.h"
#include "sort.h"
#include "sortrows.h"
#include "sqrt.h"
#include "sum.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <math.h>

/* Function Definitions */
double rasgos_forma(const emxArray_real_T *P, double *r_relleno,
                    double *r_solidez, double *r_circ, double *r_vertices,
                    double *r_entrantes)
{
  emxArray_boolean_T *b_b;
  emxArray_int32_T *r;
  emxArray_int32_T *r3;
  emxArray_real_T *Q;
  emxArray_real_T *a__1;
  emxArray_real_T *b;
  emxArray_real_T *b_e;
  emxArray_real_T *b_y;
  emxArray_real_T *idx;
  emxArray_real_T *pila;
  emxArray_real_T *r1;
  emxArray_real_T *y;
  emxArray_uint32_T *r4;
  double e[2];
  const double *P_data;
  double L;
  double b_e_tmp;
  double c_b;
  double dmax;
  double h;
  double hh;
  double hull;
  double per;
  double r_area;
  double w;
  double *Q_data;
  double *b_data;
  double *b_y_data;
  double *e_data;
  double *idx_data;
  double *pila_data;
  double *y_data;
  int e_tmp;
  int i;
  int k;
  int loop_ub;
  int n;
  int pasada;
  int sizes_idx_1;
  int *r2;
  unsigned int *r5;
  bool *b_b_data;
  P_data = P->data;
  /*  Medidas de forma de un contorno (igual que vision.rasgos_forma en Python).
   */
  /*    relleno   = area / rectangulo minimo      solidez = area / envolvente
   * convexa */
  /*    circ      = 4*pi*area / perimetro^2       vertices = lados de
   * approxPolyDP (eps_vertices) */
  /*    entrantes = defectos de convexidad mas profundos que
   * profundidad_entrante * lado mayor */
  /*  cv2.contourArea: area del poligono (formula del cordon), sin signo. */
  emxInit_real_T(&pila, 1);
  emxInit_real_T(&y, 2);
  y_data = y->data;
  emxInit_real_T(&b_y, 2);
  b_y_data = b_y->data;
  emxInit_int32_T(&r, 2);
  if (P->size[0] < 3) {
    r_area = 0.0;
  } else {
    loop_ub = r->size[0] * r->size[1];
    r->size[0] = 1;
    e_tmp = P->size[0];
    r->size[1] = P->size[0];
    emxEnsureCapacity_int32_T(r, loop_ub);
    r2 = r->data;
    for (pasada = 0; pasada <= e_tmp - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[P->size[0] - 1] = 0;
    loop_ub = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = P->size[0];
    emxEnsureCapacity_real_T(y, loop_ub);
    y_data = y->data;
    for (pasada = 0; pasada < e_tmp; pasada++) {
      y_data[pasada] = P_data[r2[pasada] + P->size[0]];
    }
    loop_ub = r->size[0] * r->size[1];
    r->size[0] = 1;
    r->size[1] = P->size[0];
    emxEnsureCapacity_int32_T(r, loop_ub);
    r2 = r->data;
    for (pasada = 0; pasada <= e_tmp - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[P->size[0] - 1] = 0;
    loop_ub = pila->size[0];
    pila->size[0] = P->size[0];
    emxEnsureCapacity_real_T(pila, loop_ub);
    pila_data = pila->data;
    for (pasada = 0; pasada < e_tmp; pasada++) {
      pila_data[pasada] = P_data[pasada] * y_data[pasada] -
                          P_data[r2[pasada]] * P_data[pasada + P->size[0]];
    }
    r_area = fabs(b_sum(pila)) / 2.0;
  }
  /*  cv2.arcLength(P, True): perimetro del poligono cerrado. */
  emxInit_real_T(&Q, 2);
  emxInit_real_T(&r1, 2);
  if (P->size[0] < 2) {
    per = 0.0;
  } else {
    emxInit_int32_T(&r3, 1);
    loop_ub = P->size[0];
    e_tmp = r3->size[0];
    r3->size[0] = P->size[0];
    emxEnsureCapacity_int32_T(r3, e_tmp);
    r2 = r3->data;
    for (pasada = 0; pasada <= loop_ub - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[P->size[0] - 1] = 0;
    e_tmp = Q->size[0] * Q->size[1];
    Q->size[0] = P->size[0];
    Q->size[1] = 2;
    emxEnsureCapacity_real_T(Q, e_tmp);
    Q_data = Q->data;
    for (pasada = 0; pasada < 2; pasada++) {
      for (k = 0; k < loop_ub; k++) {
        Q_data[k + Q->size[0] * pasada] = P_data[r2[k] + P->size[0] * pasada];
      }
    }
    emxFree_int32_T(&r3);
    e_tmp = r1->size[0] * r1->size[1];
    r1->size[0] = P->size[0];
    r1->size[1] = 2;
    emxEnsureCapacity_real_T(r1, e_tmp);
    e_data = r1->data;
    e_tmp = Q->size[0] << 1;
    for (pasada = 0; pasada < e_tmp; pasada++) {
      dmax = Q_data[pasada] - P_data[pasada];
      e_data[pasada] = dmax * dmax;
    }
    sum(r1, pila);
    b_sqrt(pila);
    per = b_sum(pila);
  }
  /*  Indices (en P, desde 1) de los vertices de la envolvente convexa, en el
   * orden del */
  /*  contorno. Equivale a cv2.convexHull(P, returnPoints=False) sin puntos
   * colineales. */
  /*  (Cadena monotona de Andrew.) */
  n = P->size[0];
  emxInit_real_T(&idx, 1);
  emxInit_real_T(&b, 1);
  b_data = b->data;
  emxInit_boolean_T(&b_b, 1);
  if (P->size[0] < 3) {
    if (P->size[0] < 1) {
      sizes_idx_1 = 0;
      y->size[0] = 1;
      y->size[1] = 0;
    } else {
      sizes_idx_1 = P->size[0];
      e_tmp = y->size[0] * y->size[1];
      y->size[0] = 1;
      y->size[1] = P->size[0];
      emxEnsureCapacity_real_T(y, e_tmp);
      y_data = y->data;
      loop_ub = P->size[0] - 1;
      for (pasada = 0; pasada <= loop_ub; pasada++) {
        y_data[pasada] = (double)pasada + 1.0;
      }
    }
    loop_ub = idx->size[0];
    idx->size[0] = sizes_idx_1;
    emxEnsureCapacity_real_T(idx, loop_ub);
    idx_data = idx->data;
    for (pasada = 0; pasada < sizes_idx_1; pasada++) {
      idx_data[pasada] = y_data[pasada];
    }
  } else {
    loop_ub = P->size[0];
    emxInit_uint32_T(&r4);
    e_tmp = r4->size[0];
    r4->size[0] = P->size[0];
    emxEnsureCapacity_uint32_T(r4, e_tmp);
    r5 = r4->data;
    for (pasada = 0; pasada < n; pasada++) {
      r5[pasada] = (unsigned int)pasada + 1U;
    }
    emxInit_real_T(&a__1, 2);
    e_tmp = a__1->size[0] * a__1->size[1];
    a__1->size[0] = P->size[0];
    a__1->size[1] = 3;
    emxEnsureCapacity_real_T(a__1, e_tmp);
    e_data = a__1->data;
    for (pasada = 0; pasada < 2; pasada++) {
      for (k = 0; k < n; k++) {
        e_data[k + a__1->size[0] * pasada] = P_data[k + loop_ub * pasada];
      }
    }
    for (pasada = 0; pasada < n; pasada++) {
      e_data[pasada + a__1->size[0] * 2] = r5[pasada];
    }
    emxFree_uint32_T(&r4);
    sortrows(a__1, b);
    b_data = b->data;
    emxFree_real_T(&a__1);
    loop_ub = 2 * P->size[0];
    e_tmp = pila->size[0];
    pila->size[0] = loop_ub;
    emxEnsureCapacity_real_T(pila, e_tmp);
    pila_data = pila->data;
    for (pasada = 0; pasada < loop_ub; pasada++) {
      pila_data[pasada] = 0.0;
    }
    dmax = 0.0;
    for (pasada = 0; pasada < 2; pasada++) {
      /*  1: mitad inferior, 2: mitad superior */
      hh = dmax;
      for (k = 0; k < n; k++) {
        bool exitg1;
        if (pasada == 0) {
          c_b = b_data[k];
        } else {
          c_b = b_data[(n - k) - 1];
        }
        exitg1 = false;
        while (!exitg1 && (dmax >= hh + 2.0)) {
          /*  giro (o, a, i) en linea: sin llamadas */
          loop_ub = (int)pila_data[(int)dmax - 2] - 1;
          e_tmp = (int)pila_data[(int)dmax - 1] - 1;
          L = P_data[loop_ub + P->size[0]];
          b_e_tmp = P_data[loop_ub];
          if ((P_data[e_tmp] - b_e_tmp) *
                      (P_data[((int)c_b + P->size[0]) - 1] - L) -
                  (P_data[e_tmp + P->size[0]] - L) *
                      (P_data[(int)c_b - 1] - b_e_tmp) >
              0.0) {
            exitg1 = true;
          } else {
            dmax--;
          }
        }
        dmax++;
        pila_data[(int)dmax - 1] = c_b;
      }
      dmax--;
      /*  el ultimo se repite como primero de la otra mitad */
    }
    if (dmax < 1.0) {
      loop_ub = 0;
    } else {
      loop_ub = (int)dmax;
    }
    e_tmp = idx->size[0];
    idx->size[0] = loop_ub;
    emxEnsureCapacity_real_T(idx, e_tmp);
    idx_data = idx->data;
    for (pasada = 0; pasada < loop_ub; pasada++) {
      idx_data[pasada] = pila_data[pasada];
    }
    sort(idx);
    idx_data = idx->data;
    if (idx->size[0] > 1) {
      int end;
      /*  sin repetidos (contornos con puntos duplicados) */
      diff(idx, pila);
      pila_data = pila->data;
      end = pila->size[0] + 1;
      e_tmp = b_b->size[0];
      b_b->size[0] = pila->size[0] + 1;
      emxEnsureCapacity_boolean_T(b_b, e_tmp);
      b_b_data = b_b->data;
      b_b_data[0] = true;
      loop_ub = pila->size[0];
      for (pasada = 0; pasada < loop_ub; pasada++) {
        b_b_data[pasada + 1] = (pila_data[pasada] != 0.0);
      }
      sizes_idx_1 = 0;
      loop_ub = 0;
      for (pasada = 0; pasada < end; pasada++) {
        if (b_b_data[pasada]) {
          sizes_idx_1++;
          idx_data[loop_ub] = idx_data[pasada];
          loop_ub++;
        }
      }
      e_tmp = idx->size[0];
      idx->size[0] = sizes_idx_1;
      emxEnsureCapacity_real_T(idx, e_tmp);
      idx_data = idx->data;
    }
  }
  /*  una sola vez: la usan el rectangulo y la solidez */
  /*  Lados (w, h) del rectangulo de area minima, como cv2.minAreaRect(P)[1]. */
  /*  El rectangulo minimo siempre tiene un lado sobre una arista de la
   * envolvente */
  /*  (rotating calipers, imgproc/src/rotcalipers.cpp): se prueba cada arista.
   */
  /*  idx: vertices de la envolvente (ocv_envolvente(P)); rasgos_forma ya los
   * tiene. */
  sizes_idx_1 = idx->size[0];
  e_tmp = Q->size[0] * Q->size[1];
  Q->size[0] = idx->size[0];
  Q->size[1] = 2;
  emxEnsureCapacity_real_T(Q, e_tmp);
  Q_data = Q->data;
  for (pasada = 0; pasada < 2; pasada++) {
    for (k = 0; k < sizes_idx_1; k++) {
      Q_data[k + Q->size[0] * pasada] =
          P_data[((int)idx_data[k] + P->size[0] * pasada) - 1];
    }
  }
  if (idx->size[0] == 1) {
    w = 0.0;
    h = 0.0;
  } else {
    L = rtInf;
    w = 0.0;
    h = 0.0;
    for (i = 0; i < sizes_idx_1; i++) {
      loop_ub = (int)(c_mod((double)i + 1.0, idx->size[0]) + 1.0);
      e[0] = Q_data[loop_ub - 1] - Q_data[i];
      e[1] = Q_data[(loop_ub + Q->size[0]) - 1] - Q_data[i + Q->size[0]];
      dmax = d_norm(e);
      if (!(dmax == 0.0)) {
        double c_e[2];
        e[0] /= dmax;
        e[1] /= dmax;
        loop_ub = pila->size[0];
        pila->size[0] = sizes_idx_1;
        emxEnsureCapacity_real_T(pila, loop_ub);
        pila_data = pila->data;
        for (pasada = 0; pasada < sizes_idx_1; pasada++) {
          pila_data[pasada] = 0.0;
        }
        for (pasada = 0; pasada < 2; pasada++) {
          for (k = 0; k < sizes_idx_1; k++) {
            pila_data[k] += Q_data[k + Q->size[0] * pasada] * e[pasada];
          }
        }
        c_e[0] = -e[1];
        c_e[1] = e[0];
        loop_ub = b->size[0];
        b->size[0] = sizes_idx_1;
        emxEnsureCapacity_real_T(b, loop_ub);
        b_data = b->data;
        for (pasada = 0; pasada < sizes_idx_1; pasada++) {
          b_data[pasada] = 0.0;
        }
        for (pasada = 0; pasada < 2; pasada++) {
          for (k = 0; k < sizes_idx_1; k++) {
            b_data[k] += Q_data[k + Q->size[0] * pasada] * c_e[pasada];
          }
        }
        dmax = d_maximum(pila) - c_minimum(pila);
        hh = d_maximum(b) - c_minimum(b);
        c_b = dmax * hh;
        if (c_b < L) {
          L = c_b;
          w = dmax;
          h = hh;
        }
      }
    }
  }
  e_tmp = Q->size[0] * Q->size[1];
  Q->size[0] = idx->size[0];
  Q->size[1] = 2;
  emxEnsureCapacity_real_T(Q, e_tmp);
  Q_data = Q->data;
  for (pasada = 0; pasada < 2; pasada++) {
    for (k = 0; k < sizes_idx_1; k++) {
      Q_data[k + Q->size[0] * pasada] =
          P_data[((int)idx_data[k] + P->size[0] * pasada) - 1];
    }
  }
  /*  cv2.contourArea: area del poligono (formula del cordon), sin signo. */
  if (idx->size[0] < 3) {
    hull = 0.0;
  } else {
    e_tmp = r->size[0] * r->size[1];
    r->size[0] = 1;
    r->size[1] = idx->size[0];
    emxEnsureCapacity_int32_T(r, e_tmp);
    r2 = r->data;
    for (pasada = 0; pasada <= sizes_idx_1 - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[idx->size[0] - 1] = 0;
    e_tmp = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = idx->size[0];
    emxEnsureCapacity_real_T(y, e_tmp);
    y_data = y->data;
    for (pasada = 0; pasada < sizes_idx_1; pasada++) {
      y_data[pasada] = Q_data[r2[pasada] + Q->size[0]];
    }
    e_tmp = r->size[0] * r->size[1];
    r->size[0] = 1;
    r->size[1] = idx->size[0];
    emxEnsureCapacity_int32_T(r, e_tmp);
    r2 = r->data;
    for (pasada = 0; pasada <= sizes_idx_1 - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[idx->size[0] - 1] = 0;
    e_tmp = pila->size[0];
    pila->size[0] = idx->size[0];
    emxEnsureCapacity_real_T(pila, e_tmp);
    pila_data = pila->data;
    for (pasada = 0; pasada < sizes_idx_1; pasada++) {
      pila_data[pasada] = Q_data[pasada] * y_data[pasada] -
                          Q_data[r2[pasada]] * Q_data[pasada + Q->size[0]];
    }
    hull = fabs(b_sum(pila)) / 2.0;
  }
  emxFree_int32_T(&r);
  emxFree_real_T(&Q);
  /*  Profundidad (px) de cada defecto de convexidad, como cv2.convexityDefects
   * (columna 3 / 256). */
  /*  Para cada arista de la envolvente, el punto del contorno mas alejado de
   * ella entre sus */
  /*  dos vertices (imgproc/src/convhull.cpp). Solo se devuelven los defectos
   * con profundidad > 0. */
  b->size[0] = 0;
  emxInit_real_T(&b_e, 1);
  if ((P->size[0] > 3) && (idx->size[0] >= 3)) {
    unsigned int nd;
    e_tmp = b->size[0];
    b->size[0] = idx->size[0];
    emxEnsureCapacity_real_T(b, e_tmp);
    b_data = b->data;
    for (pasada = 0; pasada < sizes_idx_1; pasada++) {
      b_data[pasada] = 0.0;
    }
    nd = 0U;
    for (k = 0; k < sizes_idx_1; k++) {
      c_b = idx_data[(int)(c_mod((double)k + 1.0, idx->size[0]) + 1.0) - 1];
      e_tmp = (int)idx_data[k] - 1;
      b_e_tmp = P_data[e_tmp];
      e[0] = P_data[(int)c_b - 1] - b_e_tmp;
      hh = P_data[e_tmp + P->size[0]];
      e[1] = P_data[((int)c_b + P->size[0]) - 1] - hh;
      L = d_norm(e);
      if (c_b > idx_data[k]) {
        dmax = idx_data[k] + 1.0;
        if (c_b - 1.0 < dmax) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else if (dmax == dmax) {
          loop_ub = y->size[0] * y->size[1];
          y->size[0] = 1;
          e_tmp = (int)((c_b - 1.0) - dmax);
          y->size[1] = e_tmp + 1;
          emxEnsureCapacity_real_T(y, loop_ub);
          y_data = y->data;
          for (pasada = 0; pasada <= e_tmp; pasada++) {
            y_data[pasada] = dmax + (double)pasada;
          }
        } else {
          eml_float_colon(dmax, c_b - 1.0, y);
          y_data = y->data;
        }
        e_tmp = y->size[1];
        loop_ub = pila->size[0];
        pila->size[0] = y->size[1];
        emxEnsureCapacity_real_T(pila, loop_ub);
        pila_data = pila->data;
        for (pasada = 0; pasada < e_tmp; pasada++) {
          pila_data[pasada] = y_data[pasada];
        }
      } else {
        dmax = idx_data[k] + 1.0;
        if (n < dmax) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else if (dmax == dmax) {
          loop_ub = y->size[0] * y->size[1];
          y->size[0] = 1;
          e_tmp = (int)((double)n - dmax);
          y->size[1] = e_tmp + 1;
          emxEnsureCapacity_real_T(y, loop_ub);
          y_data = y->data;
          for (pasada = 0; pasada <= e_tmp; pasada++) {
            y_data[pasada] = dmax + (double)pasada;
          }
        } else {
          eml_float_colon(dmax, n, y);
          y_data = y->data;
        }
        if (c_b - 1.0 < 1.0) {
          b_y->size[0] = 1;
          b_y->size[1] = 0;
        } else {
          loop_ub = b_y->size[0] * b_y->size[1];
          b_y->size[0] = 1;
          b_y->size[1] = (int)((c_b - 1.0) - 1.0) + 1;
          emxEnsureCapacity_real_T(b_y, loop_ub);
          b_y_data = b_y->data;
          loop_ub = (int)((c_b - 1.0) - 1.0);
          for (pasada = 0; pasada <= loop_ub; pasada++) {
            b_y_data[pasada] = (double)pasada + 1.0;
          }
        }
        loop_ub = pila->size[0];
        pila->size[0] = y->size[1] + b_y->size[1];
        emxEnsureCapacity_real_T(pila, loop_ub);
        pila_data = pila->data;
        loop_ub = y->size[1];
        for (pasada = 0; pasada < loop_ub; pasada++) {
          pila_data[pasada] = y_data[pasada];
        }
        loop_ub = b_y->size[1];
        for (pasada = 0; pasada < loop_ub; pasada++) {
          pila_data[pasada + y->size[1]] = b_y_data[pasada];
        }
      }
      if ((pila->size[0] != 0) && !(L == 0.0)) {
        e_tmp = pila->size[0];
        loop_ub = b_e->size[0];
        b_e->size[0] = pila->size[0];
        emxEnsureCapacity_real_T(b_e, loop_ub);
        e_data = b_e->data;
        for (pasada = 0; pasada < e_tmp; pasada++) {
          loop_ub = (int)pila_data[pasada] - 1;
          e_data[pasada] = -e[1] * (P_data[loop_ub] - b_e_tmp) +
                           e[0] * (P_data[loop_ub + P->size[0]] - hh);
        }
        c_abs(b_e, pila);
        pila_data = pila->data;
        loop_ub = pila->size[0];
        for (pasada = 0; pasada < loop_ub; pasada++) {
          pila_data[pasada] /= L;
        }
        dmax = d_maximum(pila);
        if (dmax > 0.0) {
          nd++;
          dmax *= 256.0;
          if (dmax < 4.503599627370496E+15) {
            if (dmax >= 0.5) {
              dmax = floor(dmax + 0.5);
            } else {
              dmax *= 0.0;
            }
          }
          b_data[(int)nd - 1] = dmax / 256.0;
        }
      }
    }
    if ((int)nd < 1) {
      e_tmp = 0;
    } else {
      e_tmp = (int)nd;
    }
    loop_ub = b->size[0];
    b->size[0] = e_tmp;
    emxEnsureCapacity_real_T(b, loop_ub);
    b_data = b->data;
  }
  emxFree_real_T(&b_e);
  emxFree_real_T(&b_y);
  emxFree_real_T(&y);
  emxFree_real_T(&pila);
  emxFree_real_T(&idx);
  *r_relleno = 0.0;
  dmax = w * h;
  if (dmax > 0.0) {
    *r_relleno = r_area / dmax;
  }
  *r_solidez = 0.0;
  if (hull > 0.0) {
    *r_solidez = r_area / hull;
  }
  *r_circ = 0.0;
  *r_vertices = 0.0;
  if (per > 0.0) {
    *r_circ = 12.566370614359172 * r_area / (per * per);
    ocv_aprox_poligono(P, 0.025 * per, r1);
    *r_vertices = r1->size[0];
  }
  emxFree_real_T(&r1);
  dmax = 0.06 * fmax(w, h);
  loop_ub = b->size[0];
  e_tmp = b_b->size[0];
  b_b->size[0] = b->size[0];
  emxEnsureCapacity_boolean_T(b_b, e_tmp);
  b_b_data = b_b->data;
  for (pasada = 0; pasada < loop_ub; pasada++) {
    b_b_data[pasada] = (b_data[pasada] > dmax);
  }
  emxFree_real_T(&b);
  *r_entrantes = combineVectorElements(b_b);
  emxFree_boolean_T(&b_b);
  return r_area;
}

/* End of code generation (rasgos_forma.c) */
