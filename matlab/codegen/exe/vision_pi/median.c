/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * median.c
 *
 * Code generation for function 'median'
 *
 */

/* Include files */
#include "median.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include "vmedian.h"

/* Function Definitions */
double median(const emxArray_real_T *x)
{
  emxArray_real_T *xPacked;
  const double *x_data;
  double y;
  double *xPacked_data;
  int i1;
  x_data = x->data;
  if (x->size[0] == 0) {
    y = rtNaN;
  } else {
    int i;
    int loop_ub;
    emxInit_real_T(&xPacked, 1);
    loop_ub = x->size[0];
    i = xPacked->size[0];
    xPacked->size[0] = x->size[0];
    emxEnsureCapacity_real_T(xPacked, i);
    xPacked_data = xPacked->data;
    for (i1 = 0; i1 < loop_ub; i1++) {
      xPacked_data[i1] = x_data[i1];
    }
    y = vmedian(xPacked, x->size[0]);
    emxFree_real_T(&xPacked);
  }
  return y;
}

/* End of code generation (median.c) */
