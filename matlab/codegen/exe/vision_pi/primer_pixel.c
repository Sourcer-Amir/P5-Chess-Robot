/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * primer_pixel.c
 *
 * Code generation for function 'primer_pixel'
 *
 */

/* Include files */
#include "primer_pixel.h"
#include "accumarray.h"
#include "findHelper.h"
#include "floor.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <math.h>

/* Function Definitions */
void primer_pixel(const emxArray_real_T *L, double n, emxArray_real_T *xs,
                  emxArray_real_T *ys, emxArray_real_T *cuenta)
{
  emxArray_boolean_T *b_Lt;
  emxArray_int32_T *b_i;
  emxArray_int32_T *b_r;
  emxArray_real_T *Lt;
  emxArray_real_T *lab;
  emxArray_real_T *r;
  emxArray_real_T *xx;
  emxArray_real_T *yy;
  const double *L_data;
  double *Lt_data;
  double *lab_data;
  double *xx_data;
  double *ys_data;
  double *yy_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int *r_data;
  bool *b_Lt_data;
  L_data = L->data;
  /*  Para cada etiqueta 1..n de L: su primer pixel en orden de lectura (fila
   * por fila, como */
  /*  recorre OpenCV) y cuantos pixeles tiene. xs, ys desde 1. */
  emxInit_real_T(&Lt, 2);
  loop_ub = Lt->size[0] * Lt->size[1];
  Lt->size[0] = 800;
  Lt->size[1] = 800;
  emxEnsureCapacity_real_T(Lt, loop_ub);
  Lt_data = Lt->data;
  for (i = 0; i < 800; i++) {
    for (i1 = 0; i1 < 800; i1++) {
      Lt_data[i1 + 800 * i] = L_data[i + 800 * i1];
    }
  }
  /*  al trasponer, find() recorre fila por fila */
  emxInit_boolean_T(&b_Lt, 2);
  loop_ub = b_Lt->size[0] * b_Lt->size[1];
  b_Lt->size[0] = 800;
  b_Lt->size[1] = 800;
  emxEnsureCapacity_boolean_T(b_Lt, loop_ub);
  b_Lt_data = b_Lt->data;
  for (i = 0; i < 640000; i++) {
    b_Lt_data[i] = (Lt_data[i] > 0.0);
  }
  emxInit_int32_T(&b_i, 1);
  findHelper(b_Lt, b_i);
  r_data = b_i->data;
  emxFree_boolean_T(&b_Lt);
  emxInit_real_T(&lab, 1);
  b_loop_ub = b_i->size[0];
  loop_ub = lab->size[0];
  lab->size[0] = b_i->size[0];
  emxEnsureCapacity_real_T(lab, loop_ub);
  lab_data = lab->data;
  emxInit_real_T(&yy, 1);
  loop_ub = yy->size[0];
  yy->size[0] = b_i->size[0];
  emxEnsureCapacity_real_T(yy, loop_ub);
  yy_data = yy->data;
  for (i = 0; i < b_loop_ub; i++) {
    lab_data[i] = Lt_data[r_data[i] - 1];
    yy_data[i] = (double)r_data[i] - 1.0;
  }
  emxFree_real_T(&Lt);
  emxInit_real_T(&xx, 1);
  loop_ub = xx->size[0];
  xx->size[0] = b_i->size[0];
  emxEnsureCapacity_real_T(xx, loop_ub);
  xx_data = xx->data;
  emxInit_real_T(&r, 1);
  loop_ub = r->size[0];
  r->size[0] = b_i->size[0];
  emxEnsureCapacity_real_T(r, loop_ub);
  Lt_data = r->data;
  for (i = 0; i < b_loop_ub; i++) {
    double varargin_1;
    varargin_1 = yy_data[i];
    xx_data[i] = fmod(varargin_1, 800.0) + 1.0;
    Lt_data[i] = yy_data[i] / 800.0;
  }
  b_floor(r);
  Lt_data = r->data;
  b_loop_ub = r->size[0];
  loop_ub = yy->size[0];
  yy->size[0] = r->size[0];
  emxEnsureCapacity_real_T(yy, loop_ub);
  yy_data = yy->data;
  for (i = 0; i < b_loop_ub; i++) {
    yy_data[i] = Lt_data[i] + 1.0;
  }
  emxFree_real_T(&r);
  b_loop_ub = (int)n;
  loop_ub = xs->size[0];
  xs->size[0] = (int)n;
  emxEnsureCapacity_real_T(xs, loop_ub);
  Lt_data = xs->data;
  for (i = 0; i < b_loop_ub; i++) {
    Lt_data[i] = 0.0;
  }
  loop_ub = ys->size[0];
  ys->size[0] = (int)n;
  emxEnsureCapacity_real_T(ys, loop_ub);
  ys_data = ys->data;
  for (i = 0; i < b_loop_ub; i++) {
    ys_data[i] = 0.0;
  }
  emxInit_int32_T(&b_r, 2);
  r_data = b_r->data;
  if (b_i->size[0] < 1) {
    b_r->size[0] = 1;
    b_r->size[1] = 0;
  } else {
    loop_ub = b_r->size[0] * b_r->size[1];
    b_r->size[0] = 1;
    b_r->size[1] = b_i->size[0];
    emxEnsureCapacity_int32_T(b_r, loop_ub);
    r_data = b_r->data;
    loop_ub = b_i->size[0] - 1;
    for (i = 0; i <= loop_ub; i++) {
      r_data[i] = b_i->size[0] - i;
    }
  }
  emxFree_int32_T(&b_i);
  /*  al revisar al reves, el primero en orden queda al final */
  b_loop_ub = b_r->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    loop_ub = r_data[i];
    Lt_data[(int)lab_data[loop_ub - 1] - 1] = xx_data[loop_ub - 1];
  }
  emxFree_real_T(&xx);
  for (i = 0; i < b_loop_ub; i++) {
    loop_ub = r_data[i];
    ys_data[(int)lab_data[loop_ub - 1] - 1] = yy_data[loop_ub - 1];
  }
  double b_n[2];
  emxFree_int32_T(&b_r);
  emxFree_real_T(&yy);
  b_n[0] = n;
  accumarray(lab, b_n, cuenta);
  emxFree_real_T(&lab);
}

/* End of code generation (primer_pixel.c) */
