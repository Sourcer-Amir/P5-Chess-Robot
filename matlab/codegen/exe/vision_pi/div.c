/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * div.c
 *
 * Code generation for function 'div'
 *
 */

/* Include files */
#include "div.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
void binary_expand_op_10(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3, const emxArray_real_T *in4,
                         const emxArray_real_T *in5, const emxArray_real_T *in6)
{
  const double *in2_data;
  const double *in3_data;
  const double *in4_data;
  const double *in5_data;
  const double *in6_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  int stride_2_0;
  int stride_3_0;
  int stride_4_0;
  in6_data = in6->data;
  in5_data = in5->data;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  if (in6->size[0] == 1) {
    if (in5->size[0] == 1) {
      if (in4->size[0] == 1) {
        stride_0_0 = in3->size[0];
      } else {
        stride_0_0 = in4->size[0];
      }
    } else {
      stride_0_0 = in5->size[0];
    }
    if (stride_0_0 == 1) {
      loop_ub = in2->size[0];
    } else if (in5->size[0] == 1) {
      if (in4->size[0] == 1) {
        loop_ub = in3->size[0];
      } else {
        loop_ub = in4->size[0];
      }
    } else {
      loop_ub = in5->size[0];
    }
  } else {
    loop_ub = in6->size[0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  stride_2_0 = (in4->size[0] != 1);
  stride_3_0 = (in5->size[0] != 1);
  stride_4_0 = (in6->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = (in2_data[i * stride_0_0] -
                   (0.00023685 * (in3_data[i * stride_1_0] +
                                  2.0 * in4_data[i * stride_2_0]) +
                    in5_data[i * stride_3_0])) /
                  in6_data[i * stride_4_0];
  }
}

void binary_expand_op_11(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3, const emxArray_real_T *in4,
                         const emxArray_real_T *in5, const emxArray_real_T *in6)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  const double *in3_data;
  const double *in4_data;
  const double *in5_data;
  const double *in6_data;
  double *b_in2_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  int stride_2_0;
  int stride_3_0;
  int stride_4_0;
  int stride_5_0;
  in6_data = in6->data;
  in5_data = in5->data;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in2, 1);
  if (in6->size[0] == 1) {
    if (in5->size[0] == 1) {
      stride_0_0 = in4->size[0];
    } else {
      stride_0_0 = in5->size[0];
    }
    if (stride_0_0 == 1) {
      if (in3->size[0] == 1) {
        stride_0_0 = in1->size[0];
      } else {
        stride_0_0 = in3->size[0];
      }
    } else if (in5->size[0] == 1) {
      stride_0_0 = in4->size[0];
    } else {
      stride_0_0 = in5->size[0];
    }
    if (stride_0_0 == 1) {
      loop_ub = in2->size[0];
    } else {
      if (in5->size[0] == 1) {
        stride_0_0 = in4->size[0];
      } else {
        stride_0_0 = in5->size[0];
      }
      if (stride_0_0 == 1) {
        if (in3->size[0] == 1) {
          loop_ub = in1->size[0];
        } else {
          loop_ub = in3->size[0];
        }
      } else if (in5->size[0] == 1) {
        loop_ub = in4->size[0];
      } else {
        loop_ub = in5->size[0];
      }
    }
  } else {
    loop_ub = in6->size[0];
  }
  stride_0_0 = b_in2->size[0];
  b_in2->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in1->size[0] != 1);
  stride_2_0 = (in3->size[0] != 1);
  stride_3_0 = (in4->size[0] != 1);
  stride_4_0 = (in5->size[0] != 1);
  stride_5_0 = (in6->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in2_data[i] =
        (in2_data[i * stride_0_0] -
         (0.0004737 * in1_data[i * stride_1_0] * in3_data[i * stride_2_0] +
          -0.000739462 *
              (in4_data[i * stride_3_0] + 2.0 * in5_data[i * stride_4_0]))) /
        in6_data[i * stride_5_0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in2_data[i];
  }
  emxFree_real_T(&b_in2);
}

/* End of code generation (div.c) */
