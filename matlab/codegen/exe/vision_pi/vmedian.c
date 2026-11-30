/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * vmedian.c
 *
 * Code generation for function 'vmedian'
 *
 */

/* Include files */
#include "vmedian.h"
#include "quickselect.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
double vmedian(emxArray_real_T *v, int n)
{
  emxArray_real_T *a__4;
  double m;
  double *a__4_data;
  double *v_data;
  int b_j2;
  int i;
  int j2;
  int j3;
  v_data = v->data;
  if (n <= 4) {
    if (n == 1) {
      m = v_data[0];
    } else if (n == 2) {
      m = v_data[0] + (v_data[1] - v_data[0]) / 2.0;
    } else if (n == 3) {
      if (v_data[0] < v_data[1]) {
        if (v_data[1] < v_data[2]) {
          b_j2 = 1;
        } else if (v_data[0] < v_data[2]) {
          b_j2 = 2;
        } else {
          b_j2 = 0;
        }
      } else if (v_data[0] < v_data[2]) {
        b_j2 = 0;
      } else if (v_data[1] < v_data[2]) {
        b_j2 = 2;
      } else {
        b_j2 = 1;
      }
      m = v_data[b_j2];
    } else {
      if (v_data[0] < v_data[1]) {
        if (v_data[1] < v_data[2]) {
          b_j2 = 0;
          j2 = 1;
          j3 = 2;
        } else if (v_data[0] < v_data[2]) {
          b_j2 = 0;
          j2 = 2;
          j3 = 1;
        } else {
          b_j2 = 2;
          j2 = 0;
          j3 = 1;
        }
      } else if (v_data[0] < v_data[2]) {
        b_j2 = 1;
        j2 = 0;
        j3 = 2;
      } else if (v_data[1] < v_data[2]) {
        b_j2 = 1;
        j2 = 2;
        j3 = 0;
      } else {
        b_j2 = 2;
        j2 = 1;
        j3 = 0;
      }
      if (v_data[b_j2] < v_data[3]) {
        if (v_data[3] < v_data[j3]) {
          m = v_data[j2] + (v_data[3] - v_data[j2]) / 2.0;
        } else {
          m = v_data[j2] + (v_data[j3] - v_data[j2]) / 2.0;
        }
      } else {
        m = v_data[b_j2] + (v_data[j2] - v_data[b_j2]) / 2.0;
      }
    }
  } else {
    int midm1;
    midm1 = n >> 1;
    emxInit_real_T(&a__4, 1);
    if (((unsigned int)n & 1U) == 0U) {
      m = quickselect(v, midm1 + 1, n, &b_j2, &j3);
      v_data = v->data;
      if (midm1 < b_j2) {
        j2 = v->size[0];
        b_j2 = a__4->size[0];
        a__4->size[0] = j2;
        emxEnsureCapacity_real_T(a__4, b_j2);
        a__4_data = a__4->data;
        for (i = 0; i < j2; i++) {
          a__4_data[i] = v_data[i];
        }
        double b;
        b = quickselect(a__4, midm1, j3 - 1, &b_j2, &j2);
        m += (b - m) / 2.0;
      }
    } else {
      j2 = v->size[0];
      b_j2 = a__4->size[0];
      a__4->size[0] = j2;
      emxEnsureCapacity_real_T(a__4, b_j2);
      a__4_data = a__4->data;
      for (i = 0; i < j2; i++) {
        a__4_data[i] = v_data[i];
      }
      m = quickselect(a__4, midm1 + 1, n, &b_j2, &j2);
    }
    emxFree_real_T(&a__4);
  }
  return m;
}

/* End of code generation (vmedian.c) */
