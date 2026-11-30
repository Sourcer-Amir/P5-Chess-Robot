/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv_centroide.c
 *
 * Code generation for function 'ocv_centroide'
 *
 */

/* Include files */
#include "ocv_centroide.h"
#include "rt_nonfinite.h"
#include "sum.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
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

/* End of code generation (ocv_centroide.c) */
