/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sortrows.c
 *
 * Code generation for function 'sortrows'
 *
 */

/* Include files */
#include "sortrows.h"
#include "rt_nonfinite.h"
#include "sortLE.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
void sortrows(emxArray_real_T *y, emxArray_real_T *ndx)
{
  emxArray_int32_T *idx;
  emxArray_int32_T *iwork;
  emxArray_real_T *ycol;
  double *y_data;
  double *ycol_data;
  int col_data[3];
  int col_size[2];
  int b_n;
  int j;
  int k;
  int loop_ub;
  int n;
  int pEnd;
  int qEnd;
  int *idx_data;
  int *iwork_data;
  y_data = y->data;
  n = y->size[1];
  col_size[1] = n;
  for (k = 0; k < n; k++) {
    col_data[k] = k + 1;
  }
  b_n = y->size[0] + 1;
  emxInit_int32_T(&idx, 1);
  loop_ub = y->size[0];
  pEnd = idx->size[0];
  idx->size[0] = loop_ub;
  emxEnsureCapacity_int32_T(idx, pEnd);
  idx_data = idx->data;
  for (k = 0; k < loop_ub; k++) {
    idx_data[k] = 0;
  }
  if (y->size[0] == 0) {
    for (k = 0; k <= b_n - 2; k++) {
      idx_data[k] = k + 1;
    }
  } else {
    int i;
    emxInit_int32_T(&iwork, 1);
    pEnd = iwork->size[0];
    iwork->size[0] = loop_ub;
    emxEnsureCapacity_int32_T(iwork, pEnd);
    iwork_data = iwork->data;
    pEnd = y->size[0] - 1;
    for (k = 1; k <= pEnd; k += 2) {
      if (sortLE(y, col_data, col_size, k, k + 1)) {
        idx_data[k - 1] = k;
        idx_data[k] = k + 1;
      } else {
        idx_data[k - 1] = k + 1;
        idx_data[k] = k;
      }
    }
    if (((unsigned int)y->size[0] & 1U) != 0U) {
      idx_data[pEnd] = loop_ub;
    }
    i = 2;
    while (i < b_n - 1) {
      int b_j;
      int i2;
      i2 = i << 1;
      b_j = 1;
      for (pEnd = i + 1; pEnd < b_n; pEnd = qEnd + i) {
        int b_k;
        int kEnd;
        int p;
        int q;
        p = b_j;
        q = pEnd;
        qEnd = b_j + i2;
        if (qEnd > b_n) {
          qEnd = b_n;
        }
        b_k = 0;
        kEnd = qEnd - b_j;
        while (b_k < kEnd) {
          int b_i;
          int i1;
          b_i = idx_data[q - 1];
          i1 = idx_data[p - 1];
          if (sortLE(y, col_data, col_size, i1, b_i)) {
            iwork_data[b_k] = i1;
            p++;
            if (p == pEnd) {
              while (q < qEnd) {
                b_k++;
                iwork_data[b_k] = idx_data[q - 1];
                q++;
              }
            }
          } else {
            iwork_data[b_k] = b_i;
            q++;
            if (q == qEnd) {
              while (p < pEnd) {
                b_k++;
                iwork_data[b_k] = idx_data[p - 1];
                p++;
              }
            }
          }
          b_k++;
        }
        for (k = 0; k < kEnd; k++) {
          idx_data[(b_j + k) - 1] = iwork_data[k];
        }
        b_j = qEnd;
      }
      i = i2;
    }
    emxFree_int32_T(&iwork);
  }
  emxInit_real_T(&ycol, 1);
  pEnd = ycol->size[0];
  ycol->size[0] = loop_ub;
  emxEnsureCapacity_real_T(ycol, pEnd);
  ycol_data = ycol->data;
  for (j = 0; j < n; j++) {
    for (k = 0; k < loop_ub; k++) {
      ycol_data[k] = y_data[(idx_data[k] + y->size[0] * j) - 1];
    }
    for (k = 0; k < loop_ub; k++) {
      y_data[k + y->size[0] * j] = ycol_data[k];
    }
  }
  emxFree_real_T(&ycol);
  pEnd = ndx->size[0];
  ndx->size[0] = loop_ub;
  emxEnsureCapacity_real_T(ndx, pEnd);
  y_data = ndx->data;
  for (k = 0; k < loop_ub; k++) {
    y_data[k] = idx_data[k];
  }
  emxFree_int32_T(&idx);
}

/* End of code generation (sortrows.c) */
