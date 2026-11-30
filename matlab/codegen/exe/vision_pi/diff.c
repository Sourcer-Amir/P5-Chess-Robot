/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * diff.c
 *
 * Code generation for function 'diff'
 *
 */

/* Include files */
#include "diff.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
void b_diff(const emxArray_real_T *x, emxArray_real_T *y)
{
  const double *x_data;
  double *y_data;
  int dimSize;
  int m;
  int r;
  x_data = x->data;
  dimSize = x->size[0];
  if (x->size[0] <= 1) {
    y->size[0] = 0;
    y->size[1] = 2;
  } else {
    int iyStart;
    iyStart = y->size[0] * y->size[1];
    y->size[0] = x->size[0] - 1;
    y->size[1] = 2;
    emxEnsureCapacity_real_T(y, iyStart);
    y_data = y->data;
    iyStart = 0;
    for (r = 0; r < 2; r++) {
      double work_data;
      int ixLead_tmp;
      ixLead_tmp = r * dimSize;
      work_data = x_data[ixLead_tmp];
      for (m = 2; m <= dimSize; m++) {
        double tmp1;
        double tmp2;
        tmp1 = x_data[(ixLead_tmp + m) - 1];
        tmp2 = work_data;
        work_data = tmp1;
        y_data[(iyStart + m) - 2] = tmp1 - tmp2;
      }
      iyStart = (iyStart + dimSize) - 1;
    }
  }
}

void diff(const emxArray_real_T *x, emxArray_real_T *y)
{
  const double *x_data;
  double work_data;
  double *y_data;
  int dimSize;
  int i;
  int m;
  x_data = x->data;
  dimSize = x->size[0];
  i = y->size[0];
  y->size[0] = x->size[0] - 1;
  emxEnsureCapacity_real_T(y, i);
  y_data = y->data;
  work_data = x_data[0];
  for (m = 2; m <= dimSize; m++) {
    double tmp2;
    tmp2 = work_data;
    work_data = x_data[m - 1];
    y_data[m - 2] = work_data - tmp2;
  }
}

/* End of code generation (diff.c) */
