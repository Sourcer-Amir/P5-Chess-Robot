/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * meshgrid.c
 *
 * Code generation for function 'meshgrid'
 *
 */

/* Include files */
#include "meshgrid.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
void meshgrid(const double x_data[], const double y_data[], emxArray_real_T *xx,
              emxArray_real_T *yy)
{
  double *xx_data;
  double *yy_data;
  int b_i;
  int i;
  int j;
  i = xx->size[0] * xx->size[1];
  xx->size[0] = 800;
  xx->size[1] = 800;
  emxEnsureCapacity_real_T(xx, i);
  xx_data = xx->data;
  i = yy->size[0] * yy->size[1];
  yy->size[0] = 800;
  yy->size[1] = 800;
  emxEnsureCapacity_real_T(yy, i);
  yy_data = yy->data;
  for (j = 0; j < 800; j++) {
    double d;
    d = x_data[j];
    for (b_i = 0; b_i < 800; b_i++) {
      xx_data[b_i + xx->size[0] * j] = d;
      yy_data[b_i + yy->size[0] * j] = y_data[b_i];
    }
  }
}

/* End of code generation (meshgrid.c) */
