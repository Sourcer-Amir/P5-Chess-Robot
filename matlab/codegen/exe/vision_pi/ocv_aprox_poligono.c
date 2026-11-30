/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv_aprox_poligono.c
 *
 * Code generation for function 'ocv_aprox_poligono'
 *
 */

/* Include files */
#include "ocv_aprox_poligono.h"
#include "mod.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <math.h>

/* Function Definitions */
void ocv_aprox_poligono(const emxArray_real_T *P, double eps,
                        emxArray_real_T *Q)
{
  emxArray_real_T *b_pila;
  emxArray_real_T *dst;
  emxArray_real_T *pila;
  const double *P_data;
  double start_pt_idx_0;
  double start_pt_idx_1;
  double *b_pila_data;
  double *dst_data;
  double *pila_data;
  int count;
  int it;
  int j;
  P_data = P->data;
  /*  cv2.approxPolyDP(P, eps, closed=True). Traduccion linea por linea de
   * approxPolyDP_ */
  /*  (imgproc/src/approx.cpp, OpenCV 4.x): Douglas-Peucker con el mismo punto
   * de inicio, */
  /*  la misma pila y la misma limpieza final, para que el numero de vertices
   * coincida. */
  count = P->size[0];
  Q->size[0] = 0;
  Q->size[1] = 2;
  if (P->size[0] != 0) {
    double d;
    double dx;
    double dy;
    double end_pt_idx_0;
    double eps2;
    double max_d;
    double pos;
    double pt_idx_0;
    double pt_idx_1;
    double rs_ini2;
    double sl_idx_0;
    double sl_idx_1;
    int nc;
    unsigned int nuevo;
    int rs_ini;
    unsigned int tope;
    bool le_eps;
    eps2 = eps * eps;
    emxInit_real_T(&pila, 2);
    rs_ini = pila->size[0] * pila->size[1];
    pila->size[0] = P->size[0] + 2;
    pila->size[1] = 2;
    emxEnsureCapacity_real_T(pila, rs_ini);
    pila_data = pila->data;
    rs_ini = (P->size[0] + 2) << 1;
    for (it = 0; it < rs_ini; it++) {
      pila_data[it] = 0.0;
    }
    tope = 0U;
    /*  filas [inicio fin], indices desde 0 */
    emxInit_real_T(&dst, 2);
    rs_ini = dst->size[0] * dst->size[1];
    dst->size[0] = P->size[0];
    dst->size[1] = 2;
    emxEnsureCapacity_real_T(dst, rs_ini);
    dst_data = dst->data;
    rs_ini = P->size[0] << 1;
    for (it = 0; it < rs_ini; it++) {
      dst_data[it] = 0.0;
    }
    nuevo = 0U;
    /*  1. dos puntos aproximadamente mas lejanos (3 iteraciones) */
    pos = 0.0;
    rs_ini = 0;
    le_eps = false;
    for (it = 0; it < 3; it++) {
      pos = c_mod(pos + (double)rs_ini, count);
      start_pt_idx_0 = P_data[(int)(pos + 1.0) - 1];
      start_pt_idx_1 = P_data[((int)(pos + 1.0) + P->size[0]) - 1];
      pos = c_mod(pos + 1.0, count);
      max_d = 0.0;
      for (j = 0; j <= count - 2; j++) {
        nc = (int)(pos + 1.0);
        pos = c_mod(pos + 1.0, count);
        rs_ini2 = P_data[nc - 1] - start_pt_idx_0;
        end_pt_idx_0 = rs_ini2 * rs_ini2;
        rs_ini2 = P_data[(nc + P->size[0]) - 1] - start_pt_idx_1;
        d = end_pt_idx_0 + rs_ini2 * rs_ini2;
        if (d > max_d) {
          max_d = d;
          rs_ini = j + 1;
        }
      }
      le_eps = (max_d <= eps2);
    }
    /*  2. pila inicial */
    if (!le_eps) {
      d = c_mod(pos, P->size[0]);
      rs_ini2 = c_mod((double)rs_ini + d, P->size[0]);
      pila_data[0] = rs_ini2;
      pila_data[pila->size[0]] = d;
      /*  right_slice */
      pila_data[1] = d;
      pila_data[pila->size[0] + 1] = rs_ini2;
      /*  slice */
      tope = 2U;
    } else {
      nuevo = 1U;
      dst_data[0] = start_pt_idx_0;
      dst_data[dst->size[0]] = start_pt_idx_1;
    }
    /*  3. proceso recursivo */
    emxInit_real_T(&b_pila, 2);
    while (tope > 0U) {
      double rs;
      sl_idx_0 = pila_data[(int)tope - 1];
      sl_idx_1 = pila_data[((int)tope + pila->size[0]) - 1];
      tope = (unsigned int)((int)tope - 1);
      rs = sl_idx_0;
      /*  definido en todos los caminos (Coder) */
      start_pt_idx_0 = P_data[(int)(sl_idx_0 + 1.0) - 1];
      start_pt_idx_1 = P_data[((int)(sl_idx_0 + 1.0) + P->size[0]) - 1];
      pos = c_mod(sl_idx_0 + 1.0, count);
      if (pos != sl_idx_1) {
        double dx_tmp;
        double dy_tmp;
        double max_m;
        double seg2;
        dx_tmp = P_data[(int)(sl_idx_1 + 1.0) - 1];
        dx = dx_tmp - start_pt_idx_0;
        dy_tmp = P_data[((int)(sl_idx_1 + 1.0) + P->size[0]) - 1];
        dy = dy_tmp - start_pt_idx_1;
        seg2 = dx * dx + dy * dy;
        max_m = 0.0;
        while (pos != sl_idx_1) {
          pt_idx_0 = P_data[(int)(pos + 1.0) - 1];
          pt_idx_1 = P_data[((int)(pos + 1.0) + P->size[0]) - 1];
          pos = c_mod(pos + 1.0, count);
          rs_ini2 = pt_idx_1 - start_pt_idx_1;
          d = pt_idx_0 - start_pt_idx_0;
          max_d = d * dx + rs_ini2 * dy;
          if (max_d < 0.0) {
            rs_ini2 = (d * d + rs_ini2 * rs_ini2) * seg2;
          } else if (max_d > seg2) {
            rs_ini2 = pt_idx_0 - dx_tmp;
            end_pt_idx_0 = rs_ini2 * rs_ini2;
            rs_ini2 = pt_idx_1 - dy_tmp;
            rs_ini2 = (end_pt_idx_0 + rs_ini2 * rs_ini2) * seg2;
          } else {
            rs_ini2 = rs_ini2 * dx - d * dy;
            rs_ini2 *= rs_ini2;
          }
          if (rs_ini2 > max_m) {
            max_m = rs_ini2;
            rs = c_mod((pos + (double)count) - 1.0, count);
          }
        }
        le_eps = !(max_m > eps2 * seg2);
      } else {
        le_eps = true;
        start_pt_idx_1 = P_data[((int)(sl_idx_0 + 1.0) + P->size[0]) - 1];
      }
      if (le_eps) {
        nuevo++;
        dst_data[(int)nuevo - 1] = start_pt_idx_0;
        dst_data[((int)nuevo + dst->size[0]) - 1] = start_pt_idx_1;
      } else {
        if (tope + 2U > (unsigned int)pila->size[0]) {
          nc = pila->size[0] + count;
          rs_ini = b_pila->size[0] * b_pila->size[1];
          b_pila->size[0] = nc;
          b_pila->size[1] = 2;
          emxEnsureCapacity_real_T(b_pila, rs_ini);
          b_pila_data = b_pila->data;
          rs_ini = pila->size[0];
          for (it = 0; it < 2; it++) {
            for (j = 0; j < rs_ini; j++) {
              b_pila_data[j + b_pila->size[0] * it] =
                  pila_data[j + pila->size[0] * it];
            }
          }
          for (it = 0; it < 2; it++) {
            for (j = 0; j < count; j++) {
              b_pila_data[(j + pila->size[0]) + b_pila->size[0] * it] = 0.0;
            }
          }
          rs_ini = pila->size[0] * pila->size[1];
          pila->size[0] = nc;
          pila->size[1] = 2;
          emxEnsureCapacity_real_T(pila, rs_ini);
          pila_data = pila->data;
          rs_ini = b_pila->size[0] << 1;
          for (it = 0; it < rs_ini; it++) {
            pila_data[it] = b_pila_data[it];
          }
        }
        pila_data[(int)tope] = rs;
        pila_data[(int)tope + pila->size[0]] = sl_idx_1;
        /*  right_slice */
        pila_data[(int)tope + 1] = sl_idx_0;
        pila_data[((int)tope + pila->size[0]) + 1] = rs;
        /*  slice */
        tope += 2U;
      }
    }
    emxFree_real_T(&b_pila);
    emxFree_real_T(&pila);
    /*  4. limpieza final: quitar puntos sobre lineas casi rectas */
    nc = (int)nuevo;
    pos = c_mod(((double)nuevo - 1.0) + 1.0, nuevo);
    sl_idx_0 = pos;
    start_pt_idx_0 = dst_data[(int)nuevo - 1];
    pt_idx_0 = dst_data[(int)(pos + 1.0) - 1];
    start_pt_idx_1 = dst_data[((int)nuevo + dst->size[0]) - 1];
    pt_idx_1 = dst_data[((int)(pos + 1.0) + dst->size[0]) - 1];
    pos = c_mod(pos + 1.0, nuevo);
    tope = 0U;
    while ((tope < nuevo) && (nc > 2)) {
      end_pt_idx_0 = dst_data[(int)(pos + 1.0) - 1];
      sl_idx_1 = dst_data[((int)(pos + 1.0) + dst->size[0]) - 1];
      pos = c_mod(pos + 1.0, nuevo);
      dx = end_pt_idx_0 - start_pt_idx_0;
      dy = sl_idx_1 - start_pt_idx_1;
      max_d = pt_idx_0 - start_pt_idx_0;
      rs_ini2 = pt_idx_1 - start_pt_idx_1;
      d = fabs(max_d * dy - rs_ini2 * dx);
      if ((d * d <= 0.5 * eps2 * (dx * dx + dy * dy)) && (dx != 0.0) &&
          (dy != 0.0) &&
          (max_d * (end_pt_idx_0 - pt_idx_0) +
               rs_ini2 * (sl_idx_1 - pt_idx_1) >=
           0.0)) {
        nc--;
        start_pt_idx_0 = end_pt_idx_0;
        dst_data[(int)(sl_idx_0 + 1.0) - 1] = end_pt_idx_0;
        start_pt_idx_1 = sl_idx_1;
        dst_data[((int)(sl_idx_0 + 1.0) + dst->size[0]) - 1] = sl_idx_1;
        sl_idx_0 = c_mod(sl_idx_0 + 1.0, nuevo);
        pt_idx_0 = dst_data[(int)(pos + 1.0) - 1];
        pt_idx_1 = dst_data[((int)(pos + 1.0) + dst->size[0]) - 1];
        pos = c_mod(pos + 1.0, nuevo);
        tope += 2U;
      } else {
        rs_ini = (int)(sl_idx_0 + 1.0);
        sl_idx_0 = c_mod(sl_idx_0 + 1.0, nuevo);
        start_pt_idx_0 = pt_idx_0;
        dst_data[rs_ini - 1] = pt_idx_0;
        pt_idx_0 = end_pt_idx_0;
        start_pt_idx_1 = pt_idx_1;
        dst_data[(rs_ini + dst->size[0]) - 1] = pt_idx_1;
        pt_idx_1 = sl_idx_1;
        tope = (unsigned int)((int)tope + 1);
      }
    }
    if (nc < 1) {
      nc = 0;
    }
    rs_ini = Q->size[0] * Q->size[1];
    Q->size[0] = nc;
    Q->size[1] = 2;
    emxEnsureCapacity_real_T(Q, rs_ini);
    pila_data = Q->data;
    for (it = 0; it < 2; it++) {
      for (j = 0; j < nc; j++) {
        pila_data[j + Q->size[0] * it] = dst_data[j + dst->size[0] * it];
      }
    }
    emxFree_real_T(&dst);
  }
}

/* End of code generation (ocv_aprox_poligono.c) */
