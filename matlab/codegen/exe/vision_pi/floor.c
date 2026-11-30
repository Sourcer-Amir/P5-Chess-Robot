/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * floor.c
 *
 * Code generation for function 'floor'
 *
 */

/* Include files */
#include "floor.h"
#include "rt_nonfinite.h"
#include "vision_pi_types.h"
#include <math.h>

/* Function Definitions */
void b_floor(emxArray_real_T *x)
{
  double *x_data;
  int k;
  int nx;
  x_data = x->data;
  nx = x->size[0];
  for (k = 0; k < nx; k++) {
    x_data[k] = floor(x_data[k]);
  }
}

/* End of code generation (floor.c) */
