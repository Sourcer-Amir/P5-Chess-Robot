/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv_warp_perspectiva.c
 *
 * Code generation for function 'ocv_warp_perspectiva'
 *
 */

/* Include files */
#include "ocv_warp_perspectiva.h"
#include "interp2.h"
#include "inv.h"
#include "meshgrid.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
void ocv_warp_perspectiva(const unsigned char img[8227008], const double M[9],
                          emxArray_uint8_T *out)
{
  static float b_img[2742336];
  emxArray_real32_T *r;
  emxArray_real32_T *x;
  emxArray_real32_T *y;
  emxArray_real_T *W;
  emxArray_real_T *b_yn;
  emxArray_real_T *r2;
  emxArray_real_T *rad;
  emxArray_real_T *v;
  emxArray_real_T *xn;
  double b_tmp_data[800];
  double tmp_data[800];
  double Mi[9];
  double b_varargin_1;
  double d;
  double varargin_1;
  double *W_data;
  double *r2_data;
  double *rad_data;
  double *v_data;
  double *xn_data;
  double *yn_data;
  float *x_data;
  int c;
  int i;
  int i1;
  int i2;
  unsigned char *out_data;
  /*  cv2.warpPerspective(img, M, (lado, lado)) con interpolacion bilineal y
   * borde negro. */
  /*  Si se dan K y dist, img es la imagen CRUDA (con distorsion) y M esta en
   * coordenadas de la */
  /*  imagen corregida: cada pixel se busca directo en la cruda (= cv2.remap +
   * warpPerspective, */
  /*  pero con una sola interpolacion y sin corregir la imagen completa). */
  inv(M, Mi);
  for (i = 0; i < 800; i++) {
    tmp_data[i] = i;
    b_tmp_data[i] = i;
  }
  emxInit_real_T(&b_yn, 2);
  emxInit_real_T(&v, 2);
  meshgrid(tmp_data, b_tmp_data, b_yn, v);
  v_data = v->data;
  yn_data = b_yn->data;
  emxInit_real_T(&W, 2);
  i1 = W->size[0] * W->size[1];
  W->size[0] = 800;
  W->size[1] = 800;
  emxEnsureCapacity_real_T(W, i1);
  W_data = W->data;
  varargin_1 = Mi[2];
  b_varargin_1 = Mi[5];
  d = Mi[8];
  for (i = 0; i < 640000; i++) {
    W_data[i] = (varargin_1 * yn_data[i] + b_varargin_1 * v_data[i]) + d;
  }
  emxInit_real_T(&xn, 2);
  i1 = xn->size[0] * xn->size[1];
  xn->size[0] = 800;
  xn->size[1] = 800;
  emxEnsureCapacity_real_T(xn, i1);
  xn_data = xn->data;
  varargin_1 = Mi[0];
  b_varargin_1 = Mi[3];
  d = Mi[6];
  for (i = 0; i < 640000; i++) {
    xn_data[i] = (((varargin_1 * yn_data[i] + b_varargin_1 * v_data[i]) + d) /
                      W_data[i] -
                  1081.32) /
                 1070.28;
  }
  varargin_1 = Mi[1];
  b_varargin_1 = Mi[4];
  d = Mi[7];
  for (i = 0; i < 640000; i++) {
    yn_data[i] = (((varargin_1 * yn_data[i] + b_varargin_1 * v_data[i]) + d) /
                      W_data[i] -
                  624.312) /
                 1070.5;
  }
  i1 = v->size[0] * v->size[1];
  v->size[0] = 800;
  v->size[1] = 800;
  emxEnsureCapacity_real_T(v, i1);
  v_data = v->data;
  for (i = 0; i < 640000; i++) {
    varargin_1 = xn_data[i];
    v_data[i] = varargin_1 * varargin_1;
  }
  i1 = W->size[0] * W->size[1];
  W->size[0] = 800;
  W->size[1] = 800;
  emxEnsureCapacity_real_T(W, i1);
  W_data = W->data;
  for (i = 0; i < 640000; i++) {
    varargin_1 = yn_data[i];
    W_data[i] = varargin_1 * varargin_1;
  }
  emxInit_real_T(&r2, 2);
  i1 = r2->size[0] * r2->size[1];
  r2->size[0] = 800;
  r2->size[1] = 800;
  emxEnsureCapacity_real_T(r2, i1);
  r2_data = r2->data;
  for (i = 0; i < 640000; i++) {
    r2_data[i] = v_data[i] + W_data[i];
  }
  emxInit_real_T(&rad, 2);
  i1 = rad->size[0] * rad->size[1];
  rad->size[0] = 800;
  rad->size[1] = 800;
  emxEnsureCapacity_real_T(rad, i1);
  rad_data = rad->data;
  for (i = 0; i < 640000; i++) {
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
  emxInit_real32_T(&x, 2);
  i1 = x->size[0] * x->size[1];
  x->size[0] = 800;
  x->size[1] = 800;
  emxEnsureCapacity_real32_T(x, i1);
  x_data = x->data;
  for (i = 0; i < 640000; i++) {
    x_data[i] =
        (float)((1070.28 * ((xn_data[i] * rad_data[i] +
                             0.0004737 * xn_data[i] * yn_data[i]) +
                            -0.000739462 * (r2_data[i] + 2.0 * v_data[i])) +
                 1081.32) +
                1.0);
  }
  emxFree_real_T(&v);
  emxInit_real32_T(&y, 2);
  i1 = y->size[0] * y->size[1];
  y->size[0] = 800;
  y->size[1] = 800;
  emxEnsureCapacity_real32_T(y, i1);
  x_data = y->data;
  for (i = 0; i < 640000; i++) {
    x_data[i] =
        (float)((1070.5 * ((yn_data[i] * rad_data[i] +
                            0.00023685 * (r2_data[i] + 2.0 * W_data[i])) +
                           -0.001478924 * xn_data[i] * yn_data[i]) +
                 624.312) +
                1.0);
  }
  emxFree_real_T(&rad);
  emxFree_real_T(&r2);
  emxFree_real_T(&b_yn);
  emxFree_real_T(&xn);
  emxFree_real_T(&W);
  /*  +1: indices de MATLAB */
  i1 = out->size[0] * out->size[1] * out->size[2];
  out->size[0] = 800;
  out->size[1] = 800;
  out->size[2] = 3;
  emxEnsureCapacity_uint8_T(out, i1);
  out_data = out->data;
  emxInit_real32_T(&r, 2);
  for (c = 0; c < 3; c++) {
    for (i = 0; i < 2742336; i++) {
      b_img[i] = img[i + c * 2742336];
    }
    interp2_local(b_img, x, y, r);
    x_data = r->data;
    for (i = 0; i < 800; i++) {
      for (i2 = 0; i2 < 800; i2++) {
        float f;
        unsigned char u;
        f = roundf(x_data[i2 + r->size[0] * i]);
        if (f < 256.0F) {
          if (f >= 0.0F) {
            u = (unsigned char)f;
          } else {
            u = 0U;
          }
        } else if (f >= 256.0F) {
          u = MAX_uint8_T;
        } else {
          u = 0U;
        }
        out_data[(i2 + 800 * i) + 640000 * c] = u;
      }
    }
  }
  emxFree_real32_T(&r);
  emxFree_real32_T(&y);
  emxFree_real32_T(&x);
}

/* End of code generation (ocv_warp_perspectiva.c) */
