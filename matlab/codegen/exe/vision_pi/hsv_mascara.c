/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * hsv_mascara.c
 *
 * Code generation for function 'hsv_mascara'
 *
 */

/* Include files */
#include "hsv_mascara.h"
#include "find.h"
#include "findHelper.h"
#include "floor.h"
#include "minOrMax.h"
#include "rt_nonfinite.h"
#include "vision_pi_data.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static void binary_expand_op_1(emxArray_boolean_T *in1, const int in2[2],
                               const emxArray_real_T *in3,
                               const emxArray_real_T *in4,
                               const emxArray_uint8_T *in5);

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

static void binary_expand_op_5(emxArray_real_T *in1,
                               const emxArray_uint8_T *in2,
                               const emxArray_uint8_T *in3,
                               const emxArray_uint8_T *in4);

static void binary_expand_op_6(emxArray_boolean_T *in1, const int in2[2],
                               const emxArray_real_T *in3,
                               const emxArray_uint8_T *in4);

static void minus(emxArray_uint8_T *in1, const emxArray_uint8_T *in2);

/* Function Definitions */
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

void b_hsv_mascara(const unsigned char rgb[8227008], bool m[2742336])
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
  /*  pero mas rapido. Mismas tablas enteras que ocv_hsv (resultado identico bit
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

void c_hsv_mascara(const emxArray_uint8_T *rgb, emxArray_boolean_T *m)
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
  /*  pero mas rapido. Mismas tablas enteras que ocv_hsv (resultado identico bit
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

void hsv_mascara(const emxArray_uint8_T *rgb, emxArray_boolean_T *m)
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
  /*  pero mas rapido. Mismas tablas enteras que ocv_hsv (resultado identico bit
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

/* End of code generation (hsv_mascara.c) */
