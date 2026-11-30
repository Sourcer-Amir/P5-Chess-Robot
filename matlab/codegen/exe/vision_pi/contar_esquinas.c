/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * contar_esquinas.c
 *
 * Code generation for function 'contar_esquinas'
 *
 */

/* Include files */
#include "contar_esquinas.h"
#include "abs.h"
#include "minOrMax.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include "sum.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <math.h>

/* Function Definitions */
void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  const double *in2_data;
  double *in1_data;
  int i;
  int i1;
  int stride_0_0;
  in2_data = in2->data;
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = 2;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  for (i = 0; i < 2; i++) {
    int loop_ub;
    loop_ub = in1->size[0];
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] -=
          in2_data[i1 * stride_0_0 + in2->size[0] * i];
    }
  }
}

void binary_expand_op_31(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  const double *in3_data;
  double *b_in2_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  emxInit_real_T(&b_in2, 2);
  if (in3->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  b_in2->size[1] = 2;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < 2; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] =
          in2_data[i1 * stride_0_0 + in2->size[0] * i] *
          in3_data[i1 * stride_1_0 + in3->size[0] * i];
    }
  }
  sum(b_in2, in1);
  emxFree_real_T(&b_in2);
}

void dp_pila(const emxArray_real_T *P, double tol, emxArray_boolean_T *keep)
{
  emxArray_real_T *ab;
  emxArray_real_T *b_pila;
  emxArray_real_T *d;
  emxArray_real_T *pila;
  const double *P_data;
  double *d_data;
  double *pila_data;
  int b_loop_ub;
  int i;
  int i2;
  int loop_ub;
  bool *keep_data;
  P_data = P->data;
  loop_ub = P->size[0];
  b_loop_ub = keep->size[0];
  keep->size[0] = P->size[0];
  emxEnsureCapacity_boolean_T(keep, b_loop_ub);
  keep_data = keep->data;
  for (i = 0; i < loop_ub; i++) {
    keep_data[i] = false;
  }
  keep_data[0] = true;
  keep_data[P->size[0] - 1] = true;
  if (P->size[0] >= 3) {
    unsigned int tope;
    emxInit_real_T(&pila, 2);
    b_loop_ub = pila->size[0] * pila->size[1];
    pila->size[0] = P->size[0];
    pila->size[1] = 2;
    emxEnsureCapacity_real_T(pila, b_loop_ub);
    pila_data = pila->data;
    b_loop_ub = P->size[0] << 1;
    for (i = 0; i < b_loop_ub; i++) {
      pila_data[i] = 0.0;
    }
    tope = 1U;
    pila_data[0] = 1.0;
    pila_data[pila->size[0]] = P->size[0];
    emxInit_real_T(&d, 1);
    emxInit_real_T(&ab, 1);
    emxInit_real_T(&b_pila, 2);
    while (tope > 0U) {
      double i0;
      double i1;
      i0 = pila_data[(int)tope - 1];
      i1 = pila_data[((int)tope + pila->size[0]) - 1];
      tope = (unsigned int)((int)tope - 1);
      keep_data[(int)i0 - 1] = true;
      keep_data[(int)i1 - 1] = true;
      if (!(i1 - i0 < 2.0)) {
        double L;
        double ab_idx_0;
        double ab_idx_1;
        int b_i1;
        int c_loop_ub;
        if (i0 > i1) {
          b_i1 = 0;
          b_loop_ub = -1;
        } else {
          b_i1 = (int)i0 - 1;
          b_loop_ub = (int)i1 - 1;
        }
        c_loop_ub = b_loop_ub - b_i1;
        b_loop_ub = b_i1 + c_loop_ub;
        ab_idx_0 = P_data[b_loop_ub] - P_data[b_i1];
        ab_idx_1 = P_data[b_loop_ub + P->size[0]] - P_data[b_i1 + P->size[0]];
        L = sqrt(ab_idx_0 * ab_idx_0 + ab_idx_1 * ab_idx_1);
        if (L == 0.0) {
          ab_idx_0 = P_data[b_i1];
          ab_idx_1 = P_data[b_i1 + P->size[0]];
          b_loop_ub = d->size[0];
          d->size[0] = c_loop_ub + 1;
          emxEnsureCapacity_real_T(d, b_loop_ub);
          d_data = d->data;
          for (i = 0; i <= c_loop_ub; i++) {
            double varargin_1;
            b_loop_ub = b_i1 + i;
            L = P_data[b_loop_ub] - ab_idx_0;
            varargin_1 = P_data[b_loop_ub + P->size[0]] - ab_idx_1;
            d_data[i] = L * L + varargin_1 * varargin_1;
          }
          b_sqrt(d);
        } else {
          double b_P;
          double varargin_1;
          varargin_1 = P_data[b_i1 + P->size[0]];
          b_P = P_data[b_i1];
          b_loop_ub = ab->size[0];
          ab->size[0] = c_loop_ub + 1;
          emxEnsureCapacity_real_T(ab, b_loop_ub);
          d_data = ab->data;
          for (i = 0; i <= c_loop_ub; i++) {
            b_loop_ub = b_i1 + i;
            d_data[i] =
                ab_idx_0 * (P_data[b_loop_ub + P->size[0]] - varargin_1) -
                ab_idx_1 * (P_data[b_loop_ub] - b_P);
          }
          c_abs(ab, d);
          d_data = d->data;
          b_loop_ub = d->size[0];
          for (i = 0; i < b_loop_ub; i++) {
            d_data[i] /= L;
          }
        }
        ab_idx_0 = e_maximum(d, &b_loop_ub);
        if (ab_idx_0 > tol) {
          ab_idx_0 = (i0 + (double)b_loop_ub) - 1.0;
          if (tope + 2U > (unsigned int)pila->size[0]) {
            c_loop_ub = pila->size[0] + P->size[0];
            b_loop_ub = b_pila->size[0] * b_pila->size[1];
            b_pila->size[0] = c_loop_ub;
            b_pila->size[1] = 2;
            emxEnsureCapacity_real_T(b_pila, b_loop_ub);
            d_data = b_pila->data;
            b_loop_ub = pila->size[0];
            for (i = 0; i < 2; i++) {
              for (i2 = 0; i2 < b_loop_ub; i2++) {
                d_data[i2 + b_pila->size[0] * i] =
                    pila_data[i2 + pila->size[0] * i];
              }
            }
            for (i = 0; i < 2; i++) {
              for (i2 = 0; i2 < loop_ub; i2++) {
                d_data[(i2 + pila->size[0]) + b_pila->size[0] * i] = 0.0;
              }
            }
            b_loop_ub = pila->size[0] * pila->size[1];
            pila->size[0] = c_loop_ub;
            pila->size[1] = 2;
            emxEnsureCapacity_real_T(pila, b_loop_ub);
            pila_data = pila->data;
            b_loop_ub = b_pila->size[0] << 1;
            for (i = 0; i < b_loop_ub; i++) {
              pila_data[i] = d_data[i];
            }
          }
          pila_data[(int)tope] = i0;
          pila_data[(int)tope + pila->size[0]] = ab_idx_0;
          pila_data[(int)tope + 1] = ab_idx_0;
          pila_data[((int)tope + pila->size[0]) + 1] = i1;
          tope += 2U;
        }
      }
    }
    emxFree_real_T(&b_pila);
    emxFree_real_T(&ab);
    emxFree_real_T(&d);
    emxFree_real_T(&pila);
  }
}

void times(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] * in2_data[i * stride_1_0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }
  emxFree_real_T(&b_in1);
}

/* End of code generation (contar_esquinas.c) */
