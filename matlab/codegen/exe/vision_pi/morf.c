/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * morf.c
 *
 * Code generation for function 'morf'
 *
 */

/* Include files */
#include "morf.h"
#include "rt_nonfinite.h"
#include "useConstantDim.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <string.h>

/* Variable Definitions */
static const bool bv[25] = {false, true,  true,  true, false, false, true,
                            true,  true,  false, true, true,  true,  true,
                            true,  false, true,  true, true,  false, false,
                            true,  true,  true,  false};

/* Function Declarations */
static void b_caja_filas(const emxArray_boolean_T *m, emxArray_boolean_T *out);

static void binary_expand_op_35(emxArray_boolean_T *in1,
                                const emxArray_real32_T *in2, int in3, int in4,
                                int in5);

static void binary_expand_op_36(emxArray_boolean_T *in1,
                                const emxArray_real32_T *in2, int in3, int in4,
                                int in5);

static void binary_expand_op_8(emxArray_boolean_T *in1,
                               const emxArray_real32_T *in2, int in3, int in4,
                               int in5);

static void binary_expand_op_9(emxArray_boolean_T *in1,
                               const emxArray_real32_T *in2, int in3, int in4,
                               int in5);

static void caja_filas(const emxArray_boolean_T *m, emxArray_boolean_T *out);

/* Function Definitions */
static void b_caja_filas(const emxArray_boolean_T *m, emxArray_boolean_T *out)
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

static void caja_filas(const emxArray_boolean_T *m, emxArray_boolean_T *out)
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

void b_morf(emxArray_boolean_T *m)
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
  b_caja_filas(m, b_m);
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

void c_caja_filas(const bool m[2742336], bool erosionar, bool out[2742336])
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

void c_morf(emxArray_boolean_T *m)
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

void caja_columnas(const bool m[2742336], bool erosionar, bool out[2742336])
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

void d_morf(emxArray_boolean_T *m)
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

void e_morf(bool m[2742336])
{
  static bool b_bv[2742336];
  /*  Dilatacion (erosionar = false) o erosion (true) binaria, como cv2.dilate /
   * cv2.erode */
  /*  (ancla al centro). Fuera de la imagen: 0 al dilatar, 1 al erosionar (igual
   * que OpenCV). */
  /*  Elemento rectangular lleno: por filas y columnas con sumas acumuladas (4
   * pasadas). */
  c_caja_filas(m, false, b_bv);
  caja_columnas(b_bv, false, m);
}

void morf(emxArray_boolean_T *m)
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
  caja_filas(m, b_m);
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

/* End of code generation (morf.c) */
