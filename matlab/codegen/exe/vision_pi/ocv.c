/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv.c
 *
 * Code generation for function 'ocv'
 *
 */

/* Include files */
#include "ocv.h"
#include "accumarray.h"
#include "bwlabel.h"
#include "div.h"
#include "find.h"
#include "findHelper.h"
#include "floor.h"
#include "interp2.h"
#include "inv.h"
#include "meshgrid.h"
#include "minOrMax.h"
#include "mldivide.h"
#include "mod.h"
#include "rt_nonfinite.h"
#include "sum.h"
#include "useConstantDim.h"
#include "vision_pi_data.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Variable Definitions */
static const bool bv[25] = {false, true,  true,  true, false, false, true,
                            true,  true,  false, true, true,  true,  true,
                            true,  false, true,  true, true,  false, false,
                            true,  true,  true,  false};

/* Function Declarations */
static void b_ocv_caja_filas(const emxArray_boolean_T *m,
                             emxArray_boolean_T *out);

static void binary_expand_op_1(emxArray_boolean_T *in1, const int in2[2],
                               const emxArray_real_T *in3,
                               const emxArray_real_T *in4,
                               const emxArray_uint8_T *in5);

static void binary_expand_op_12(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3);

static void binary_expand_op_19(emxArray_boolean_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_uint8_T *in3);

static void binary_expand_op_2(emxArray_real_T *in1, const double in2[255],
                               const emxArray_uint8_T *in3);

static void binary_expand_op_20(emxArray_boolean_T *in1,
                                const emxArray_real_T *in2,
                                const unsigned char in3[6], int in4,
                                const unsigned char in5[6],
                                const emxArray_real_T *in6,
                                const emxArray_uint8_T *in7);

static void binary_expand_op_3(emxArray_boolean_T *in1,
                               const emxArray_uint8_T *in2,
                               const emxArray_uint8_T *in3);

static void binary_expand_op_35(emxArray_boolean_T *in1,
                                const emxArray_real32_T *in2, int in3, int in4,
                                int in5);

static void binary_expand_op_36(emxArray_boolean_T *in1,
                                const emxArray_real32_T *in2, int in3, int in4,
                                int in5);

static void binary_expand_op_5(emxArray_real_T *in1,
                               const emxArray_uint8_T *in2,
                               const emxArray_uint8_T *in3,
                               const emxArray_uint8_T *in4);

static void binary_expand_op_6(emxArray_boolean_T *in1, const int in2[2],
                               const emxArray_real_T *in3,
                               const emxArray_uint8_T *in4);

static void binary_expand_op_8(emxArray_boolean_T *in1,
                               const emxArray_real32_T *in2, int in3, int in4,
                               int in5);

static void binary_expand_op_9(emxArray_boolean_T *in1,
                               const emxArray_real32_T *in2, int in3, int in4,
                               int in5);

static void minus(emxArray_uint8_T *in1, const emxArray_uint8_T *in2);

static void ocv_caja_filas(const emxArray_boolean_T *m,
                           emxArray_boolean_T *out);

static void ocv_primer_pixel(const emxArray_real_T *L, double n,
                             emxArray_real_T *xs, emxArray_real_T *ys,
                             emxArray_real_T *cuenta);

static void plus(emxArray_real_T *in1, const emxArray_real_T *in2,
                 const emxArray_real_T *in3);

/* Function Definitions */
static void b_ocv_caja_filas(const emxArray_boolean_T *m,
                             emxArray_boolean_T *out)
{
  emxArray_boolean_T *P;
  emxArray_real32_T *c;
  emxArray_real32_T *r;
  float *c_data;
  float *r1;
  int P_idx_0;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int result;
  short sizes_idx_0;
  signed char input_sizes_idx_0;
  const bool *m_data;
  bool empty_non_axis_sizes;
  bool *P_data;
  m_data = m->data;
  /*  Ventana vertical de largo k (ancla floor(k/2)), con sumas acumuladas. */
  loop_ub = m->size[1];
  emxInit_boolean_T(&P, 2);
  P_idx_0 = P->size[0] * P->size[1];
  P->size[0] = m->size[0] + 12;
  P->size[1] = m->size[1];
  emxEnsureCapacity_boolean_T(P, P_idx_0);
  P_data = P->data;
  b_loop_ub = (m->size[0] + 12) * m->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    P_data[i] = true;
  }
  if (m->size[0] + 6 < 7) {
    result = -6;
    P_idx_0 = -6;
  } else {
    result = 0;
    P_idx_0 = m->size[0];
  }
  P_idx_0 -= result;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < P_idx_0; i1++) {
      P_data[((result + i1) + P->size[0] * i) + 6] = m_data[i1 + P_idx_0 * i];
    }
  }
  emxInit_real32_T(&r, 2);
  P_idx_0 = r->size[0] * r->size[1];
  r->size[0] = m->size[0] + 12;
  r->size[1] = m->size[1];
  emxEnsureCapacity_real32_T(r, P_idx_0);
  r1 = r->data;
  for (i = 0; i < b_loop_ub; i++) {
    r1[i] = P_data[i];
  }
  emxFree_boolean_T(&P);
  useConstantDim(r, 1);
  r1 = r->data;
  if (m->size[1] != 0) {
    result = m->size[1];
  } else if (r->size[1] != 0) {
    result = r->size[1];
  } else {
    result = 0;
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || (m->size[1] != 0)) {
    input_sizes_idx_0 = 1;
  } else {
    input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || (r->size[1] != 0)) {
    sizes_idx_0 = (short)r->size[0];
  } else {
    sizes_idx_0 = 0;
  }
  b_loop_ub = sizes_idx_0;
  emxInit_real32_T(&c, 2);
  P_idx_0 = c->size[0] * c->size[1];
  c->size[0] = input_sizes_idx_0 + sizes_idx_0;
  c->size[1] = result;
  emxEnsureCapacity_real32_T(c, P_idx_0);
  c_data = c->data;
  for (i1 = 0; i1 < result; i1++) {
    P_idx_0 = input_sizes_idx_0;
    for (i = 0; i < P_idx_0; i++) {
      c_data[c->size[0] * i1] = 0.0F;
    }
    P_idx_0 = sizes_idx_0;
    for (i = 0; i < P_idx_0; i++) {
      c_data[(i + input_sizes_idx_0) + c->size[0] * i1] =
          r1[i + b_loop_ub * i1];
    }
  }
  emxFree_real32_T(&r);
  if (m->size[0] + 13 < 14) {
    b_loop_ub = 0;
    P_idx_0 = -1;
  } else {
    b_loop_ub = 13;
    P_idx_0 = m->size[0] + 12;
  }
  /*  pixeles encendidos en la ventana */
  loop_ub = P_idx_0 - b_loop_ub;
  if (loop_ub + 1 == m->size[0]) {
    P_idx_0 = out->size[0] * out->size[1];
    out->size[0] = loop_ub + 1;
    result = c->size[1];
    out->size[1] = c->size[1];
    emxEnsureCapacity_boolean_T(out, P_idx_0);
    P_data = out->data;
    for (i = 0; i < result; i++) {
      for (i1 = 0; i1 <= loop_ub; i1++) {
        P_data[i1 + out->size[0] * i] =
            (c_data[(b_loop_ub + i1) + c->size[0] * i] -
                 c_data[i1 + c->size[0] * i] ==
             13.0F);
      }
    }
  } else {
    binary_expand_op_9(out, c, b_loop_ub, P_idx_0 - 12, m->size[0] - 1);
  }
  emxFree_real32_T(&c);
}

static void binary_expand_op_1(emxArray_boolean_T *in1, const int in2[2],
                               const emxArray_real_T *in3,
                               const emxArray_real_T *in4,
                               const emxArray_uint8_T *in5)
{
  const double *in3_data;
  const double *in4_data;
  int i;
  int loop_ub;
  int stride_1_0;
  int stride_2_0;
  int stride_4_0;
  const unsigned char *in5_data;
  bool *in1_data;
  in5_data = in5->data;
  in4_data = in4->data;
  in3_data = in3->data;
  if (in5->size[0] == 1) {
    if (in4->size[0] == 1) {
      loop_ub = in3->size[0];
    } else {
      loop_ub = in4->size[0];
    }
  } else {
    loop_ub = in5->size[0];
  }
  if (loop_ub == 1) {
    loop_ub = in2[0];
  }
  stride_1_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_1_0 = (in3->size[0] != 1);
  stride_2_0 = (in4->size[0] != 1);
  stride_4_0 = (in5->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    double d;
    double d1;
    d = in3_data[i * stride_1_0];
    d1 = in4_data[i * stride_2_0];
    in1_data[i] = ((d >= 35.0) && (d <= 89.0) && (d1 >= 70.0) &&
                   (d1 <= 255.0) && (in5_data[i * stride_4_0] >= 40));
  }
}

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

static void binary_expand_op_19(emxArray_boolean_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_uint8_T *in3)
{
  emxArray_boolean_T *b_in1;
  const double *in2_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  const unsigned char *in3_data;
  bool *b_in1_data;
  bool *in1_data;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_boolean_T(&b_in1, 1);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    double in1_tmp;
    int in1_tmp_tmp;
    in1_tmp_tmp = i * stride_1_0;
    in1_tmp = in2_data[in1_tmp_tmp];
    b_in1_data[i] = (in1_data[i * stride_0_0] ||
                     ((in1_tmp >= 100.0) && (in1_tmp <= 255.0) &&
                      (in3_data[in1_tmp_tmp] >= 60)));
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }
  emxFree_boolean_T(&b_in1);
}

static void binary_expand_op_2(emxArray_real_T *in1, const double in2[255],
                               const emxArray_uint8_T *in3)
{
  emxArray_real_T *b_in1;
  double b_dv[256];
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  const unsigned char *in3_data;
  in3_data = in3->data;
  in1_data = in1->data;
  b_dv[0] = 0.0;
  memcpy(&b_dv[1], &in2[0], 255U * sizeof(double));
  emxInit_real_T(&b_in1, 1);
  if (in3->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] =
        (in1_data[i * stride_0_0] * b_dv[in3_data[i * stride_1_0]] + 2048.0) /
        4096.0;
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

static void binary_expand_op_20(emxArray_boolean_T *in1,
                                const emxArray_real_T *in2,
                                const unsigned char in3[6], int in4,
                                const unsigned char in5[6],
                                const emxArray_real_T *in6,
                                const emxArray_uint8_T *in7)
{
  emxArray_boolean_T *b_in1;
  const double *in2_data;
  const double *in6_data;
  int b_in3;
  int b_in5;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  int stride_2_0;
  int stride_4_0;
  const unsigned char *in7_data;
  bool *b_in1_data;
  bool *in1_data;
  in7_data = in7->data;
  in6_data = in6->data;
  in2_data = in2->data;
  in1_data = in1->data;
  b_in3 = in3[in4];
  b_in5 = in5[in4];
  emxInit_boolean_T(&b_in1, 1);
  if (in7->size[0] == 1) {
    if (in6->size[0] == 1) {
      loop_ub = in2->size[0];
    } else {
      loop_ub = in6->size[0];
    }
  } else {
    loop_ub = in7->size[0];
  }
  if (loop_ub == 1) {
    loop_ub = in1->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_2_0 = (in6->size[0] != 1);
  stride_4_0 = (in7->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    double b_in1_tmp;
    double in1_tmp;
    in1_tmp = in2_data[i * stride_1_0];
    b_in1_tmp = in6_data[i * stride_2_0];
    b_in1_data[i] =
        (in1_data[i * stride_0_0] ||
         ((in1_tmp >= b_in3) && (in1_tmp <= b_in5) && (b_in1_tmp >= 100.0) &&
          (b_in1_tmp <= 255.0) && (in7_data[i * stride_4_0] >= 60)));
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }
  emxFree_boolean_T(&b_in1);
}

static void binary_expand_op_3(emxArray_boolean_T *in1,
                               const emxArray_uint8_T *in2,
                               const emxArray_uint8_T *in3)
{
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  const unsigned char *in2_data;
  const unsigned char *in3_data;
  bool *in1_data;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in3->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = (in2_data[i * stride_0_0] == in3_data[i * stride_1_0]);
  }
}

static void binary_expand_op_35(emxArray_boolean_T *in1,
                                const emxArray_real32_T *in2, int in3, int in4,
                                int in5)
{
  const float *in2_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  bool *in1_data;
  in2_data = in2->data;
  loop_ub = in2->size[0];
  stride_0_1 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_1);
  if (in5 == 0) {
    b_loop_ub = (in4 - in3) + 13;
  } else {
    b_loop_ub = in5 + 1;
  }
  stride_0_1 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_1);
  in1_data = in1->data;
  stride_0_1 = ((in4 - in3) + 13 != 1);
  stride_1_1 = (in5 != 0);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          (in2_data[i1 + in2->size[0] * (in3 + i * stride_0_1)] -
               in2_data[i1 + in2->size[0] * (i * stride_1_1)] >
           0.0F);
    }
  }
}

static void binary_expand_op_36(emxArray_boolean_T *in1,
                                const emxArray_real32_T *in2, int in3, int in4,
                                int in5)
{
  const float *in2_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  bool *in1_data;
  in2_data = in2->data;
  loop_ub = in2->size[0];
  stride_0_1 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_1);
  if (in5 == 0) {
    b_loop_ub = (in4 - in3) + 13;
  } else {
    b_loop_ub = in5 + 1;
  }
  stride_0_1 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_1);
  in1_data = in1->data;
  stride_0_1 = ((in4 - in3) + 13 != 1);
  stride_1_1 = (in5 != 0);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          (in2_data[i1 + in2->size[0] * (in3 + i * stride_0_1)] -
               in2_data[i1 + in2->size[0] * (i * stride_1_1)] ==
           13.0F);
    }
  }
}

static void binary_expand_op_5(emxArray_real_T *in1,
                               const emxArray_uint8_T *in2,
                               const emxArray_uint8_T *in3,
                               const emxArray_uint8_T *in4)
{
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  const unsigned char *in2_data;
  const unsigned char *in3_data;
  const unsigned char *in4_data;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in4->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in4->size[0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in4->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    int i1;
    i1 = i * stride_0_0;
    in1_data[i] =
        (in2_data[i1] - in3_data[i1]) + (in4_data[i * stride_1_0] << 2);
  }
}

static void binary_expand_op_6(emxArray_boolean_T *in1, const int in2[2],
                               const emxArray_real_T *in3,
                               const emxArray_uint8_T *in4)
{
  const double *in3_data;
  int i;
  int loop_ub;
  int stride_1_0;
  const unsigned char *in4_data;
  bool *in1_data;
  in4_data = in4->data;
  in3_data = in3->data;
  if (in3->size[0] == 1) {
    loop_ub = in2[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_1_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_1_0);
  in1_data = in1->data;
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    double d;
    int i1;
    i1 = i * stride_1_0;
    d = in3_data[i1];
    in1_data[i] = ((d >= 70.0) && (d <= 255.0) && (in4_data[i1] >= 40));
  }
}

static void binary_expand_op_8(emxArray_boolean_T *in1,
                               const emxArray_real32_T *in2, int in3, int in4,
                               int in5)
{
  const float *in2_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  bool *in1_data;
  in2_data = in2->data;
  if (in5 == 0) {
    loop_ub = (in4 - in3) + 13;
  } else {
    loop_ub = in5 + 1;
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_0);
  b_loop_ub = in2->size[1];
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = ((in4 - in3) + 13 != 1);
  stride_1_0 = (in5 != 0);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          (in2_data[(in3 + i1 * stride_0_0) + in2->size[0] * i] -
               in2_data[i1 * stride_1_0 + in2->size[0] * i] >
           0.0F);
    }
  }
}

static void binary_expand_op_9(emxArray_boolean_T *in1,
                               const emxArray_real32_T *in2, int in3, int in4,
                               int in5)
{
  const float *in2_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  bool *in1_data;
  in2_data = in2->data;
  if (in5 == 0) {
    loop_ub = (in4 - in3) + 13;
  } else {
    loop_ub = in5 + 1;
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_0);
  b_loop_ub = in2->size[1];
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = ((in4 - in3) + 13 != 1);
  stride_1_0 = (in5 != 0);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          (in2_data[(in3 + i1 * stride_0_0) + in2->size[0] * i] -
               in2_data[i1 * stride_1_0 + in2->size[0] * i] ==
           13.0F);
    }
  }
}

static void minus(emxArray_uint8_T *in1, const emxArray_uint8_T *in2)
{
  emxArray_uint8_T *b_in2;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  const unsigned char *in2_data;
  unsigned char *b_in2_data;
  unsigned char *in1_data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_uint8_T(&b_in2, 2);
  if (in1->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in1->size[0];
  }
  stride_0_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  if (in1->size[1] == 1) {
    b_loop_ub = in2->size[1];
  } else {
    b_loop_ub = in1->size[1];
  }
  b_in2->size[1] = b_loop_ub;
  emxEnsureCapacity_uint8_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_0 = (in1->size[0] != 1);
  stride_1_1 = (in1->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      unsigned int q0;
      unsigned int qY;
      q0 = in2_data[i1 * stride_0_0 + in2->size[0] * (i * stride_0_1)];
      qY = q0 - in1_data[i1 * stride_1_0 + in1->size[0] * (i * stride_1_1)];
      if (qY > q0) {
        qY = 0U;
      }
      b_in2_data[i1 + b_in2->size[0] * i] = (unsigned char)qY;
    }
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_uint8_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in2_data[i1 + b_in2->size[0] * i];
    }
  }
  emxFree_uint8_T(&b_in2);
}

static void ocv_caja_filas(const emxArray_boolean_T *m, emxArray_boolean_T *out)
{
  emxArray_boolean_T *P;
  emxArray_real32_T *b_result;
  emxArray_real32_T *r;
  float *r1;
  float *result_data;
  int b_loop_ub;
  int i;
  int i1;
  int input_sizes_idx_0;
  int loop_ub;
  int result;
  short sizes_idx_0;
  signed char b_input_sizes_idx_0;
  const bool *m_data;
  bool empty_non_axis_sizes;
  bool *P_data;
  m_data = m->data;
  /*  Ventana vertical de largo k (ancla floor(k/2)), con sumas acumuladas. */
  emxInit_boolean_T(&P, 2);
  input_sizes_idx_0 = P->size[0] * P->size[1];
  P->size[0] = m->size[0] + 12;
  loop_ub = m->size[1];
  P->size[1] = m->size[1];
  emxEnsureCapacity_boolean_T(P, input_sizes_idx_0);
  P_data = P->data;
  b_loop_ub = (m->size[0] + 12) * m->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    P_data[i] = false;
  }
  if (m->size[0] + 6 < 7) {
    result = -6;
    input_sizes_idx_0 = -6;
  } else {
    result = 0;
    input_sizes_idx_0 = m->size[0];
  }
  input_sizes_idx_0 -= result;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
      P_data[((result + i1) + P->size[0] * i) + 6] =
          m_data[i1 + input_sizes_idx_0 * i];
    }
  }
  emxInit_real32_T(&r, 2);
  input_sizes_idx_0 = r->size[0] * r->size[1];
  r->size[0] = m->size[0] + 12;
  r->size[1] = m->size[1];
  emxEnsureCapacity_real32_T(r, input_sizes_idx_0);
  r1 = r->data;
  for (i = 0; i < b_loop_ub; i++) {
    r1[i] = P_data[i];
  }
  emxFree_boolean_T(&P);
  useConstantDim(r, 1);
  r1 = r->data;
  emxInit_real32_T(&b_result, 2);
  if (m->size[1] != 0) {
    result = m->size[1];
  } else if (r->size[1] != 0) {
    result = r->size[1];
  } else {
    result = 0;
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || (m->size[1] != 0)) {
    b_input_sizes_idx_0 = 1;
  } else {
    b_input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || (r->size[1] != 0)) {
    sizes_idx_0 = (short)r->size[0];
  } else {
    sizes_idx_0 = 0;
  }
  input_sizes_idx_0 = b_result->size[0] * b_result->size[1];
  b_result->size[0] = b_input_sizes_idx_0 + sizes_idx_0;
  b_result->size[1] = result;
  emxEnsureCapacity_real32_T(b_result, input_sizes_idx_0);
  result_data = b_result->data;
  for (i1 = 0; i1 < result; i1++) {
    input_sizes_idx_0 = b_input_sizes_idx_0;
    for (i = 0; i < input_sizes_idx_0; i++) {
      result_data[b_result->size[0] * i1] = 0.0F;
    }
    input_sizes_idx_0 = sizes_idx_0;
    for (i = 0; i < input_sizes_idx_0; i++) {
      result_data[(i + b_input_sizes_idx_0) + b_result->size[0] * i1] =
          r1[i + sizes_idx_0 * i1];
    }
  }
  emxFree_real32_T(&r);
  if (m->size[0] + 13 < 14) {
    loop_ub = 0;
    input_sizes_idx_0 = -1;
  } else {
    loop_ub = 13;
    input_sizes_idx_0 = m->size[0] + 12;
  }
  /*  pixeles encendidos en la ventana */
  b_loop_ub = input_sizes_idx_0 - loop_ub;
  if (b_loop_ub + 1 == m->size[0]) {
    input_sizes_idx_0 = out->size[0] * out->size[1];
    out->size[0] = b_loop_ub + 1;
    result = b_result->size[1];
    out->size[1] = b_result->size[1];
    emxEnsureCapacity_boolean_T(out, input_sizes_idx_0);
    P_data = out->data;
    for (i = 0; i < result; i++) {
      for (i1 = 0; i1 <= b_loop_ub; i1++) {
        P_data[i1 + out->size[0] * i] =
            (result_data[(loop_ub + i1) + b_result->size[0] * i] -
                 result_data[i1 + b_result->size[0] * i] >
             0.0F);
      }
    }
  } else {
    binary_expand_op_8(out, b_result, loop_ub, input_sizes_idx_0 - 12,
                       m->size[0] - 1);
  }
  emxFree_real32_T(&b_result);
}

static void ocv_primer_pixel(const emxArray_real_T *L, double n,
                             emxArray_real_T *xs, emxArray_real_T *ys,
                             emxArray_real_T *cuenta)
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

void b_ocv_en_rango(const unsigned char rgb[8227008], bool m[2742336])
{
  static unsigned char d[2742336];
  static unsigned char v[2742336];
  static bool b_bv[2742336];
  emxArray_boolean_T *r2;
  emxArray_boolean_T *r4;
  emxArray_boolean_T *r5;
  emxArray_boolean_T *r6;
  emxArray_int32_T *idx;
  emxArray_int32_T *r;
  emxArray_real_T *h;
  emxArray_real_T *s;
  emxArray_uint8_T *bi;
  emxArray_uint8_T *di;
  emxArray_uint8_T *gi;
  emxArray_uint8_T *ri;
  emxArray_uint8_T *vi;
  double x[255];
  double *h_data;
  double *s_data;
  int iv[256];
  int iv1[2];
  int b_partialTrueCount;
  int b_trueCount;
  int c_partialTrueCount;
  int c_trueCount;
  int end;
  int k;
  int loop_ub;
  int partialTrueCount;
  int trueCount;
  int *idx_data;
  int *r1;
  unsigned char *bi_data;
  unsigned char *di_data;
  unsigned char *gi_data;
  unsigned char *ri_data;
  unsigned char *vi_data;
  bool *r3;
  /*  Igual que  cv2.inRange(cvtColor(img, RGB2HSV), bajo1, alto1) | ... |
   * (bajoN, altoN), */
  /*  pero mas rapido. Mismas tablas enteras que ocv.hsv(resultado identico bit
   * a bit). */
  /*  bajos, altos: N x 3 (H 0-179, S y V 0-255). */
  /*  1. Descarte barato en enteros sobre toda la imagen (deja pasar de mas,
   * nunca de menos): */
  /*     - brillo V dentro del rango; */
  /*     - saturacion aproximada: S >= Smin exige 255*d >= (Smin - 1)*v (el
   * redondeo de la tabla */
  /*       de OpenCV mueve S menos de 0.53); */
  /*     - canal maximo compatible con el rango de tono: R max -> H en [0,30] o
   * [150,179], */
  /*       G max -> [30,90], B max -> [90,150] (con 1 de holgura). Asi las
   * casillas negras */
  /*       azuladas (B max) ni se miran al buscar naranja, y al buscar verde
   * solo pasa G max. */
  /*  2. S y H exactos (como antes) solo en los que pasaron. */
  /*  uint8, nunca negativo */
  /*  el rango de tono toca el sector de R max */
  for (k = 0; k < 2742336; k++) {
    unsigned int qY;
    unsigned char b_u1;
    unsigned char u0;
    unsigned char u1;
    unsigned char y;
    u1 = rgb[k + 2742336];
    b_u1 = rgb[k + 5484672];
    u0 = rgb[k];
    if (u0 >= u1) {
      y = u0;
    } else {
      y = u1;
    }
    if (y < b_u1) {
      y = b_u1;
    }
    v[k] = y;
    if (u0 > u1) {
      u0 = u1;
    }
    if (u0 > b_u1) {
      u0 = b_u1;
    }
    qY = (unsigned int)y - u0;
    if (qY > y) {
      qY = 0U;
    }
    d[k] = (unsigned char)qY;
    m[k] = false;
    b_bv[k] =
        (((u1 == y) || (b_u1 == y)) && (y >= 40) && ((int)qY * 255 >= 69 * y));
  }
  emxInit_int32_T(&r, 1);
  d_findHelper(b_bv, r);
  r1 = r->data;
  emxInit_uint8_T(&vi, 1);
  loop_ub = r->size[0];
  partialTrueCount = vi->size[0];
  vi->size[0] = r->size[0];
  emxEnsureCapacity_uint8_T(vi, partialTrueCount);
  vi_data = vi->data;
  emxInit_uint8_T(&di, 1);
  partialTrueCount = di->size[0];
  di->size[0] = r->size[0];
  emxEnsureCapacity_uint8_T(di, partialTrueCount);
  di_data = di->data;
  for (k = 0; k < loop_ub; k++) {
    vi_data[k] = v[r1[k] - 1];
    di_data[k] = d[r1[k] - 1];
  }
  iv[0] = 0;
  for (k = 0; k < 255; k++) {
    iv[k + 1] = (int)floor(dv[k] + 0.5);
  }
  emxInit_real_T(&s, 1);
  partialTrueCount = s->size[0];
  s->size[0] = r->size[0];
  emxEnsureCapacity_real_T(s, partialTrueCount);
  s_data = s->data;
  for (k = 0; k < loop_ub; k++) {
    s_data[k] = ((double)(di_data[k] * iv[vi_data[k]]) + 2048.0) / 4096.0;
  }
  b_floor(s);
  s_data = s->data;
  iv1[0] = r->size[0];
  emxInit_boolean_T(&r2, 1);
  if (r->size[0] == s->size[0]) {
    partialTrueCount = r2->size[0];
    r2->size[0] = r->size[0];
    emxEnsureCapacity_boolean_T(r2, partialTrueCount);
    r3 = r2->data;
    for (k = 0; k < loop_ub; k++) {
      r3[k] =
          ((s_data[k] >= 70.0) && (s_data[k] <= 255.0) && (vi_data[k] >= 40));
    }
  } else {
    binary_expand_op_6(r2, iv1, s, vi);
    r3 = r2->data;
  }
  end = r2->size[0];
  loop_ub = 0;
  for (k = 0; k < end; k++) {
    if (r3[k]) {
      loop_ub++;
    }
  }
  emxInit_int32_T(&idx, 1);
  partialTrueCount = idx->size[0];
  idx->size[0] = loop_ub;
  emxEnsureCapacity_int32_T(idx, partialTrueCount);
  idx_data = idx->data;
  partialTrueCount = 0;
  trueCount = 0;
  b_partialTrueCount = 0;
  b_trueCount = 0;
  c_partialTrueCount = 0;
  c_trueCount = 0;
  loop_ub = 0;
  for (k = 0; k < end; k++) {
    if (r3[k]) {
      idx_data[partialTrueCount] = r1[k];
      partialTrueCount++;
      trueCount++;
      vi_data[b_partialTrueCount] = vi_data[k];
      b_partialTrueCount++;
      b_trueCount++;
      di_data[c_partialTrueCount] = di_data[k];
      c_partialTrueCount++;
      c_trueCount++;
      s_data[loop_ub] = s_data[k];
      loop_ub++;
    }
  }
  emxFree_boolean_T(&r2);
  partialTrueCount = vi->size[0];
  vi->size[0] = trueCount;
  emxEnsureCapacity_uint8_T(vi, partialTrueCount);
  vi_data = vi->data;
  partialTrueCount = di->size[0];
  di->size[0] = b_trueCount;
  emxEnsureCapacity_uint8_T(di, partialTrueCount);
  di_data = di->data;
  partialTrueCount = s->size[0];
  s->size[0] = c_trueCount;
  emxEnsureCapacity_real_T(s, partialTrueCount);
  s_data = s->data;
  emxInit_uint8_T(&ri, 1);
  end = idx->size[0];
  loop_ub = ri->size[0];
  ri->size[0] = idx->size[0];
  emxEnsureCapacity_uint8_T(ri, loop_ub);
  ri_data = ri->data;
  emxInit_uint8_T(&gi, 1);
  loop_ub = gi->size[0];
  gi->size[0] = idx->size[0];
  emxEnsureCapacity_uint8_T(gi, loop_ub);
  gi_data = gi->data;
  emxInit_uint8_T(&bi, 1);
  loop_ub = bi->size[0];
  bi->size[0] = idx->size[0];
  emxEnsureCapacity_uint8_T(bi, loop_ub);
  bi_data = bi->data;
  for (k = 0; k < end; k++) {
    ri_data[k] = rgb[idx_data[k] - 1];
    gi_data[k] = rgb[idx_data[k] + 2742335];
    bi_data[k] = rgb[idx_data[k] + 5484671];
  }
  emxInit_real_T(&h, 1);
  if (ri->size[0] == b_trueCount) {
    partialTrueCount = h->size[0];
    h->size[0] = idx->size[0];
    emxEnsureCapacity_real_T(h, partialTrueCount);
    h_data = h->data;
    for (k = 0; k < end; k++) {
      h_data[k] = (ri_data[k] - gi_data[k]) + (di_data[k] << 2);
    }
  } else {
    binary_expand_op_5(h, ri, gi, di);
    h_data = h->data;
  }
  emxInit_boolean_T(&r4, 1);
  if (trueCount == gi->size[0]) {
    partialTrueCount = r4->size[0];
    r4->size[0] = trueCount;
    emxEnsureCapacity_boolean_T(r4, partialTrueCount);
    r3 = r4->data;
    for (k = 0; k < trueCount; k++) {
      r3[k] = (vi_data[k] == gi_data[k]);
    }
  } else {
    binary_expand_op_3(r4, vi, gi);
    r3 = r4->data;
  }
  partialTrueCount = r4->size[0];
  for (k = 0; k < partialTrueCount; k++) {
    if (r3[k]) {
      h_data[k] = (bi_data[k] - ri_data[k]) + (di_data[k] << 1);
    }
  }
  emxFree_boolean_T(&r4);
  emxInit_boolean_T(&r5, 1);
  if (vi->size[0] == ri->size[0]) {
    partialTrueCount = vi->size[0];
    loop_ub = r5->size[0];
    r5->size[0] = vi->size[0];
    emxEnsureCapacity_boolean_T(r5, loop_ub);
    r3 = r5->data;
    for (k = 0; k < partialTrueCount; k++) {
      r3[k] = (vi_data[k] == ri_data[k]);
    }
  } else {
    binary_expand_op_3(r5, vi, ri);
    r3 = r5->data;
  }
  emxFree_uint8_T(&ri);
  loop_ub = r5->size[0];
  for (k = 0; k < loop_ub; k++) {
    if (r3[k]) {
      h_data[k] = gi_data[k] - bi_data[k];
    }
  }
  emxFree_boolean_T(&r5);
  emxFree_uint8_T(&bi);
  emxFree_uint8_T(&gi);
  for (k = 0; k < 255; k++) {
    x[k] = floor(dv1[k] + 0.5);
  }
  if (h->size[0] == di->size[0]) {
    iv[0] = 0;
    for (k = 0; k < 255; k++) {
      iv[k + 1] = (int)x[k];
    }
    loop_ub = h->size[0];
    for (k = 0; k < loop_ub; k++) {
      h_data[k] = (h_data[k] * (double)iv[di_data[k]] + 2048.0) / 4096.0;
    }
  } else {
    binary_expand_op_2(h, x, di);
  }
  emxFree_uint8_T(&di);
  b_floor(h);
  h_data = h->data;
  loop_ub = h->size[0];
  for (k = 0; k < loop_ub; k++) {
    if (h_data[k] < 0.0) {
      h_data[k] += 180.0;
    }
  }
  iv1[0] = idx->size[0];
  if (h->size[0] == 1) {
    loop_ub = c_trueCount;
  } else {
    loop_ub = h->size[0];
  }
  if (loop_ub == 1) {
    partialTrueCount = c_trueCount;
  } else {
    partialTrueCount = loop_ub;
  }
  if (partialTrueCount == 1) {
    c_partialTrueCount = vi->size[0];
  } else {
    c_partialTrueCount = partialTrueCount;
  }
  emxInit_boolean_T(&r6, 1);
  if (c_partialTrueCount == 1) {
    b_partialTrueCount = vi->size[0];
  } else {
    b_partialTrueCount = c_partialTrueCount;
  }
  if ((h->size[0] == c_trueCount) && (loop_ub == c_trueCount) &&
      (partialTrueCount == vi->size[0]) &&
      (c_partialTrueCount == vi->size[0]) &&
      (idx->size[0] == b_partialTrueCount)) {
    partialTrueCount = r6->size[0];
    r6->size[0] = idx->size[0];
    emxEnsureCapacity_boolean_T(r6, partialTrueCount);
    r3 = r6->data;
    for (k = 0; k < end; k++) {
      r3[k] =
          ((h_data[k] >= 35.0) && (h_data[k] <= 89.0) && (s_data[k] >= 70.0) &&
           (s_data[k] <= 255.0) && (vi_data[k] >= 40));
    }
  } else {
    binary_expand_op_1(r6, iv1, h, s, vi);
    r3 = r6->data;
  }
  emxFree_real_T(&h);
  emxFree_real_T(&s);
  emxFree_uint8_T(&vi);
  c_partialTrueCount = r6->size[0];
  loop_ub = 0;
  for (k = 0; k < c_partialTrueCount; k++) {
    if (r3[k]) {
      loop_ub++;
    }
  }
  partialTrueCount = r->size[0];
  r->size[0] = loop_ub;
  emxEnsureCapacity_int32_T(r, partialTrueCount);
  r1 = r->data;
  partialTrueCount = 0;
  for (k = 0; k < c_partialTrueCount; k++) {
    if (r3[k]) {
      r1[partialTrueCount] = idx_data[k];
      partialTrueCount++;
    }
  }
  emxFree_boolean_T(&r6);
  emxFree_int32_T(&idx);
  partialTrueCount = r->size[0];
  for (k = 0; k < partialTrueCount; k++) {
    m[r1[k] - 1] = true;
  }
  emxFree_int32_T(&r);
}

void b_ocv_morf(emxArray_boolean_T *m)
{
  emxArray_boolean_T *P;
  emxArray_boolean_T *b_m;
  emxArray_real32_T *c;
  emxArray_real32_T *x;
  float *c_data;
  float *x_data;
  int P_idx_0;
  int P_idx_1;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int result;
  short sizes_idx_1;
  signed char input_sizes_idx_1;
  bool empty_non_axis_sizes;
  bool *P_data;
  bool *m_data;
  /*  Dilatacion (erosionar = false) o erosion (true) binaria, como cv2.dilate /
   * cv2.erode */
  /*  (ancla al centro). Fuera de la imagen: 0 al dilatar, 1 al erosionar (igual
   * que OpenCV). */
  /*  Elemento rectangular lleno: por filas y columnas con sumas acumuladas (4
   * pasadas). */
  emxInit_boolean_T(&b_m, 2);
  b_ocv_caja_filas(m, b_m);
  m_data = b_m->data;
  /*  Ventana horizontal de largo k (ancla floor(k/2)), con sumas acumuladas. */
  loop_ub = b_m->size[0];
  emxInit_boolean_T(&P, 2);
  P_idx_1 = P->size[0] * P->size[1];
  P->size[0] = b_m->size[0];
  P->size[1] = b_m->size[1] + 12;
  emxEnsureCapacity_boolean_T(P, P_idx_1);
  P_data = P->data;
  b_loop_ub = b_m->size[0] * (b_m->size[1] + 12);
  for (i = 0; i < b_loop_ub; i++) {
    P_data[i] = true;
  }
  if (b_m->size[1] + 6 < 7) {
    result = -6;
    P_idx_1 = -6;
  } else {
    result = 0;
    P_idx_1 = b_m->size[1];
  }
  P_idx_0 = b_m->size[0];
  P_idx_1 -= result;
  for (i = 0; i < P_idx_1; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      P_data[i1 + P->size[0] * ((result + i) + 6)] = m_data[i1 + P_idx_0 * i];
    }
  }
  emxInit_real32_T(&x, 2);
  P_idx_1 = x->size[0] * x->size[1];
  x->size[0] = b_m->size[0];
  x->size[1] = b_m->size[1] + 12;
  emxEnsureCapacity_real32_T(x, P_idx_1);
  x_data = x->data;
  for (i = 0; i < b_loop_ub; i++) {
    x_data[i] = P_data[i];
  }
  emxFree_boolean_T(&P);
  useConstantDim(x, 2);
  x_data = x->data;
  if (b_m->size[0] != 0) {
    result = b_m->size[0];
  } else if (x->size[0] != 0) {
    result = x->size[0];
  } else {
    result = 0;
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || (b_m->size[0] != 0)) {
    input_sizes_idx_1 = 1;
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (x->size[0] != 0)) {
    sizes_idx_1 = (short)x->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  emxInit_real32_T(&c, 2);
  P_idx_1 = c->size[0] * c->size[1];
  c->size[0] = result;
  c->size[1] = input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real32_T(c, P_idx_1);
  c_data = c->data;
  P_idx_1 = input_sizes_idx_1;
  for (i = 0; i < P_idx_1; i++) {
    for (i1 = 0; i1 < result; i1++) {
      c_data[i1] = 0.0F;
    }
  }
  P_idx_1 = sizes_idx_1;
  for (i = 0; i < P_idx_1; i++) {
    for (i1 = 0; i1 < result; i1++) {
      c_data[i1 + c->size[0] * (i + input_sizes_idx_1)] =
          x_data[i1 + result * i];
    }
  }
  emxFree_real32_T(&x);
  if (b_m->size[1] + 13 < 14) {
    P_idx_0 = 0;
    P_idx_1 = -1;
  } else {
    P_idx_0 = 13;
    P_idx_1 = b_m->size[1] + 12;
  }
  loop_ub = P_idx_1 - P_idx_0;
  if (loop_ub + 1 == b_m->size[1]) {
    result = c->size[0];
    P_idx_1 = m->size[0] * m->size[1];
    m->size[0] = c->size[0];
    m->size[1] = loop_ub + 1;
    emxEnsureCapacity_boolean_T(m, P_idx_1);
    m_data = m->data;
    for (i = 0; i <= loop_ub; i++) {
      for (i1 = 0; i1 < result; i1++) {
        m_data[i1 + m->size[0] * i] = (c_data[i1 + c->size[0] * (P_idx_0 + i)] -
                                           c_data[i1 + c->size[0] * i] ==
                                       13.0F);
      }
    }
  } else {
    binary_expand_op_36(m, c, P_idx_0, P_idx_1 - 12, b_m->size[1] - 1);
  }
  emxFree_real32_T(&c);
  emxFree_boolean_T(&b_m);
}

void b_ocv_trazar_contorno(const emxArray_boolean_T *m, double x0, double b_y0,
                           emxArray_real_T *P)
{
  static const signed char iv[8] = {1, 1, 0, -1, -1, -1, 0, 1};
  static const signed char iv1[8] = {0, -1, -1, -1, 0, 1, 1, 1};
  emxArray_real_T *b_P;
  double b_y1;
  double s;
  double x1;
  double *P_data;
  double *b_P_data;
  unsigned int cap;
  int i;
  int i2;
  int loop_ub;
  unsigned int n;
  const bool *m_data;
  bool b;
  m_data = m->data;
  /*  Sigue un borde como cv2.findContours (icvFetchContour,
   * imgproc/src/contours.cpp): */
  /*  mismo punto inicial, mismo sentido y mismos puntos. */
  /*  m: mascara logica CON un pixel de ceros alrededor. (x0, y0): pixel inicial
   * en m (desde 1): */
  /*    borde externo -> primer pixel de la figura en orden de lectura; */
  /*    borde de hueco -> el pixel de la figura justo a la izquierda del primer
   * pixel del hueco. */
  /*  simple = true: solo los puntos donde cambia la direccion
   * (CHAIN_APPROX_SIMPLE). */
  /*  P: puntos [x y] en coordenadas de la imagen original de OpenCV (desde 0).
   */
  /*  codigos de cadena 0..7 (icvCodeDeltas) */
  cap = 1024U;
  loop_ub = P->size[0] * P->size[1];
  P->size[0] = 1024;
  P->size[1] = 2;
  emxEnsureCapacity_real_T(P, loop_ub);
  P_data = P->data;
  for (i = 0; i < 2048; i++) {
    P_data[i] = 0.0;
  }
  n = 0U;
  s = 4.0;
  do {
    s = b_mod(s - 1.0);
    x1 = x0 + (double)iv[(int)(s + 1.0) - 1];
    b_y1 = b_y0 + (double)iv1[(int)(s + 1.0) - 1];
    b = m_data[((int)b_y1 + 802 * ((int)x1 - 1)) - 1];
  } while (!(b || (s == 4.0)));
  emxInit_real_T(&b_P, 2);
  if ((s == 4.0) && !b) {
    /*  un solo pixel */
    loop_ub = P->size[0] * P->size[1];
    P->size[0] = 1;
    P->size[1] = 2;
    emxEnsureCapacity_real_T(P, loop_ub);
    P_data = P->data;
    P_data[0] = x0 - 2.0;
    P_data[1] = b_y0 - 2.0;
  } else {
    double px;
    double py;
    double x3;
    double y3;
    x3 = x0;
    y3 = b_y0;
    px = x0;
    py = b_y0;
    double x4;
    double y4;
    int exitg1;
    bool exitg2;
    do {
      exitg1 = 0;
      x4 = x3;
      y4 = y3;
      exitg2 = false;
      while (!exitg2 && (s < 15.0)) {
        s++;
        y4 = b_mod(s);
        x4 = x3 + (double)iv[(int)(y4 + 1.0) - 1];
        y4 = y3 + (double)iv1[(int)(y4 + 1.0) - 1];
        if (m_data[((int)y4 + 802 * ((int)x4 - 1)) - 1]) {
          exitg2 = true;
        }
      }
      s = b_mod(s);
      if (n == cap) {
        int i1;
        i1 = P->size[0] + (int)cap;
        loop_ub = b_P->size[0] * b_P->size[1];
        b_P->size[0] = i1;
        b_P->size[1] = 2;
        emxEnsureCapacity_real_T(b_P, loop_ub);
        b_P_data = b_P->data;
        loop_ub = P->size[0];
        for (i = 0; i < 2; i++) {
          for (i2 = 0; i2 < loop_ub; i2++) {
            b_P_data[i2 + b_P->size[0] * i] = P_data[i2 + P->size[0] * i];
          }
        }
        loop_ub = (int)cap;
        for (i = 0; i < 2; i++) {
          for (i2 = 0; i2 < loop_ub; i2++) {
            b_P_data[(i2 + P->size[0]) + b_P->size[0] * i] = 0.0;
          }
        }
        loop_ub = P->size[0] * P->size[1];
        P->size[0] = i1;
        P->size[1] = 2;
        emxEnsureCapacity_real_T(P, loop_ub);
        P_data = P->data;
        loop_ub = b_P->size[0] << 1;
        for (i = 0; i < loop_ub; i++) {
          P_data[i] = b_P_data[i];
        }
        cap <<= 1;
      }
      n++;
      P_data[(int)n - 1] = px - 2.0;
      P_data[((int)n + P->size[0]) - 1] = py - 2.0;
      px += (double)iv[(int)(s + 1.0) - 1];
      py += (double)iv1[(int)(s + 1.0) - 1];
      if ((x4 == x0) && (y4 == b_y0) && (x3 == x1) && (y3 == b_y1)) {
        exitg1 = 1;
      } else {
        x3 = x4;
        y3 = y4;
        s = b_mod(s + 4.0);
      }
    } while (exitg1 == 0);
    loop_ub = (int)n;
    for (i = 0; i < 2; i++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        P_data[i2 + (int)n * i] = P_data[i2 + P->size[0] * i];
      }
    }
    loop_ub = P->size[0] * P->size[1];
    P->size[0] = (int)n;
    P->size[1] = 2;
    emxEnsureCapacity_real_T(P, loop_ub);
  }
  emxFree_real_T(&b_P);
}

double binary_expand_op_32(const emxArray_real_T *in1,
                           const emxArray_real_T *in2,
                           const emxArray_real_T *in3, double in4)
{
  emxArray_real_T *b_in1;
  const double *in1_data;
  const double *in2_data;
  const double *in3_data;
  double out1;
  double *b_in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  int stride_2_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in3->size[0] == 1) {
    if (in2->size[0] == 1) {
      loop_ub = in1->size[0];
    } else {
      loop_ub = in2->size[0];
    }
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_2_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] =
        (in1_data[i * stride_0_0 + in1->size[0]] + in2_data[i * stride_1_0]) *
        in3_data[i * stride_2_0];
  }
  out1 = b_sum(b_in1) / (6.0 * in4);
  emxFree_real_T(&b_in1);
  return out1;
}

double binary_expand_op_33(const emxArray_real_T *in1,
                           const emxArray_real_T *in2,
                           const emxArray_real_T *in3, double in4)
{
  emxArray_real_T *b_in1;
  const double *in1_data;
  const double *in2_data;
  const double *in3_data;
  double out1;
  double *b_in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  int stride_2_0;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in3->size[0] == 1) {
    if (in2->size[0] == 1) {
      loop_ub = in1->size[0];
    } else {
      loop_ub = in2->size[0];
    }
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_2_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = (in1_data[i * stride_0_0] + in2_data[i * stride_1_0]) *
                    in3_data[i * stride_2_0];
  }
  out1 = b_sum(b_in1) / (6.0 * in4);
  emxFree_real_T(&b_in1);
  return out1;
}

void binary_expand_op_34(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3, const emxArray_real_T *in4)
{
  const double *in2_data;
  const double *in3_data;
  const double *in4_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  int stride_2_0;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in2->size[0] == 1) {
    loop_ub = in4->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  if (loop_ub == 1) {
    if (in3->size[0] == 1) {
      loop_ub = in2->size[0];
    } else {
      loop_ub = in3->size[0];
    }
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  stride_2_0 = (in4->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    int i1;
    i1 = i * stride_0_0;
    in1_data[i] = in2_data[i1] * in3_data[i * stride_1_0] -
                  in4_data[i * stride_2_0] * in2_data[i1 + in2->size[0]];
  }
}

void c_ocv_caja_filas(const bool m[2742336], bool erosionar, bool out[2742336])
{
  static float c[2771040];
  static float fv[2768832];
  static float n[2742336];
  static bool P[2768832];
  int i;
  int i1;
  /*  Ventana vertical de largo k (ancla floor(k/2)), con sumas acumuladas. */
  memset(&P[0], 0, 2768832U * sizeof(bool));
  if (erosionar) {
    for (i = 0; i < 2768832; i++) {
      P[i] = true;
    }
  }
  for (i = 0; i < 2208; i++) {
    memcpy(&P[i * 1254 + 6], &m[i * 1242], 1242U * sizeof(bool));
  }
  for (i = 0; i < 2768832; i++) {
    fv[i] = P[i];
  }
  b_useConstantDim(fv);
  for (i = 0; i < 2208; i++) {
    c[1255 * i] = 0.0F;
    memcpy(&c[i * 1255 + 1], &fv[i * 1254], 1254U * sizeof(float));
    for (i1 = 0; i1 < 1242; i1++) {
      int n_tmp;
      n_tmp = i1 + 1255 * i;
      n[i1 + 1242 * i] = c[n_tmp + 13] - c[n_tmp];
    }
  }
  /*  pixeles encendidos en la ventana */
  if (erosionar) {
    for (i = 0; i < 2742336; i++) {
      out[i] = (n[i] == 13.0F);
    }
  } else {
    for (i = 0; i < 2742336; i++) {
      out[i] = (n[i] > 0.0F);
    }
  }
}

void c_ocv_en_rango(const emxArray_uint8_T *rgb, emxArray_boolean_T *m)
{
  static const unsigned char altos[6] = {35U,         180U,        MAX_uint8_T,
                                         MAX_uint8_T, MAX_uint8_T, MAX_uint8_T};
  static const unsigned char bajos[6] = {0U, 172U, 100U, 100U, 60U, 60U};
  emxArray_boolean_T *cand;
  emxArray_boolean_T *esB;
  emxArray_boolean_T *esG;
  emxArray_boolean_T *esR;
  emxArray_boolean_T *okS;
  emxArray_boolean_T *r5;
  emxArray_boolean_T *r6;
  emxArray_boolean_T *sec;
  emxArray_int32_T *i;
  emxArray_int32_T *r3;
  emxArray_int32_T *r7;
  emxArray_real_T *b_s;
  emxArray_real_T *r2;
  emxArray_real_T *s;
  emxArray_uint16_T *y;
  emxArray_uint8_T *b;
  emxArray_uint8_T *b_rgb;
  emxArray_uint8_T *bi;
  emxArray_uint8_T *c_rgb;
  emxArray_uint8_T *di;
  emxArray_uint8_T *gi;
  emxArray_uint8_T *maxval;
  emxArray_uint8_T *r;
  emxArray_uint8_T *r1;
  emxArray_uint8_T *ri;
  emxArray_uint8_T *vi;
  double x[255];
  double *b_s_data;
  double *s_data;
  int iv[256];
  int b_k;
  int b_loop_ub;
  int c_loop_ub;
  int d_loop_ub;
  int k;
  int loop_ub;
  int *i_data;
  int *r4;
  int *r8;
  unsigned short *y_data;
  const unsigned char *rgb_data;
  unsigned char u;
  unsigned char *b_data;
  unsigned char *b_rgb_data;
  unsigned char *bi_data;
  unsigned char *di_data;
  unsigned char *ri_data;
  unsigned char *vi_data;
  bool *cand_data;
  bool *esB_data;
  bool *esG_data;
  bool *esR_data;
  bool *sec_data;
  rgb_data = rgb->data;
  /*  Igual que  cv2.inRange(cvtColor(img, RGB2HSV), bajo1, alto1) | ... |
   * (bajoN, altoN), */
  /*  pero mas rapido. Mismas tablas enteras que ocv.hsv(resultado identico bit
   * a bit). */
  /*  bajos, altos: N x 3 (H 0-179, S y V 0-255). */
  /*  1. Descarte barato en enteros sobre toda la imagen (deja pasar de mas,
   * nunca de menos): */
  /*     - brillo V dentro del rango; */
  /*     - saturacion aproximada: S >= Smin exige 255*d >= (Smin - 1)*v (el
   * redondeo de la tabla */
  /*       de OpenCV mueve S menos de 0.53); */
  /*     - canal maximo compatible con el rango de tono: R max -> H en [0,30] o
   * [150,179], */
  /*       G max -> [30,90], B max -> [90,150] (con 1 de holgura). Asi las
   * casillas negras */
  /*       azuladas (B max) ni se miran al buscar naranja, y al buscar verde
   * solo pasa G max. */
  /*  2. S y H exactos (como antes) solo en los que pasaron. */
  emxInit_uint8_T(&b, 2);
  loop_ub = b->size[0] * b->size[1];
  b->size[0] = 800;
  b->size[1] = 800;
  emxEnsureCapacity_uint8_T(b, loop_ub);
  b_data = b->data;
  emxInit_uint8_T(&b_rgb, 2);
  loop_ub = b_rgb->size[0] * b_rgb->size[1];
  b_rgb->size[0] = 800;
  b_rgb->size[1] = 800;
  emxEnsureCapacity_uint8_T(b_rgb, loop_ub);
  b_rgb_data = b_rgb->data;
  emxInit_uint8_T(&c_rgb, 2);
  loop_ub = c_rgb->size[0] * c_rgb->size[1];
  c_rgb->size[0] = 800;
  c_rgb->size[1] = 800;
  emxEnsureCapacity_uint8_T(c_rgb, loop_ub);
  ri_data = c_rgb->data;
  for (k = 0; k < 640000; k++) {
    b_data[k] = rgb_data[k + 1280000];
    b_rgb_data[k] = rgb_data[k];
    ri_data[k] = rgb_data[k + 640000];
  }
  emxInit_uint8_T(&r, 2);
  maximum2(b_rgb, c_rgb, r);
  emxInit_uint8_T(&maxval, 2);
  maximum2(r, b, maxval);
  bi_data = maxval->data;
  loop_ub = b_rgb->size[0] * b_rgb->size[1];
  b_rgb->size[0] = 800;
  b_rgb->size[1] = 800;
  emxEnsureCapacity_uint8_T(b_rgb, loop_ub);
  b_rgb_data = b_rgb->data;
  loop_ub = c_rgb->size[0] * c_rgb->size[1];
  c_rgb->size[0] = 800;
  c_rgb->size[1] = 800;
  emxEnsureCapacity_uint8_T(c_rgb, loop_ub);
  ri_data = c_rgb->data;
  for (k = 0; k < 640000; k++) {
    b_rgb_data[k] = rgb_data[k];
    ri_data[k] = rgb_data[k + 640000];
  }
  minimum2(b_rgb, c_rgb, r);
  emxFree_uint8_T(&c_rgb);
  emxInit_uint8_T(&r1, 2);
  minimum2(r, b, r1);
  ri_data = r1->data;
  emxFree_uint8_T(&r);
  loop_ub = b->size[0] * b->size[1];
  b->size[0] = 800;
  b->size[1] = 800;
  emxEnsureCapacity_uint8_T(b, loop_ub);
  b_data = b->data;
  /*  uint8, nunca negativo */
  emxInit_uint16_T(&y);
  loop_ub = y->size[0] * y->size[1];
  y->size[0] = 800;
  y->size[1] = 800;
  emxEnsureCapacity_uint16_T(y, loop_ub);
  y_data = y->data;
  for (k = 0; k < 640000; k++) {
    unsigned int q0;
    unsigned int qY;
    q0 = bi_data[k];
    qY = q0 - ri_data[k];
    if (qY > q0) {
      qY = 0U;
    }
    b_data[k] = (unsigned char)qY;
    y_data[k] = (unsigned short)(qY * 255U);
  }
  emxFree_uint8_T(&r1);
  emxInit_boolean_T(&esR, 2);
  loop_ub = esR->size[0] * esR->size[1];
  esR->size[0] = 800;
  esR->size[1] = 800;
  emxEnsureCapacity_boolean_T(esR, loop_ub);
  esR_data = esR->data;
  emxInit_boolean_T(&esG, 2);
  loop_ub = esG->size[0] * esG->size[1];
  esG->size[0] = 800;
  esG->size[1] = 800;
  emxEnsureCapacity_boolean_T(esG, loop_ub);
  esG_data = esG->data;
  emxInit_boolean_T(&esB, 2);
  loop_ub = esB->size[0] * esB->size[1];
  esB->size[0] = 800;
  esB->size[1] = 800;
  emxEnsureCapacity_boolean_T(esB, loop_ub);
  esB_data = esB->data;
  for (k = 0; k < 800; k++) {
    for (b_k = 0; b_k < 800; b_k++) {
      u = bi_data[b_k + maxval->size[0] * k];
      loop_ub = b_k + 800 * k;
      esR_data[loop_ub] = (rgb_data[loop_ub] == u);
      esG_data[loop_ub] = (rgb_data[loop_ub + 640000] == u);
      esB_data[loop_ub] = (rgb_data[loop_ub + 1280000] == u);
    }
  }
  emxInit_boolean_T(&cand, 2);
  loop_ub = cand->size[0] * cand->size[1];
  cand->size[0] = 800;
  cand->size[1] = 800;
  emxEnsureCapacity_boolean_T(cand, loop_ub);
  cand_data = cand->data;
  for (k = 0; k < 640000; k++) {
    cand_data[k] = false;
  }
  emxInit_boolean_T(&sec, 2);
  for (b_k = 0; b_k < 2; b_k++) {
    bool okB;
    bool okR;
    u = bajos[b_k];
    if ((u <= 31) || (altos[b_k] >= 149)) {
      okR = true;
    } else {
      okR = false;
    }
    /*  el rango de tono toca el sector de R max */
    if ((u <= 151) && (altos[b_k] >= 89)) {
      okB = true;
    } else {
      okB = false;
    }
    loop_ub = sec->size[0] * sec->size[1];
    sec->size[0] = 800;
    sec->size[1] = 800;
    emxEnsureCapacity_boolean_T(sec, loop_ub);
    sec_data = sec->data;
    for (k = 0; k < 640000; k++) {
      sec_data[k] = false;
    }
    if (okR) {
      loop_ub = sec->size[0] * sec->size[1];
      sec->size[0] = 800;
      sec->size[1] = 800;
      emxEnsureCapacity_boolean_T(sec, loop_ub);
      sec_data = sec->data;
      for (k = 0; k < 640000; k++) {
        sec_data[k] = esR_data[k];
      }
    }
    if (u <= 91) {
      loop_ub = sec->size[0] * sec->size[1];
      sec->size[0] = 800;
      sec->size[1] = 800;
      emxEnsureCapacity_boolean_T(sec, loop_ub);
      sec_data = sec->data;
      for (k = 0; k < 640000; k++) {
        sec_data[k] = (sec_data[k] || esG_data[k]);
      }
    }
    if (okB) {
      loop_ub = sec->size[0] * sec->size[1];
      sec->size[0] = 800;
      sec->size[1] = 800;
      emxEnsureCapacity_boolean_T(sec, loop_ub);
      sec_data = sec->data;
      for (k = 0; k < 640000; k++) {
        sec_data[k] = (sec_data[k] || esB_data[k]);
      }
    }
    loop_ub = cand->size[0] * cand->size[1];
    cand->size[0] = 800;
    cand->size[1] = 800;
    emxEnsureCapacity_boolean_T(cand, loop_ub);
    cand_data = cand->data;
    for (k = 0; k < 640000; k++) {
      cand_data[k] = (cand_data[k] || (sec_data[k] && (bi_data[k] >= 60) &&
                                       (y_data[k] >= 99 * bi_data[k])));
    }
  }
  emxFree_uint16_T(&y);
  emxFree_boolean_T(&sec);
  emxFree_boolean_T(&esB);
  emxFree_boolean_T(&esG);
  emxFree_boolean_T(&esR);
  emxInit_int32_T(&i, 1);
  findHelper(cand, i);
  i_data = i->data;
  emxFree_boolean_T(&cand);
  emxInit_uint8_T(&vi, 1);
  b_loop_ub = i->size[0];
  loop_ub = vi->size[0];
  vi->size[0] = i->size[0];
  emxEnsureCapacity_uint8_T(vi, loop_ub);
  vi_data = vi->data;
  emxInit_uint8_T(&di, 1);
  loop_ub = di->size[0];
  di->size[0] = i->size[0];
  emxEnsureCapacity_uint8_T(di, loop_ub);
  di_data = di->data;
  for (k = 0; k < b_loop_ub; k++) {
    vi_data[k] = bi_data[i_data[k] - 1];
    di_data[k] = b_data[i_data[k] - 1];
  }
  emxFree_uint8_T(&maxval);
  emxFree_uint8_T(&b);
  iv[0] = 0;
  for (k = 0; k < 255; k++) {
    iv[k + 1] = (int)floor(dv[k] + 0.5);
  }
  emxInit_real_T(&r2, 1);
  loop_ub = r2->size[0];
  r2->size[0] = i->size[0];
  emxEnsureCapacity_real_T(r2, loop_ub);
  s_data = r2->data;
  for (k = 0; k < b_loop_ub; k++) {
    s_data[k] = ((double)(di_data[k] * iv[vi_data[k]]) + 2048.0) / 4096.0;
  }
  b_floor(r2);
  s_data = r2->data;
  emxInit_real_T(&s, 1);
  c_loop_ub = r2->size[0];
  loop_ub = s->size[0];
  s->size[0] = r2->size[0];
  emxEnsureCapacity_real_T(s, loop_ub);
  b_s_data = s->data;
  for (k = 0; k < c_loop_ub; k++) {
    b_s_data[k] = s_data[k];
  }
  emxInit_boolean_T(&okS, 1);
  loop_ub = okS->size[0];
  okS->size[0] = i->size[0];
  emxEnsureCapacity_boolean_T(okS, loop_ub);
  esR_data = okS->data;
  for (k = 0; k < b_loop_ub; k++) {
    esR_data[k] = false;
  }
  for (k = 0; k < 2; k++) {
    if (okS->size[0] == s->size[0]) {
      loop_ub = okS->size[0];
      for (b_k = 0; b_k < loop_ub; b_k++) {
        esR_data[b_k] = (esR_data[b_k] ||
                         ((b_s_data[b_k] >= 100.0) &&
                          (b_s_data[b_k] <= 255.0) && (vi_data[b_k] >= 60)));
      }
    } else {
      binary_expand_op_19(okS, s, vi);
      esR_data = okS->data;
    }
  }
  b_loop_ub = okS->size[0];
  c_loop_ub = 0;
  for (k = 0; k < b_loop_ub; k++) {
    if (esR_data[k]) {
      c_loop_ub++;
    }
  }
  emxInit_int32_T(&r3, 1);
  loop_ub = r3->size[0];
  r3->size[0] = c_loop_ub;
  emxEnsureCapacity_int32_T(r3, loop_ub);
  r4 = r3->data;
  loop_ub = 0;
  for (k = 0; k < b_loop_ub; k++) {
    if (esR_data[k]) {
      r4[loop_ub] = k;
      loop_ub++;
    }
  }
  emxInit_uint8_T(&ri, 1);
  d_loop_ub = r3->size[0];
  loop_ub = ri->size[0];
  ri->size[0] = r3->size[0];
  emxEnsureCapacity_uint8_T(ri, loop_ub);
  ri_data = ri->data;
  for (k = 0; k < d_loop_ub; k++) {
    ri_data[k] = vi_data[r4[k]];
  }
  loop_ub = vi->size[0];
  vi->size[0] = r3->size[0];
  emxEnsureCapacity_uint8_T(vi, loop_ub);
  vi_data = vi->data;
  for (k = 0; k < d_loop_ub; k++) {
    vi_data[k] = ri_data[k];
  }
  loop_ub = ri->size[0];
  ri->size[0] = r3->size[0];
  emxEnsureCapacity_uint8_T(ri, loop_ub);
  ri_data = ri->data;
  for (k = 0; k < d_loop_ub; k++) {
    ri_data[k] = di_data[r4[k]];
  }
  loop_ub = di->size[0];
  di->size[0] = r3->size[0];
  emxEnsureCapacity_uint8_T(di, loop_ub);
  di_data = di->data;
  emxInit_real_T(&b_s, 1);
  loop_ub = b_s->size[0];
  b_s->size[0] = r3->size[0];
  emxEnsureCapacity_real_T(b_s, loop_ub);
  s_data = b_s->data;
  for (k = 0; k < d_loop_ub; k++) {
    di_data[k] = ri_data[k];
    s_data[k] = b_s_data[r4[k]];
  }
  loop_ub = s->size[0];
  s->size[0] = r3->size[0];
  emxEnsureCapacity_real_T(s, loop_ub);
  b_s_data = s->data;
  for (k = 0; k < d_loop_ub; k++) {
    b_s_data[k] = s_data[k];
  }
  emxFree_real_T(&b_s);
  loop_ub = b_rgb->size[0] * b_rgb->size[1];
  b_rgb->size[0] = 800;
  b_rgb->size[1] = 800;
  emxEnsureCapacity_uint8_T(b_rgb, loop_ub);
  b_rgb_data = b_rgb->data;
  for (k = 0; k < 640000; k++) {
    b_rgb_data[k] = rgb_data[k];
  }
  loop_ub = ri->size[0];
  ri->size[0] = r3->size[0];
  emxEnsureCapacity_uint8_T(ri, loop_ub);
  ri_data = ri->data;
  for (k = 0; k < d_loop_ub; k++) {
    ri_data[k] = b_rgb_data[i_data[r4[k]] - 1];
  }
  loop_ub = b_rgb->size[0] * b_rgb->size[1];
  b_rgb->size[0] = 800;
  b_rgb->size[1] = 800;
  emxEnsureCapacity_uint8_T(b_rgb, loop_ub);
  b_rgb_data = b_rgb->data;
  for (k = 0; k < 640000; k++) {
    b_rgb_data[k] = rgb_data[k + 640000];
  }
  emxInit_uint8_T(&gi, 1);
  loop_ub = gi->size[0];
  gi->size[0] = r3->size[0];
  emxEnsureCapacity_uint8_T(gi, loop_ub);
  b_data = gi->data;
  for (k = 0; k < d_loop_ub; k++) {
    b_data[k] = b_rgb_data[i_data[r4[k]] - 1];
  }
  loop_ub = b_rgb->size[0] * b_rgb->size[1];
  b_rgb->size[0] = 800;
  b_rgb->size[1] = 800;
  emxEnsureCapacity_uint8_T(b_rgb, loop_ub);
  b_rgb_data = b_rgb->data;
  for (k = 0; k < 640000; k++) {
    b_rgb_data[k] = rgb_data[k + 1280000];
  }
  emxInit_uint8_T(&bi, 1);
  loop_ub = bi->size[0];
  bi->size[0] = r3->size[0];
  emxEnsureCapacity_uint8_T(bi, loop_ub);
  bi_data = bi->data;
  for (k = 0; k < d_loop_ub; k++) {
    bi_data[k] = b_rgb_data[i_data[r4[k]] - 1];
  }
  emxFree_uint8_T(&b_rgb);
  if (ri->size[0] == di->size[0]) {
    loop_ub = r2->size[0];
    r2->size[0] = r3->size[0];
    emxEnsureCapacity_real_T(r2, loop_ub);
    s_data = r2->data;
    for (k = 0; k < d_loop_ub; k++) {
      s_data[k] = (ri_data[k] - b_data[k]) + (di_data[k] << 2);
    }
  } else {
    binary_expand_op_5(r2, ri, gi, di);
    s_data = r2->data;
  }
  emxInit_boolean_T(&r5, 1);
  if (vi->size[0] == gi->size[0]) {
    loop_ub = r5->size[0];
    r5->size[0] = r3->size[0];
    emxEnsureCapacity_boolean_T(r5, loop_ub);
    esR_data = r5->data;
    for (k = 0; k < d_loop_ub; k++) {
      esR_data[k] = (vi_data[k] == b_data[k]);
    }
  } else {
    binary_expand_op_3(r5, vi, gi);
    esR_data = r5->data;
  }
  loop_ub = r5->size[0];
  for (k = 0; k < loop_ub; k++) {
    if (esR_data[k]) {
      s_data[k] = (bi_data[k] - ri_data[k]) + (di_data[k] << 1);
    }
  }
  emxFree_boolean_T(&r5);
  emxInit_boolean_T(&r6, 1);
  if (vi->size[0] == ri->size[0]) {
    c_loop_ub = vi->size[0];
    loop_ub = r6->size[0];
    r6->size[0] = vi->size[0];
    emxEnsureCapacity_boolean_T(r6, loop_ub);
    esR_data = r6->data;
    for (k = 0; k < c_loop_ub; k++) {
      esR_data[k] = (vi_data[k] == ri_data[k]);
    }
  } else {
    binary_expand_op_3(r6, vi, ri);
    esR_data = r6->data;
  }
  emxFree_uint8_T(&ri);
  loop_ub = r6->size[0];
  for (k = 0; k < loop_ub; k++) {
    if (esR_data[k]) {
      s_data[k] = b_data[k] - bi_data[k];
    }
  }
  emxFree_boolean_T(&r6);
  emxFree_uint8_T(&bi);
  emxFree_uint8_T(&gi);
  for (k = 0; k < 255; k++) {
    x[k] = floor(dv1[k] + 0.5);
  }
  if (r2->size[0] == di->size[0]) {
    iv[0] = 0;
    for (k = 0; k < 255; k++) {
      iv[k + 1] = (int)x[k];
    }
    loop_ub = r2->size[0];
    for (k = 0; k < loop_ub; k++) {
      s_data[k] = (s_data[k] * (double)iv[di_data[k]] + 2048.0) / 4096.0;
    }
  } else {
    binary_expand_op_2(r2, x, di);
  }
  emxFree_uint8_T(&di);
  b_floor(r2);
  s_data = r2->data;
  loop_ub = r2->size[0];
  for (k = 0; k < loop_ub; k++) {
    if (s_data[k] < 0.0) {
      s_data[k] += 180.0;
    }
  }
  loop_ub = okS->size[0];
  okS->size[0] = r3->size[0];
  emxEnsureCapacity_boolean_T(okS, loop_ub);
  esR_data = okS->data;
  for (k = 0; k < d_loop_ub; k++) {
    esR_data[k] = false;
  }
  for (b_k = 0; b_k < 2; b_k++) {
    if (r2->size[0] == 1) {
      loop_ub = s->size[0];
    } else {
      loop_ub = r2->size[0];
    }
    if (loop_ub == 1) {
      c_loop_ub = s->size[0];
    } else {
      c_loop_ub = loop_ub;
    }
    if (c_loop_ub == 1) {
      b_loop_ub = vi->size[0];
    } else {
      b_loop_ub = c_loop_ub;
    }
    if (b_loop_ub == 1) {
      d_loop_ub = vi->size[0];
    } else {
      d_loop_ub = b_loop_ub;
    }
    if ((r2->size[0] == s->size[0]) && (loop_ub == s->size[0]) &&
        (c_loop_ub == vi->size[0]) && (b_loop_ub == vi->size[0]) &&
        (okS->size[0] == d_loop_ub)) {
      loop_ub = okS->size[0];
      for (k = 0; k < loop_ub; k++) {
        esR_data[k] = (esR_data[k] ||
                       ((s_data[k] >= bajos[b_k]) &&
                        (s_data[k] <= altos[b_k]) && (b_s_data[k] >= 100.0) &&
                        (b_s_data[k] <= 255.0) && (vi_data[k] >= 60)));
      }
    } else {
      binary_expand_op_20(okS, r2, bajos, b_k, altos, s, vi);
      esR_data = okS->data;
    }
  }
  emxFree_real_T(&r2);
  emxFree_real_T(&s);
  emxFree_uint8_T(&vi);
  loop_ub = m->size[0] * m->size[1];
  m->size[0] = 800;
  m->size[1] = 800;
  emxEnsureCapacity_boolean_T(m, loop_ub);
  esG_data = m->data;
  for (k = 0; k < 640000; k++) {
    esG_data[k] = false;
  }
  d_loop_ub = okS->size[0];
  c_loop_ub = 0;
  for (k = 0; k < d_loop_ub; k++) {
    if (esR_data[k]) {
      c_loop_ub++;
    }
  }
  emxInit_int32_T(&r7, 1);
  loop_ub = r7->size[0];
  r7->size[0] = c_loop_ub;
  emxEnsureCapacity_int32_T(r7, loop_ub);
  r8 = r7->data;
  loop_ub = 0;
  for (k = 0; k < d_loop_ub; k++) {
    if (esR_data[k]) {
      r8[loop_ub] = i_data[r4[k]];
      loop_ub++;
    }
  }
  emxFree_int32_T(&i);
  emxFree_int32_T(&r3);
  emxFree_boolean_T(&okS);
  loop_ub = r7->size[0];
  for (k = 0; k < loop_ub; k++) {
    esG_data[r8[k] - 1] = true;
  }
  emxFree_int32_T(&r7);
}

void c_ocv_morf(emxArray_boolean_T *m)
{
  emxArray_boolean_T *P;
  int dx;
  int dy;
  int i;
  int i1;
  int i2;
  bool *P_data;
  bool *m_data;
  m_data = m->data;
  /*  Dilatacion (erosionar = false) o erosion (true) binaria, como cv2.dilate /
   * cv2.erode */
  /*  (ancla al centro). Fuera de la imagen: 0 al dilatar, 1 al erosionar (igual
   * que OpenCV). */
  /*  Elemento rectangular lleno: por filas y columnas con sumas acumuladas (4
   * pasadas). */
  emxInit_boolean_T(&P, 2);
  i = P->size[0] * P->size[1];
  P->size[0] = 804;
  P->size[1] = 804;
  emxEnsureCapacity_boolean_T(P, i);
  P_data = P->data;
  for (i1 = 0; i1 < 646416; i1++) {
    P_data[i1] = true;
  }
  for (i1 = 0; i1 < 800; i1++) {
    for (i2 = 0; i2 < 800; i2++) {
      P_data[(i2 + 804 * (i1 + 2)) + 2] = m_data[i2 + 800 * i1];
    }
  }
  i = m->size[0] * m->size[1];
  m->size[0] = 800;
  m->size[1] = 800;
  emxEnsureCapacity_boolean_T(m, i);
  m_data = m->data;
  for (i1 = 0; i1 < 640000; i1++) {
    m_data[i1] = true;
  }
  for (dy = 0; dy < 5; dy++) {
    for (dx = 0; dx < 5; dx++) {
      if (bv[dy + 5 * dx]) {
        i = m->size[0] * m->size[1];
        m->size[0] = 800;
        m->size[1] = 800;
        emxEnsureCapacity_boolean_T(m, i);
        m_data = m->data;
        for (i1 = 0; i1 < 800; i1++) {
          for (i2 = 0; i2 < 800; i2++) {
            i = i2 + 800 * i1;
            m_data[i] = (m_data[i] && P_data[(dy + i2) + 804 * (dx + i1)]);
          }
        }
      }
    }
  }
  emxFree_boolean_T(&P);
}

void d_ocv_morf(emxArray_boolean_T *m)
{
  emxArray_boolean_T *P;
  int dx;
  int dy;
  int i;
  int i1;
  int i2;
  bool *P_data;
  bool *m_data;
  m_data = m->data;
  /*  Dilatacion (erosionar = false) o erosion (true) binaria, como cv2.dilate /
   * cv2.erode */
  /*  (ancla al centro). Fuera de la imagen: 0 al dilatar, 1 al erosionar (igual
   * que OpenCV). */
  /*  Elemento rectangular lleno: por filas y columnas con sumas acumuladas (4
   * pasadas). */
  emxInit_boolean_T(&P, 2);
  i = P->size[0] * P->size[1];
  P->size[0] = 804;
  P->size[1] = 804;
  emxEnsureCapacity_boolean_T(P, i);
  P_data = P->data;
  for (i1 = 0; i1 < 646416; i1++) {
    P_data[i1] = false;
  }
  for (i1 = 0; i1 < 800; i1++) {
    for (i2 = 0; i2 < 800; i2++) {
      P_data[(i2 + 804 * (i1 + 2)) + 2] = m_data[i2 + 800 * i1];
    }
  }
  i = m->size[0] * m->size[1];
  m->size[0] = 800;
  m->size[1] = 800;
  emxEnsureCapacity_boolean_T(m, i);
  m_data = m->data;
  for (i1 = 0; i1 < 640000; i1++) {
    m_data[i1] = false;
  }
  for (dy = 0; dy < 5; dy++) {
    for (dx = 0; dx < 5; dx++) {
      if (bv[dy + 5 * dx]) {
        i = m->size[0] * m->size[1];
        m->size[0] = 800;
        m->size[1] = 800;
        emxEnsureCapacity_boolean_T(m, i);
        m_data = m->data;
        for (i1 = 0; i1 < 800; i1++) {
          for (i2 = 0; i2 < 800; i2++) {
            i = i2 + 800 * i1;
            m_data[i] =
                (m_data[i] || P_data[((i2 - dy) + 804 * ((i1 - dx) + 4)) + 4]);
          }
        }
      }
    }
  }
  emxFree_boolean_T(&P);
}

void e_ocv_morf(bool m[2742336])
{
  static bool b_bv[2742336];
  /*  Dilatacion (erosionar = false) o erosion (true) binaria, como cv2.dilate /
   * cv2.erode */
  /*  (ancla al centro). Fuera de la imagen: 0 al dilatar, 1 al erosionar (igual
   * que OpenCV). */
  /*  Elemento rectangular lleno: por filas y columnas con sumas acumuladas (4
   * pasadas). */
  c_ocv_caja_filas(m, false, b_bv);
  ocv_caja_columnas(b_bv, false, m);
}

void ocv_aprox_poligono(const emxArray_real_T *P, double eps,
                        emxArray_real_T *Q)
{
  emxArray_real_T *b_pila;
  emxArray_real_T *dst;
  emxArray_real_T *pila;
  const double *P_data;
  double start_pt_idx_0;
  double start_pt_idx_1;
  double *b_pila_data;
  double *dst_data;
  double *pila_data;
  int count;
  int it;
  int j;
  P_data = P->data;
  /*  cv2.approxPolyDP(P, eps, closed=True). Traduccion linea por linea de
   * approxPolyDP_ */
  /*  (imgproc/src/approx.cpp, OpenCV 4.x): Douglas-Peucker con el mismo punto
   * de inicio, */
  /*  la misma pila y la misma limpieza final, para que el numero de vertices
   * coincida. */
  count = P->size[0];
  Q->size[0] = 0;
  Q->size[1] = 2;
  if (P->size[0] != 0) {
    double d;
    double dx;
    double dy;
    double end_pt_idx_0;
    double eps2;
    double max_d;
    double pos;
    double pt_idx_0;
    double pt_idx_1;
    double rs_ini2;
    double sl_idx_0;
    double sl_idx_1;
    int nc;
    unsigned int nuevo;
    int rs_ini;
    unsigned int tope;
    bool le_eps;
    eps2 = eps * eps;
    emxInit_real_T(&pila, 2);
    rs_ini = pila->size[0] * pila->size[1];
    pila->size[0] = P->size[0] + 2;
    pila->size[1] = 2;
    emxEnsureCapacity_real_T(pila, rs_ini);
    pila_data = pila->data;
    rs_ini = (P->size[0] + 2) << 1;
    for (it = 0; it < rs_ini; it++) {
      pila_data[it] = 0.0;
    }
    tope = 0U;
    /*  filas [inicio fin], indices desde 0 */
    emxInit_real_T(&dst, 2);
    rs_ini = dst->size[0] * dst->size[1];
    dst->size[0] = P->size[0];
    dst->size[1] = 2;
    emxEnsureCapacity_real_T(dst, rs_ini);
    dst_data = dst->data;
    rs_ini = P->size[0] << 1;
    for (it = 0; it < rs_ini; it++) {
      dst_data[it] = 0.0;
    }
    nuevo = 0U;
    /*  1. dos puntos aproximadamente mas lejanos (3 iteraciones) */
    pos = 0.0;
    rs_ini = 0;
    le_eps = false;
    for (it = 0; it < 3; it++) {
      pos = c_mod(pos + (double)rs_ini, count);
      start_pt_idx_0 = P_data[(int)(pos + 1.0) - 1];
      start_pt_idx_1 = P_data[((int)(pos + 1.0) + P->size[0]) - 1];
      pos = c_mod(pos + 1.0, count);
      max_d = 0.0;
      for (j = 0; j <= count - 2; j++) {
        nc = (int)(pos + 1.0);
        pos = c_mod(pos + 1.0, count);
        rs_ini2 = P_data[nc - 1] - start_pt_idx_0;
        end_pt_idx_0 = rs_ini2 * rs_ini2;
        rs_ini2 = P_data[(nc + P->size[0]) - 1] - start_pt_idx_1;
        d = end_pt_idx_0 + rs_ini2 * rs_ini2;
        if (d > max_d) {
          max_d = d;
          rs_ini = j + 1;
        }
      }
      le_eps = (max_d <= eps2);
    }
    /*  2. pila inicial */
    if (!le_eps) {
      d = c_mod(pos, P->size[0]);
      rs_ini2 = c_mod((double)rs_ini + d, P->size[0]);
      pila_data[0] = rs_ini2;
      pila_data[pila->size[0]] = d;
      /*  right_slice */
      pila_data[1] = d;
      pila_data[pila->size[0] + 1] = rs_ini2;
      /*  slice */
      tope = 2U;
    } else {
      nuevo = 1U;
      dst_data[0] = start_pt_idx_0;
      dst_data[dst->size[0]] = start_pt_idx_1;
    }
    /*  3. proceso recursivo */
    emxInit_real_T(&b_pila, 2);
    while (tope > 0U) {
      double rs;
      sl_idx_0 = pila_data[(int)tope - 1];
      sl_idx_1 = pila_data[((int)tope + pila->size[0]) - 1];
      tope = (unsigned int)((int)tope - 1);
      rs = sl_idx_0;
      /*  definido en todos los caminos (Coder) */
      start_pt_idx_0 = P_data[(int)(sl_idx_0 + 1.0) - 1];
      start_pt_idx_1 = P_data[((int)(sl_idx_0 + 1.0) + P->size[0]) - 1];
      pos = c_mod(sl_idx_0 + 1.0, count);
      if (pos != sl_idx_1) {
        double dx_tmp;
        double dy_tmp;
        double max_m;
        double seg2;
        dx_tmp = P_data[(int)(sl_idx_1 + 1.0) - 1];
        dx = dx_tmp - start_pt_idx_0;
        dy_tmp = P_data[((int)(sl_idx_1 + 1.0) + P->size[0]) - 1];
        dy = dy_tmp - start_pt_idx_1;
        seg2 = dx * dx + dy * dy;
        max_m = 0.0;
        while (pos != sl_idx_1) {
          pt_idx_0 = P_data[(int)(pos + 1.0) - 1];
          pt_idx_1 = P_data[((int)(pos + 1.0) + P->size[0]) - 1];
          pos = c_mod(pos + 1.0, count);
          rs_ini2 = pt_idx_1 - start_pt_idx_1;
          d = pt_idx_0 - start_pt_idx_0;
          max_d = d * dx + rs_ini2 * dy;
          if (max_d < 0.0) {
            rs_ini2 = (d * d + rs_ini2 * rs_ini2) * seg2;
          } else if (max_d > seg2) {
            rs_ini2 = pt_idx_0 - dx_tmp;
            end_pt_idx_0 = rs_ini2 * rs_ini2;
            rs_ini2 = pt_idx_1 - dy_tmp;
            rs_ini2 = (end_pt_idx_0 + rs_ini2 * rs_ini2) * seg2;
          } else {
            rs_ini2 = rs_ini2 * dx - d * dy;
            rs_ini2 *= rs_ini2;
          }
          if (rs_ini2 > max_m) {
            max_m = rs_ini2;
            rs = c_mod((pos + (double)count) - 1.0, count);
          }
        }
        le_eps = !(max_m > eps2 * seg2);
      } else {
        le_eps = true;
        start_pt_idx_1 = P_data[((int)(sl_idx_0 + 1.0) + P->size[0]) - 1];
      }
      if (le_eps) {
        nuevo++;
        dst_data[(int)nuevo - 1] = start_pt_idx_0;
        dst_data[((int)nuevo + dst->size[0]) - 1] = start_pt_idx_1;
      } else {
        if (tope + 2U > (unsigned int)pila->size[0]) {
          nc = pila->size[0] + count;
          rs_ini = b_pila->size[0] * b_pila->size[1];
          b_pila->size[0] = nc;
          b_pila->size[1] = 2;
          emxEnsureCapacity_real_T(b_pila, rs_ini);
          b_pila_data = b_pila->data;
          rs_ini = pila->size[0];
          for (it = 0; it < 2; it++) {
            for (j = 0; j < rs_ini; j++) {
              b_pila_data[j + b_pila->size[0] * it] =
                  pila_data[j + pila->size[0] * it];
            }
          }
          for (it = 0; it < 2; it++) {
            for (j = 0; j < count; j++) {
              b_pila_data[(j + pila->size[0]) + b_pila->size[0] * it] = 0.0;
            }
          }
          rs_ini = pila->size[0] * pila->size[1];
          pila->size[0] = nc;
          pila->size[1] = 2;
          emxEnsureCapacity_real_T(pila, rs_ini);
          pila_data = pila->data;
          rs_ini = b_pila->size[0] << 1;
          for (it = 0; it < rs_ini; it++) {
            pila_data[it] = b_pila_data[it];
          }
        }
        pila_data[(int)tope] = rs;
        pila_data[(int)tope + pila->size[0]] = sl_idx_1;
        /*  right_slice */
        pila_data[(int)tope + 1] = sl_idx_0;
        pila_data[((int)tope + pila->size[0]) + 1] = rs;
        /*  slice */
        tope += 2U;
      }
    }
    emxFree_real_T(&b_pila);
    emxFree_real_T(&pila);
    /*  4. limpieza final: quitar puntos sobre lineas casi rectas */
    nc = (int)nuevo;
    pos = c_mod(((double)nuevo - 1.0) + 1.0, nuevo);
    sl_idx_0 = pos;
    start_pt_idx_0 = dst_data[(int)nuevo - 1];
    pt_idx_0 = dst_data[(int)(pos + 1.0) - 1];
    start_pt_idx_1 = dst_data[((int)nuevo + dst->size[0]) - 1];
    pt_idx_1 = dst_data[((int)(pos + 1.0) + dst->size[0]) - 1];
    pos = c_mod(pos + 1.0, nuevo);
    tope = 0U;
    while ((tope < nuevo) && (nc > 2)) {
      end_pt_idx_0 = dst_data[(int)(pos + 1.0) - 1];
      sl_idx_1 = dst_data[((int)(pos + 1.0) + dst->size[0]) - 1];
      pos = c_mod(pos + 1.0, nuevo);
      dx = end_pt_idx_0 - start_pt_idx_0;
      dy = sl_idx_1 - start_pt_idx_1;
      max_d = pt_idx_0 - start_pt_idx_0;
      rs_ini2 = pt_idx_1 - start_pt_idx_1;
      d = fabs(max_d * dy - rs_ini2 * dx);
      if ((d * d <= 0.5 * eps2 * (dx * dx + dy * dy)) && (dx != 0.0) &&
          (dy != 0.0) &&
          (max_d * (end_pt_idx_0 - pt_idx_0) +
               rs_ini2 * (sl_idx_1 - pt_idx_1) >=
           0.0)) {
        nc--;
        start_pt_idx_0 = end_pt_idx_0;
        dst_data[(int)(sl_idx_0 + 1.0) - 1] = end_pt_idx_0;
        start_pt_idx_1 = sl_idx_1;
        dst_data[((int)(sl_idx_0 + 1.0) + dst->size[0]) - 1] = sl_idx_1;
        sl_idx_0 = c_mod(sl_idx_0 + 1.0, nuevo);
        pt_idx_0 = dst_data[(int)(pos + 1.0) - 1];
        pt_idx_1 = dst_data[((int)(pos + 1.0) + dst->size[0]) - 1];
        pos = c_mod(pos + 1.0, nuevo);
        tope += 2U;
      } else {
        rs_ini = (int)(sl_idx_0 + 1.0);
        sl_idx_0 = c_mod(sl_idx_0 + 1.0, nuevo);
        start_pt_idx_0 = pt_idx_0;
        dst_data[rs_ini - 1] = pt_idx_0;
        pt_idx_0 = end_pt_idx_0;
        start_pt_idx_1 = pt_idx_1;
        dst_data[(rs_ini + dst->size[0]) - 1] = pt_idx_1;
        pt_idx_1 = sl_idx_1;
        tope = (unsigned int)((int)tope + 1);
      }
    }
    if (nc < 1) {
      nc = 0;
    }
    rs_ini = Q->size[0] * Q->size[1];
    Q->size[0] = nc;
    Q->size[1] = 2;
    emxEnsureCapacity_real_T(Q, rs_ini);
    pila_data = Q->data;
    for (it = 0; it < 2; it++) {
      for (j = 0; j < nc; j++) {
        pila_data[j + Q->size[0] * it] = dst_data[j + dst->size[0] * it];
      }
    }
    emxFree_real_T(&dst);
  }
}

void ocv_caja_columnas(const bool m[2742336], bool erosionar, bool out[2742336])
{
  static float c[2758482];
  static float fv[2757240];
  static float n[2742336];
  static bool P[2757240];
  int i;
  /*  Ventana horizontal de largo k (ancla floor(k/2)), con sumas acumuladas. */
  memset(&P[0], 0, 2757240U * sizeof(bool));
  if (erosionar) {
    for (i = 0; i < 2757240; i++) {
      P[i] = true;
    }
  }
  memcpy(&P[7452], &m[0], 2742336U * sizeof(bool));
  for (i = 0; i < 2757240; i++) {
    fv[i] = P[i];
  }
  c_useConstantDim(fv);
  memset(&c[0], 0, 1242U * sizeof(float));
  memcpy(&c[1242], &fv[0], 2757240U * sizeof(float));
  for (i = 0; i < 2742336; i++) {
    n[i] = c[i + 16146] - c[i];
  }
  if (erosionar) {
    for (i = 0; i < 2742336; i++) {
      out[i] = (n[i] == 13.0F);
    }
  } else {
    for (i = 0; i < 2742336; i++) {
      out[i] = (n[i] > 0.0F);
    }
  }
}

double ocv_contornos(const emxArray_boolean_T *m, emxArray_real_T *L,
                     emxArray_real_T *xs, emxArray_real_T *ys,
                     emxArray_real_T *cuenta, emxArray_boolean_T *mp)
{
  emxArray_real_T *b_L;
  double n;
  double *L_data;
  double *b_L_data;
  int i;
  int i1;
  int i2;
  const bool *m_data;
  bool *mp_data;
  m_data = m->data;
  /*  Etiqueta las figuras (8-conexas) de la mascara y prepara lo necesario para
   * trazar su */
  /*  borde externo con ocv.trazar_contorno(mp, xs(k)+1, ys(k)+1, false, ...):
   */
  /*  mp = mascara con un pixel de ceros alrededor; (xs, ys) primer pixel de
   * cada figura. */
  emxInit_real_T(&b_L, 2);
  n = bwlabel(m, b_L);
  L_data = b_L->data;
  i = L->size[0] * L->size[1];
  L->size[0] = 800;
  L->size[1] = 800;
  emxEnsureCapacity_real_T(L, i);
  b_L_data = L->data;
  for (i1 = 0; i1 < 640000; i1++) {
    b_L_data[i1] = L_data[i1];
  }
  ocv_primer_pixel(b_L, n, xs, ys, cuenta);
  emxFree_real_T(&b_L);
  i = mp->size[0] * mp->size[1];
  mp->size[0] = 802;
  mp->size[1] = 802;
  emxEnsureCapacity_boolean_T(mp, i);
  mp_data = mp->data;
  for (i1 = 0; i1 < 643204; i1++) {
    mp_data[i1] = false;
  }
  for (i1 = 0; i1 < 800; i1++) {
    for (i2 = 0; i2 < 800; i2++) {
      mp_data[(i2 + 802 * (i1 + 1)) + 1] = m_data[i2 + 800 * i1];
    }
  }
  return n;
}

void ocv_en_rango(const emxArray_uint8_T *rgb, emxArray_boolean_T *m)
{
  emxArray_boolean_T *r2;
  emxArray_boolean_T *r4;
  emxArray_boolean_T *r5;
  emxArray_boolean_T *r6;
  emxArray_int32_T *idx;
  emxArray_int32_T *r1;
  emxArray_real_T *h;
  emxArray_real_T *s;
  emxArray_uint8_T *b;
  emxArray_uint8_T *b_r;
  emxArray_uint8_T *bi;
  emxArray_uint8_T *di;
  emxArray_uint8_T *g;
  emxArray_uint8_T *gi;
  emxArray_uint8_T *r;
  emxArray_uint8_T *ri;
  emxArray_uint8_T *v;
  emxArray_uint8_T *vi;
  double x[255];
  double *h_data;
  double *s_data;
  int iv1[256];
  int iv2[2];
  int b_i;
  int b_loop_ub;
  int b_partialTrueCount;
  int b_trueCount;
  int c_loop_ub;
  int c_trueCount;
  int d_loop_ub;
  int end;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int i5;
  int k;
  int loop_ub;
  int partialTrueCount;
  int trueCount;
  int *idx_data;
  int *r3;
  short iv[2];
  const unsigned char *rgb_data;
  unsigned char *b_data;
  unsigned char *bi_data;
  unsigned char *di_data;
  unsigned char *g_data;
  unsigned char *r_data;
  unsigned char *vi_data;
  bool *m_data;
  bool *r7;
  rgb_data = rgb->data;
  /*  Igual que  cv2.inRange(cvtColor(img, RGB2HSV), bajo1, alto1) | ... |
   * (bajoN, altoN), */
  /*  pero mas rapido. Mismas tablas enteras que ocv.hsv(resultado identico bit
   * a bit). */
  /*  bajos, altos: N x 3 (H 0-179, S y V 0-255). */
  /*  1. Descarte barato en enteros sobre toda la imagen (deja pasar de mas,
   * nunca de menos): */
  /*     - brillo V dentro del rango; */
  /*     - saturacion aproximada: S >= Smin exige 255*d >= (Smin - 1)*v (el
   * redondeo de la tabla */
  /*       de OpenCV mueve S menos de 0.53); */
  /*     - canal maximo compatible con el rango de tono: R max -> H en [0,30] o
   * [150,179], */
  /*       G max -> [30,90], B max -> [90,150] (con 1 de holgura). Asi las
   * casillas negras */
  /*       azuladas (B max) ni se miran al buscar naranja, y al buscar verde
   * solo pasa G max. */
  /*  2. S y H exactos (como antes) solo en los que pasaron. */
  emxInit_uint8_T(&r, 2);
  loop_ub = rgb->size[0];
  b_loop_ub = r->size[0] * r->size[1];
  r->size[0] = rgb->size[0];
  c_loop_ub = rgb->size[1];
  r->size[1] = rgb->size[1];
  emxEnsureCapacity_uint8_T(r, b_loop_ub);
  r_data = r->data;
  emxInit_uint8_T(&g, 2);
  b_loop_ub = g->size[0] * g->size[1];
  g->size[0] = rgb->size[0];
  g->size[1] = rgb->size[1];
  emxEnsureCapacity_uint8_T(g, b_loop_ub);
  g_data = g->data;
  emxInit_uint8_T(&b, 2);
  b_loop_ub = b->size[0] * b->size[1];
  b->size[0] = rgb->size[0];
  b->size[1] = rgb->size[1];
  emxEnsureCapacity_uint8_T(b, b_loop_ub);
  b_data = b->data;
  for (k = 0; k < c_loop_ub; k++) {
    for (i = 0; i < loop_ub; i++) {
      r_data[i + r->size[0] * k] = rgb_data[i + rgb->size[0] * k];
      g_data[i + g->size[0] * k] =
          rgb_data[(i + rgb->size[0] * k) + rgb->size[0] * rgb->size[1]];
      b_data[i + b->size[0] * k] =
          rgb_data[(i + rgb->size[0] * k) + rgb->size[0] * rgb->size[1] * 2];
    }
  }
  emxInit_uint8_T(&b_r, 2);
  maximum2(r, g, b_r);
  emxInit_uint8_T(&v, 2);
  maximum2(b_r, b, v);
  g_data = v->data;
  minimum2(r, g, b_r);
  emxFree_uint8_T(&g);
  minimum2(b_r, b, r);
  emxFree_uint8_T(&b_r);
  emxFree_uint8_T(&b);
  if ((v->size[0] == r->size[0]) && (v->size[1] == r->size[1])) {
    d_loop_ub = v->size[0] * v->size[1];
    b_loop_ub = r->size[0] * r->size[1];
    r->size[0] = v->size[0];
    r->size[1] = v->size[1];
    emxEnsureCapacity_uint8_T(r, b_loop_ub);
    r_data = r->data;
    for (k = 0; k < d_loop_ub; k++) {
      unsigned int q0;
      unsigned int qY;
      q0 = g_data[k];
      qY = q0 - r_data[k];
      if (qY > q0) {
        qY = 0U;
      }
      r_data[k] = (unsigned char)qY;
    }
  } else {
    minus(r, v);
    r_data = r->data;
  }
  /*  uint8, nunca negativo */
  iv[0] = (short)v->size[0];
  iv[1] = (short)v->size[1];
  /*  el rango de tono toca el sector de R max */
  if (rgb->size[0] == 1) {
    d_loop_ub = v->size[0];
  } else {
    d_loop_ub = rgb->size[0];
  }
  if (rgb->size[1] == 1) {
    b_loop_ub = v->size[1];
  } else {
    b_loop_ub = rgb->size[1];
  }
  if ((short)v->size[0] == 1) {
    partialTrueCount = d_loop_ub;
  } else {
    partialTrueCount = (short)v->size[0];
  }
  if ((short)v->size[1] == 1) {
    b_partialTrueCount = b_loop_ub;
  } else {
    b_partialTrueCount = (short)v->size[1];
  }
  if (partialTrueCount == 1) {
    end = d_loop_ub;
  } else {
    end = partialTrueCount;
  }
  if (b_partialTrueCount == 1) {
    trueCount = b_loop_ub;
  } else {
    trueCount = b_partialTrueCount;
  }
  if (end == 1) {
    b_trueCount = v->size[0];
  } else {
    b_trueCount = end;
  }
  if (trueCount == 1) {
    c_trueCount = v->size[1];
  } else {
    c_trueCount = trueCount;
  }
  if (b_trueCount == 1) {
    b_i = v->size[0];
  } else {
    b_i = b_trueCount;
  }
  if (r->size[0] == 1) {
    i1 = v->size[0];
  } else {
    i1 = r->size[0];
  }
  if (c_trueCount == 1) {
    i2 = v->size[1];
  } else {
    i2 = c_trueCount;
  }
  if (r->size[1] == 1) {
    i3 = v->size[1];
  } else {
    i3 = r->size[1];
  }
  emxInit_int32_T(&r1, 1);
  if (b_i == 1) {
    i4 = i1;
  } else {
    i4 = b_i;
  }
  if (i2 == 1) {
    i5 = i3;
  } else {
    i5 = i2;
  }
  if ((rgb->size[0] == v->size[0]) && (rgb->size[1] == v->size[1]) &&
      ((short)v->size[0] == d_loop_ub) && ((short)v->size[1] == b_loop_ub) &&
      (rgb->size[0] == v->size[0]) && (rgb->size[1] == v->size[1]) &&
      (partialTrueCount == d_loop_ub) && (b_partialTrueCount == b_loop_ub) &&
      (end == v->size[0]) && (trueCount == v->size[1]) &&
      (b_trueCount == v->size[0]) && (c_trueCount == v->size[1]) &&
      (r->size[0] == v->size[0]) && (r->size[1] == v->size[1]) && (b_i == i1) &&
      (i2 == i3) && ((short)v->size[0] == i4) && ((short)v->size[1] == i5)) {
    emxInit_boolean_T(&r2, 2);
    b_loop_ub = r2->size[0] * r2->size[1];
    r2->size[0] = (short)v->size[0];
    r2->size[1] = (short)v->size[1];
    emxEnsureCapacity_boolean_T(r2, b_loop_ub);
    m_data = r2->data;
    b_loop_ub = (short)v->size[1];
    for (k = 0; k < b_loop_ub; k++) {
      d_loop_ub = iv[0];
      for (i = 0; i < d_loop_ub; i++) {
        unsigned char u;
        u = g_data[i + v->size[0] * k];
        m_data[i + r2->size[0] * k] =
            (((rgb_data[(i + rgb->size[0] * k) + rgb->size[0] * rgb->size[1]] ==
               u) ||
              (rgb_data[(i + rgb->size[0] * k) +
                        rgb->size[0] * rgb->size[1] * 2] == u)) &&
             (u >= 40) && (r_data[i + r->size[0] * k] * 255 >= 69 * u));
      }
    }
    findHelper(r2, r1);
    r3 = r1->data;
    emxFree_boolean_T(&r2);
  } else {
    binary_expand_op_7(r1, iv, rgb, v, r);
    r3 = r1->data;
  }
  emxInit_uint8_T(&vi, 1);
  d_loop_ub = r1->size[0];
  b_loop_ub = vi->size[0];
  vi->size[0] = r1->size[0];
  emxEnsureCapacity_uint8_T(vi, b_loop_ub);
  vi_data = vi->data;
  emxInit_uint8_T(&di, 1);
  b_loop_ub = di->size[0];
  di->size[0] = r1->size[0];
  emxEnsureCapacity_uint8_T(di, b_loop_ub);
  di_data = di->data;
  for (k = 0; k < d_loop_ub; k++) {
    vi_data[k] = g_data[r3[k] - 1];
    di_data[k] = r_data[r3[k] - 1];
  }
  emxFree_uint8_T(&v);
  iv1[0] = 0;
  for (k = 0; k < 255; k++) {
    iv1[k + 1] = (int)floor(dv[k] + 0.5);
  }
  emxInit_real_T(&s, 1);
  b_loop_ub = s->size[0];
  s->size[0] = r1->size[0];
  emxEnsureCapacity_real_T(s, b_loop_ub);
  s_data = s->data;
  for (i = 0; i < d_loop_ub; i++) {
    s_data[i] = ((double)(di_data[i] * iv1[vi_data[i]]) + 2048.0) / 4096.0;
  }
  b_floor(s);
  s_data = s->data;
  iv2[0] = r1->size[0];
  emxInit_boolean_T(&r4, 1);
  if (r1->size[0] == s->size[0]) {
    b_loop_ub = r4->size[0];
    r4->size[0] = r1->size[0];
    emxEnsureCapacity_boolean_T(r4, b_loop_ub);
    m_data = r4->data;
    for (i = 0; i < d_loop_ub; i++) {
      m_data[i] =
          ((s_data[i] >= 70.0) && (s_data[i] <= 255.0) && (vi_data[i] >= 40));
    }
  } else {
    binary_expand_op_6(r4, iv2, s, vi);
    m_data = r4->data;
  }
  end = r4->size[0];
  d_loop_ub = 0;
  for (k = 0; k < end; k++) {
    if (m_data[k]) {
      d_loop_ub++;
    }
  }
  emxInit_int32_T(&idx, 1);
  b_loop_ub = idx->size[0];
  idx->size[0] = d_loop_ub;
  emxEnsureCapacity_int32_T(idx, b_loop_ub);
  idx_data = idx->data;
  d_loop_ub = 0;
  b_trueCount = 0;
  b_loop_ub = 0;
  trueCount = 0;
  partialTrueCount = 0;
  c_trueCount = 0;
  b_partialTrueCount = 0;
  for (k = 0; k < end; k++) {
    if (m_data[k]) {
      idx_data[d_loop_ub] = r3[k];
      d_loop_ub++;
      b_trueCount++;
      vi_data[b_loop_ub] = vi_data[k];
      b_loop_ub++;
      trueCount++;
      di_data[partialTrueCount] = di_data[k];
      partialTrueCount++;
      c_trueCount++;
      s_data[b_partialTrueCount] = s_data[k];
      b_partialTrueCount++;
    }
  }
  emxFree_boolean_T(&r4);
  d_loop_ub = vi->size[0];
  vi->size[0] = b_trueCount;
  emxEnsureCapacity_uint8_T(vi, d_loop_ub);
  vi_data = vi->data;
  d_loop_ub = di->size[0];
  di->size[0] = trueCount;
  emxEnsureCapacity_uint8_T(di, d_loop_ub);
  di_data = di->data;
  d_loop_ub = s->size[0];
  s->size[0] = c_trueCount;
  emxEnsureCapacity_real_T(s, d_loop_ub);
  s_data = s->data;
  d_loop_ub = r->size[0] * r->size[1];
  r->size[0] = rgb->size[0];
  r->size[1] = rgb->size[1];
  emxEnsureCapacity_uint8_T(r, d_loop_ub);
  r_data = r->data;
  for (k = 0; k < c_loop_ub; k++) {
    for (i = 0; i < loop_ub; i++) {
      r_data[i + r->size[0] * k] = rgb_data[i + rgb->size[0] * k];
    }
  }
  emxInit_uint8_T(&ri, 1);
  end = idx->size[0];
  d_loop_ub = ri->size[0];
  ri->size[0] = idx->size[0];
  emxEnsureCapacity_uint8_T(ri, d_loop_ub);
  g_data = ri->data;
  for (k = 0; k < end; k++) {
    g_data[k] = r_data[idx_data[k] - 1];
  }
  d_loop_ub = r->size[0] * r->size[1];
  r->size[0] = rgb->size[0];
  r->size[1] = rgb->size[1];
  emxEnsureCapacity_uint8_T(r, d_loop_ub);
  r_data = r->data;
  for (k = 0; k < c_loop_ub; k++) {
    for (i = 0; i < loop_ub; i++) {
      r_data[i + r->size[0] * k] =
          rgb_data[(i + rgb->size[0] * k) + rgb->size[0] * rgb->size[1]];
    }
  }
  emxInit_uint8_T(&gi, 1);
  d_loop_ub = gi->size[0];
  gi->size[0] = idx->size[0];
  emxEnsureCapacity_uint8_T(gi, d_loop_ub);
  b_data = gi->data;
  for (k = 0; k < end; k++) {
    b_data[k] = r_data[idx_data[k] - 1];
  }
  d_loop_ub = r->size[0] * r->size[1];
  r->size[0] = rgb->size[0];
  r->size[1] = rgb->size[1];
  emxEnsureCapacity_uint8_T(r, d_loop_ub);
  r_data = r->data;
  for (k = 0; k < c_loop_ub; k++) {
    for (i = 0; i < loop_ub; i++) {
      r_data[i + r->size[0] * k] =
          rgb_data[(i + rgb->size[0] * k) + rgb->size[0] * rgb->size[1] * 2];
    }
  }
  emxInit_uint8_T(&bi, 1);
  b_loop_ub = bi->size[0];
  bi->size[0] = idx->size[0];
  emxEnsureCapacity_uint8_T(bi, b_loop_ub);
  bi_data = bi->data;
  for (k = 0; k < end; k++) {
    bi_data[k] = r_data[idx_data[k] - 1];
  }
  emxFree_uint8_T(&r);
  emxInit_real_T(&h, 1);
  if (ri->size[0] == trueCount) {
    b_loop_ub = h->size[0];
    h->size[0] = idx->size[0];
    emxEnsureCapacity_real_T(h, b_loop_ub);
    h_data = h->data;
    for (i = 0; i < end; i++) {
      h_data[i] = (g_data[i] - b_data[i]) + (di_data[i] << 2);
    }
  } else {
    binary_expand_op_5(h, ri, gi, di);
    h_data = h->data;
  }
  emxInit_boolean_T(&r5, 1);
  if (b_trueCount == gi->size[0]) {
    b_loop_ub = r5->size[0];
    r5->size[0] = b_trueCount;
    emxEnsureCapacity_boolean_T(r5, b_loop_ub);
    m_data = r5->data;
    for (i = 0; i < b_trueCount; i++) {
      m_data[i] = (vi_data[i] == b_data[i]);
    }
  } else {
    binary_expand_op_3(r5, vi, gi);
    m_data = r5->data;
  }
  b_loop_ub = r5->size[0];
  for (i = 0; i < b_loop_ub; i++) {
    if (m_data[i]) {
      h_data[i] = (bi_data[i] - g_data[i]) + (di_data[i] << 1);
    }
  }
  emxFree_boolean_T(&r5);
  emxInit_boolean_T(&r6, 1);
  if (vi->size[0] == ri->size[0]) {
    d_loop_ub = vi->size[0];
    b_loop_ub = r6->size[0];
    r6->size[0] = vi->size[0];
    emxEnsureCapacity_boolean_T(r6, b_loop_ub);
    m_data = r6->data;
    for (k = 0; k < d_loop_ub; k++) {
      m_data[k] = (vi_data[k] == g_data[k]);
    }
  } else {
    binary_expand_op_3(r6, vi, ri);
    m_data = r6->data;
  }
  emxFree_uint8_T(&ri);
  b_loop_ub = r6->size[0];
  for (k = 0; k < b_loop_ub; k++) {
    if (m_data[k]) {
      h_data[k] = b_data[k] - bi_data[k];
    }
  }
  emxFree_boolean_T(&r6);
  emxFree_uint8_T(&bi);
  emxFree_uint8_T(&gi);
  for (k = 0; k < 255; k++) {
    x[k] = floor(dv1[k] + 0.5);
  }
  if (h->size[0] == di->size[0]) {
    iv1[0] = 0;
    for (k = 0; k < 255; k++) {
      iv1[k + 1] = (int)x[k];
    }
    b_loop_ub = h->size[0];
    for (k = 0; k < b_loop_ub; k++) {
      h_data[k] = (h_data[k] * (double)iv1[di_data[k]] + 2048.0) / 4096.0;
    }
  } else {
    binary_expand_op_2(h, x, di);
  }
  emxFree_uint8_T(&di);
  b_floor(h);
  h_data = h->data;
  b_loop_ub = h->size[0];
  for (k = 0; k < b_loop_ub; k++) {
    if (h_data[k] < 0.0) {
      h_data[k] += 180.0;
    }
  }
  iv2[0] = idx->size[0];
  b_loop_ub = m->size[0] * m->size[1];
  m->size[0] = iv[0];
  m->size[1] = iv[1];
  emxEnsureCapacity_boolean_T(m, b_loop_ub);
  m_data = m->data;
  b_loop_ub = iv[0] * iv[1];
  for (k = 0; k < b_loop_ub; k++) {
    m_data[k] = false;
  }
  if (h->size[0] == 1) {
    d_loop_ub = c_trueCount;
  } else {
    d_loop_ub = h->size[0];
  }
  if (d_loop_ub == 1) {
    b_loop_ub = c_trueCount;
  } else {
    b_loop_ub = d_loop_ub;
  }
  if (b_loop_ub == 1) {
    b_partialTrueCount = vi->size[0];
  } else {
    b_partialTrueCount = b_loop_ub;
  }
  emxInit_boolean_T(&m, 1);
  if (b_partialTrueCount == 1) {
    partialTrueCount = vi->size[0];
  } else {
    partialTrueCount = b_partialTrueCount;
  }
  if ((h->size[0] == c_trueCount) && (d_loop_ub == c_trueCount) &&
      (b_loop_ub == vi->size[0]) && (b_partialTrueCount == vi->size[0]) &&
      (idx->size[0] == partialTrueCount)) {
    b_loop_ub = m->size[0];
    m->size[0] = idx->size[0];
    emxEnsureCapacity_boolean_T(m, b_loop_ub);
    r7 = m->data;
    for (k = 0; k < end; k++) {
      r7[k] =
          ((h_data[k] >= 35.0) && (h_data[k] <= 89.0) && (s_data[k] >= 70.0) &&
           (s_data[k] <= 255.0) && (vi_data[k] >= 40));
    }
  } else {
    binary_expand_op_1(m, iv2, h, s, vi);
    r7 = m->data;
  }
  emxFree_real_T(&h);
  emxFree_real_T(&s);
  emxFree_uint8_T(&vi);
  b_partialTrueCount = m->size[0];
  d_loop_ub = 0;
  for (k = 0; k < b_partialTrueCount; k++) {
    if (r7[k]) {
      d_loop_ub++;
    }
  }
  b_loop_ub = r1->size[0];
  r1->size[0] = d_loop_ub;
  emxEnsureCapacity_int32_T(r1, b_loop_ub);
  r3 = r1->data;
  b_loop_ub = 0;
  for (k = 0; k < b_partialTrueCount; k++) {
    if (r7[k]) {
      r3[b_loop_ub] = idx_data[k];
      b_loop_ub++;
    }
  }
  emxFree_boolean_T(&m);
  emxFree_int32_T(&idx);
  b_loop_ub = r1->size[0];
  for (k = 0; k < b_loop_ub; k++) {
    m_data[r3[k] - 1] = true;
  }
  emxFree_int32_T(&r1);
}

void ocv_morf(emxArray_boolean_T *m)
{
  emxArray_boolean_T *P;
  emxArray_boolean_T *b_m;
  emxArray_real32_T *b_result;
  emxArray_real32_T *x;
  float *result_data;
  float *x_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int m_idx_0;
  int m_idx_1;
  int result;
  short sizes_idx_1;
  signed char input_sizes_idx_1;
  bool empty_non_axis_sizes;
  bool *P_data;
  bool *m_data;
  /*  Dilatacion (erosionar = false) o erosion (true) binaria, como cv2.dilate /
   * cv2.erode */
  /*  (ancla al centro). Fuera de la imagen: 0 al dilatar, 1 al erosionar (igual
   * que OpenCV). */
  /*  Elemento rectangular lleno: por filas y columnas con sumas acumuladas (4
   * pasadas). */
  emxInit_boolean_T(&b_m, 2);
  ocv_caja_filas(m, b_m);
  m_data = b_m->data;
  /*  Ventana horizontal de largo k (ancla floor(k/2)), con sumas acumuladas. */
  emxInit_boolean_T(&P, 2);
  loop_ub = b_m->size[0];
  m_idx_1 = P->size[0] * P->size[1];
  P->size[0] = b_m->size[0];
  P->size[1] = b_m->size[1] + 12;
  emxEnsureCapacity_boolean_T(P, m_idx_1);
  P_data = P->data;
  b_loop_ub = b_m->size[0] * (b_m->size[1] + 12);
  for (i = 0; i < b_loop_ub; i++) {
    P_data[i] = false;
  }
  if (b_m->size[1] + 6 < 7) {
    result = -6;
    m_idx_1 = -6;
  } else {
    result = 0;
    m_idx_1 = b_m->size[1];
  }
  m_idx_0 = b_m->size[0];
  m_idx_1 -= result;
  for (i = 0; i < m_idx_1; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      P_data[i1 + P->size[0] * ((result + i) + 6)] = m_data[i1 + m_idx_0 * i];
    }
  }
  emxInit_real32_T(&x, 2);
  m_idx_1 = x->size[0] * x->size[1];
  x->size[0] = b_m->size[0];
  x->size[1] = b_m->size[1] + 12;
  emxEnsureCapacity_real32_T(x, m_idx_1);
  x_data = x->data;
  for (i = 0; i < b_loop_ub; i++) {
    x_data[i] = P_data[i];
  }
  emxFree_boolean_T(&P);
  useConstantDim(x, 2);
  x_data = x->data;
  emxInit_real32_T(&b_result, 2);
  if (b_m->size[0] != 0) {
    result = b_m->size[0];
  } else if (x->size[0] != 0) {
    result = x->size[0];
  } else {
    result = 0;
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || (b_m->size[0] != 0)) {
    input_sizes_idx_1 = 1;
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (x->size[0] != 0)) {
    sizes_idx_1 = (short)x->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  m_idx_1 = b_result->size[0] * b_result->size[1];
  b_result->size[0] = result;
  b_result->size[1] = input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real32_T(b_result, m_idx_1);
  result_data = b_result->data;
  m_idx_1 = input_sizes_idx_1;
  for (i = 0; i < m_idx_1; i++) {
    for (i1 = 0; i1 < result; i1++) {
      result_data[i1] = 0.0F;
    }
  }
  m_idx_1 = sizes_idx_1;
  for (i = 0; i < m_idx_1; i++) {
    for (i1 = 0; i1 < result; i1++) {
      result_data[i1 + b_result->size[0] * (i + input_sizes_idx_1)] =
          x_data[i1 + result * i];
    }
  }
  emxFree_real32_T(&x);
  if (b_m->size[1] + 13 < 14) {
    m_idx_0 = 0;
    m_idx_1 = -1;
  } else {
    m_idx_0 = 13;
    m_idx_1 = b_m->size[1] + 12;
  }
  loop_ub = m_idx_1 - m_idx_0;
  if (loop_ub + 1 == b_m->size[1]) {
    result = b_result->size[0];
    m_idx_1 = m->size[0] * m->size[1];
    m->size[0] = b_result->size[0];
    m->size[1] = loop_ub + 1;
    emxEnsureCapacity_boolean_T(m, m_idx_1);
    m_data = m->data;
    for (i = 0; i <= loop_ub; i++) {
      for (i1 = 0; i1 < result; i1++) {
        m_data[i1 + m->size[0] * i] =
            (result_data[i1 + b_result->size[0] * (m_idx_0 + i)] -
                 result_data[i1 + b_result->size[0] * i] >
             0.0F);
      }
    }
  } else {
    binary_expand_op_35(m, b_result, m_idx_0, m_idx_1 - 12, b_m->size[1] - 1);
  }
  emxFree_real32_T(&b_result);
  emxFree_boolean_T(&b_m);
}

void ocv_sin_distorsion(const emxArray_real_T *p, emxArray_real_T *q)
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

void ocv_transformacion_perspectiva(const double src[8], double M[9])
{
  double A[64];
  double b[8];
  double A_tmp;
  double b_A_tmp;
  /*  cv2.getPerspectiveTransform: homografia 3x3 que lleva 4 puntos src a 4
   * puntos dst (filas [x y]). */
  A[0] = src[0];
  A[8] = src[4];
  A[16] = 1.0;
  A[24] = 0.0;
  A[32] = 0.0;
  A[40] = 0.0;
  A_tmp = -src[0] * 0.0;
  A[48] = A_tmp;
  b_A_tmp = -src[4] * 0.0;
  A[56] = b_A_tmp;
  A[4] = 0.0;
  A[12] = 0.0;
  A[20] = 0.0;
  A[28] = src[0];
  A[36] = src[4];
  A[44] = 1.0;
  A[52] = A_tmp;
  A[60] = b_A_tmp;
  b[0] = 0.0;
  b[4] = 0.0;
  A[1] = src[1];
  A[9] = src[5];
  A[17] = 1.0;
  A[25] = 0.0;
  A[33] = 0.0;
  A[41] = 0.0;
  A[49] = -src[1] * 799.0;
  A[57] = -src[5] * 799.0;
  A[5] = 0.0;
  A[13] = 0.0;
  A[21] = 0.0;
  A[29] = src[1];
  A[37] = src[5];
  A[45] = 1.0;
  A[53] = -src[1] * 0.0;
  A[61] = -src[5] * 0.0;
  b[1] = 799.0;
  b[5] = 0.0;
  A[2] = src[2];
  A[10] = src[6];
  A[18] = 1.0;
  A[26] = 0.0;
  A[34] = 0.0;
  A[42] = 0.0;
  A_tmp = -src[2] * 799.0;
  A[50] = A_tmp;
  b_A_tmp = -src[6] * 799.0;
  A[58] = b_A_tmp;
  A[6] = 0.0;
  A[14] = 0.0;
  A[22] = 0.0;
  A[30] = src[2];
  A[38] = src[6];
  A[46] = 1.0;
  A[54] = A_tmp;
  A[62] = b_A_tmp;
  b[2] = 799.0;
  b[6] = 799.0;
  A[3] = src[3];
  A[11] = src[7];
  A[19] = 1.0;
  A[27] = 0.0;
  A[35] = 0.0;
  A[43] = 0.0;
  A[51] = -src[3] * 0.0;
  A[59] = -src[7] * 0.0;
  A[7] = 0.0;
  A[15] = 0.0;
  A[23] = 0.0;
  A[31] = src[3];
  A[39] = src[7];
  A[47] = 1.0;
  A[55] = -src[3] * 799.0;
  A[63] = -src[7] * 799.0;
  b[3] = 0.0;
  b[7] = 799.0;
  b_mldivide(A, b);
  M[0] = b[0];
  M[1] = b[3];
  M[3] = b[1];
  M[4] = b[4];
  M[6] = b[2];
  M[7] = b[5];
  M[2] = b[6];
  M[5] = b[7];
  M[8] = 1.0;
}

void ocv_trazar_contorno(const emxArray_boolean_T *m, double x0, double b_y0,
                         emxArray_real_T *P)
{
  static const signed char iv[8] = {1, 1, 0, -1, -1, -1, 0, 1};
  static const signed char iv1[8] = {0, -1, -1, -1, 0, 1, 1, 1};
  emxArray_real_T *b_P;
  double b_y1;
  double s;
  double x1;
  double *P_data;
  double *b_P_data;
  unsigned int cap;
  int i;
  int i1;
  int loop_ub;
  unsigned int n;
  const bool *m_data;
  bool b;
  m_data = m->data;
  /*  Sigue un borde como cv2.findContours (icvFetchContour,
   * imgproc/src/contours.cpp): */
  /*  mismo punto inicial, mismo sentido y mismos puntos. */
  /*  m: mascara logica CON un pixel de ceros alrededor. (x0, y0): pixel inicial
   * en m (desde 1): */
  /*    borde externo -> primer pixel de la figura en orden de lectura; */
  /*    borde de hueco -> el pixel de la figura justo a la izquierda del primer
   * pixel del hueco. */
  /*  simple = true: solo los puntos donde cambia la direccion
   * (CHAIN_APPROX_SIMPLE). */
  /*  P: puntos [x y] en coordenadas de la imagen original de OpenCV (desde 0).
   */
  /*  codigos de cadena 0..7 (icvCodeDeltas) */
  cap = 1024U;
  loop_ub = P->size[0] * P->size[1];
  P->size[0] = 1024;
  P->size[1] = 2;
  emxEnsureCapacity_real_T(P, loop_ub);
  P_data = P->data;
  for (i = 0; i < 2048; i++) {
    P_data[i] = 0.0;
  }
  n = 0U;
  s = 4.0;
  do {
    s = b_mod(s - 1.0);
    x1 = x0 + (double)iv[(int)(s + 1.0) - 1];
    b_y1 = b_y0 + (double)iv1[(int)(s + 1.0) - 1];
    b = m_data[((int)b_y1 + m->size[0] * ((int)x1 - 1)) - 1];
  } while (!(b || (s == 4.0)));
  emxInit_real_T(&b_P, 2);
  if ((s == 4.0) && !b) {
    /*  un solo pixel */
    loop_ub = P->size[0] * P->size[1];
    P->size[0] = 1;
    P->size[1] = 2;
    emxEnsureCapacity_real_T(P, loop_ub);
    P_data = P->data;
    P_data[0] = x0 - 2.0;
    P_data[1] = b_y0 - 2.0;
  } else {
    double prev_s;
    double px;
    double py;
    double x3;
    double y3;
    int b_loop_ub;
    x3 = x0;
    y3 = b_y0;
    px = x0;
    py = b_y0;
    prev_s = (double)((unsigned long long)s ^ 4ULL);
    double x4;
    double y4;
    int exitg1;
    bool exitg2;
    do {
      exitg1 = 0;
      x4 = x3;
      y4 = y3;
      exitg2 = false;
      while (!exitg2 && (s < 15.0)) {
        s++;
        y4 = b_mod(s);
        x4 = x3 + (double)iv[(int)(y4 + 1.0) - 1];
        y4 = y3 + (double)iv1[(int)(y4 + 1.0) - 1];
        if (m_data[((int)y4 + m->size[0] * ((int)x4 - 1)) - 1]) {
          exitg2 = true;
        }
      }
      s = b_mod(s);
      if (s != prev_s) {
        if (n == cap) {
          b_loop_ub = P->size[0] + (int)cap;
          loop_ub = b_P->size[0] * b_P->size[1];
          b_P->size[0] = b_loop_ub;
          b_P->size[1] = 2;
          emxEnsureCapacity_real_T(b_P, loop_ub);
          b_P_data = b_P->data;
          loop_ub = P->size[0];
          for (i = 0; i < 2; i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              b_P_data[i1 + b_P->size[0] * i] = P_data[i1 + P->size[0] * i];
            }
          }
          loop_ub = (int)cap;
          for (i = 0; i < 2; i++) {
            for (i1 = 0; i1 < loop_ub; i1++) {
              b_P_data[(i1 + P->size[0]) + b_P->size[0] * i] = 0.0;
            }
          }
          loop_ub = P->size[0] * P->size[1];
          P->size[0] = b_loop_ub;
          P->size[1] = 2;
          emxEnsureCapacity_real_T(P, loop_ub);
          P_data = P->data;
          loop_ub = b_P->size[0] << 1;
          for (i = 0; i < loop_ub; i++) {
            P_data[i] = b_P_data[i];
          }
          cap <<= 1;
        }
        n++;
        P_data[(int)n - 1] = px - 2.0;
        P_data[((int)n + P->size[0]) - 1] = py - 2.0;
        prev_s = s;
      }
      px += (double)iv[(int)(s + 1.0) - 1];
      py += (double)iv1[(int)(s + 1.0) - 1];
      if ((x4 == x0) && (y4 == b_y0) && (x3 == x1) && (y3 == b_y1)) {
        exitg1 = 1;
      } else {
        x3 = x4;
        y3 = y4;
        s = b_mod(s + 4.0);
      }
    } while (exitg1 == 0);
    if ((int)n < 1) {
      b_loop_ub = 0;
    } else {
      b_loop_ub = (int)n;
    }
    for (i = 0; i < 2; i++) {
      for (i1 = 0; i1 < b_loop_ub; i1++) {
        P_data[i1 + b_loop_ub * i] = P_data[i1 + P->size[0] * i];
      }
    }
    loop_ub = P->size[0] * P->size[1];
    P->size[0] = b_loop_ub;
    P->size[1] = 2;
    emxEnsureCapacity_real_T(P, loop_ub);
  }
  emxFree_real_T(&b_P);
}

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

/* End of code generation (ocv.c) */
