/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * puntos_sin_distorsion.c
 *
 * Code generation for function 'puntos_sin_distorsion'
 *
 */

/* Include files */
#include "puntos_sin_distorsion.h"
#include "div.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Declarations */
static void binary_expand_op_12(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3);

static void plus(emxArray_real_T *in1, const emxArray_real_T *in2,
                 const emxArray_real_T *in3);

/* Function Definitions */
static void binary_expand_op_12(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in3->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] =
        -0.001478924 * in2_data[i * stride_0_0] * in3_data[i * stride_1_0];
  }
}

static void plus(emxArray_real_T *in1, const emxArray_real_T *in2,
                 const emxArray_real_T *in3)
{
  const double *in2_data;
  const double *in3_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in3->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = in2_data[i * stride_0_0] + in3_data[i * stride_1_0];
  }
}

void puntos_sin_distorsion(const emxArray_real_T *p, emxArray_real_T *q)
{
  emxArray_real_T *b;
  emxArray_real_T *b_b;
  emxArray_real_T *r;
  emxArray_real_T *r2;
  emxArray_real_T *rad;
  emxArray_real_T *x;
  emxArray_real_T *xd;
  emxArray_real_T *y;
  emxArray_real_T *yd;
  const double *p_data;
  double *b_b_data;
  double *b_data;
  double *r1;
  double *r2_data;
  double *rad_data;
  double *x_data;
  double *xd_data;
  double *y_data;
  double *yd_data;
  int b_loop_ub;
  int i;
  int it;
  int loop_ub;
  p_data = p->data;
  /*  Como cv2.undistortPoints(p, K, dist, P=K): de pixeles de la imagen cruda
   * (con distorsion) */
  /*  a pixeles de la imagen corregida. p: N x 2. Iteracion de punto fijo (como
   * OpenCV). */
  emxInit_real_T(&xd, 1);
  loop_ub = p->size[0];
  b_loop_ub = xd->size[0];
  xd->size[0] = p->size[0];
  emxEnsureCapacity_real_T(xd, b_loop_ub);
  xd_data = xd->data;
  emxInit_real_T(&yd, 1);
  b_loop_ub = yd->size[0];
  yd->size[0] = p->size[0];
  emxEnsureCapacity_real_T(yd, b_loop_ub);
  yd_data = yd->data;
  for (i = 0; i < loop_ub; i++) {
    xd_data[i] = (p_data[i] - 1081.32) / 1070.28;
    yd_data[i] = (p_data[i + p->size[0]] - 624.312) / 1070.5;
  }
  emxInit_real_T(&x, 1);
  b_loop_ub = x->size[0];
  x->size[0] = p->size[0];
  emxEnsureCapacity_real_T(x, b_loop_ub);
  x_data = x->data;
  emxInit_real_T(&y, 1);
  b_loop_ub = y->size[0];
  y->size[0] = p->size[0];
  emxEnsureCapacity_real_T(y, b_loop_ub);
  y_data = y->data;
  for (i = 0; i < loop_ub; i++) {
    x_data[i] = xd_data[i];
    y_data[i] = yd_data[i];
  }
  emxInit_real_T(&r2, 1);
  emxInit_real_T(&rad, 1);
  emxInit_real_T(&b, 1);
  emxInit_real_T(&b_b, 1);
  emxInit_real_T(&r, 1);
  for (it = 0; it < 20; it++) {
    double varargin_1;
    int c_loop_ub;
    int d_loop_ub;
    c_loop_ub = x->size[0];
    b_loop_ub = b->size[0];
    b->size[0] = x->size[0];
    emxEnsureCapacity_real_T(b, b_loop_ub);
    b_data = b->data;
    for (i = 0; i < c_loop_ub; i++) {
      varargin_1 = x_data[i];
      b_data[i] = varargin_1 * varargin_1;
    }
    loop_ub = y->size[0];
    b_loop_ub = b_b->size[0];
    b_b->size[0] = y->size[0];
    emxEnsureCapacity_real_T(b_b, b_loop_ub);
    b_b_data = b_b->data;
    for (i = 0; i < loop_ub; i++) {
      varargin_1 = y_data[i];
      b_b_data[i] = varargin_1 * varargin_1;
    }
    if (b->size[0] == b_b->size[0]) {
      b_loop_ub = r2->size[0];
      r2->size[0] = x->size[0];
      emxEnsureCapacity_real_T(r2, b_loop_ub);
      r2_data = r2->data;
      for (i = 0; i < c_loop_ub; i++) {
        r2_data[i] = b_data[i] + b_b_data[i];
      }
    } else {
      plus(r2, b, b_b);
      r2_data = r2->data;
    }
    d_loop_ub = r2->size[0];
    b_loop_ub = rad->size[0];
    rad->size[0] = r2->size[0];
    emxEnsureCapacity_real_T(rad, b_loop_ub);
    rad_data = rad->data;
    for (i = 0; i < d_loop_ub; i++) {
      double b_varargin_1;
      b_varargin_1 = r2_data[i];
      varargin_1 = r2_data[i];
      if (rtIsNaN(varargin_1)) {
        varargin_1 = rtNaN;
      } else {
        varargin_1 = pow(varargin_1, 3.0);
      }
      rad_data[i] = ((-0.0507349 * r2_data[i] + 1.0) +
                     0.0215087 * (b_varargin_1 * b_varargin_1)) +
                    -0.00849305 * varargin_1;
    }
    if (x->size[0] == y->size[0]) {
      b_loop_ub = r->size[0];
      r->size[0] = x->size[0];
      emxEnsureCapacity_real_T(r, b_loop_ub);
      r1 = r->data;
      for (i = 0; i < c_loop_ub; i++) {
        r1[i] = -0.001478924 * x_data[i] * y_data[i];
      }
    } else {
      binary_expand_op_12(r, x, y);
      r1 = r->data;
    }
    if (x->size[0] == 1) {
      b_loop_ub = y->size[0];
    } else {
      b_loop_ub = x->size[0];
    }
    if (r2->size[0] == 1) {
      loop_ub = b->size[0];
    } else {
      loop_ub = r2->size[0];
    }
    if (b_loop_ub == 1) {
      d_loop_ub = loop_ub;
    } else {
      d_loop_ub = b_loop_ub;
    }
    if (xd->size[0] == 1) {
      c_loop_ub = d_loop_ub;
    } else {
      c_loop_ub = xd->size[0];
    }
    if ((x->size[0] == y->size[0]) && (r2->size[0] == b->size[0]) &&
        (b_loop_ub == loop_ub) && (xd->size[0] == d_loop_ub) &&
        (c_loop_ub == rad->size[0])) {
      loop_ub = xd->size[0];
      b_loop_ub = x->size[0];
      x->size[0] = xd->size[0];
      emxEnsureCapacity_real_T(x, b_loop_ub);
      x_data = x->data;
      for (i = 0; i < loop_ub; i++) {
        x_data[i] =
            (xd_data[i] - (0.0004737 * x_data[i] * y_data[i] +
                           -0.000739462 * (r2_data[i] + 2.0 * b_data[i]))) /
            rad_data[i];
      }
    } else {
      binary_expand_op_11(x, xd, y, r2, b, rad);
      x_data = x->data;
    }
    if (r2->size[0] == 1) {
      b_loop_ub = b_b->size[0];
    } else {
      b_loop_ub = r2->size[0];
    }
    if (b_loop_ub == 1) {
      loop_ub = r->size[0];
    } else {
      loop_ub = b_loop_ub;
    }
    if (yd->size[0] == 1) {
      d_loop_ub = loop_ub;
    } else {
      d_loop_ub = yd->size[0];
    }
    if ((r2->size[0] == b_b->size[0]) && (b_loop_ub == r->size[0]) &&
        (yd->size[0] == loop_ub) && (d_loop_ub == rad->size[0])) {
      loop_ub = yd->size[0];
      b_loop_ub = y->size[0];
      y->size[0] = yd->size[0];
      emxEnsureCapacity_real_T(y, b_loop_ub);
      y_data = y->data;
      for (i = 0; i < loop_ub; i++) {
        y_data[i] = (yd_data[i] -
                     (0.00023685 * (r2_data[i] + 2.0 * b_b_data[i]) + r1[i])) /
                    rad_data[i];
      }
    } else {
      binary_expand_op_10(y, yd, r2, b_b, r, rad);
      y_data = y->data;
    }
  }
  emxFree_real_T(&r);
  emxFree_real_T(&b_b);
  emxFree_real_T(&b);
  emxFree_real_T(&rad);
  emxFree_real_T(&r2);
  emxFree_real_T(&yd);
  emxFree_real_T(&xd);
  loop_ub = x->size[0];
  b_loop_ub = q->size[0] * q->size[1];
  q->size[0] = x->size[0];
  q->size[1] = 2;
  emxEnsureCapacity_real_T(q, b_loop_ub);
  xd_data = q->data;
  for (i = 0; i < loop_ub; i++) {
    xd_data[i] = x_data[i] * 1070.28 + 1081.32;
  }
  emxFree_real_T(&x);
  b_loop_ub = y->size[0];
  for (i = 0; i < b_loop_ub; i++) {
    xd_data[i + q->size[0]] = y_data[i] * 1070.5 + 624.312;
  }
  emxFree_real_T(&y);
}

/* End of code generation (puntos_sin_distorsion.c) */
