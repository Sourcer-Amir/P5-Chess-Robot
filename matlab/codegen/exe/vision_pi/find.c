/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * find.c
 *
 * Code generation for function 'find'
 *
 */

/* Include files */
#include "find.h"
#include "findHelper.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
void binary_expand_op_7(emxArray_int32_T *in1, const short in2[2],
                        const emxArray_uint8_T *in3,
                        const emxArray_uint8_T *in4,
                        const emxArray_uint8_T *in5)
{
  emxArray_boolean_T *r;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_2_0;
  int stride_2_1;
  int stride_3_0;
  int stride_3_1;
  int stride_8_0;
  int stride_8_1;
  const unsigned char *in3_data;
  const unsigned char *in4_data;
  const unsigned char *in5_data;
  bool *r1;
  in5_data = in5->data;
  in4_data = in4->data;
  in3_data = in3->data;
  emxInit_boolean_T(&r, 2);
  if (in4->size[0] == 1) {
    loop_ub = in5->size[0];
  } else {
    loop_ub = in4->size[0];
  }
  if (loop_ub == 1) {
    if (in4->size[0] == 1) {
      stride_2_0 = in3->size[0];
      if (stride_2_0 == 1) {
        if (in4->size[0] == 1) {
          stride_2_0 = in3->size[0];
        } else {
          stride_2_0 = in4->size[0];
        }
        if (stride_2_0 == 1) {
          loop_ub = in2[0];
        } else if (in4->size[0] == 1) {
          loop_ub = in3->size[0];
        } else {
          loop_ub = in4->size[0];
        }
      } else if (in4->size[0] == 1) {
        loop_ub = in3->size[0];
      } else {
        loop_ub = in4->size[0];
      }
    } else {
      loop_ub = in4->size[0];
    }
  }
  if (loop_ub == 1) {
    loop_ub = in2[0];
  }
  stride_2_1 = r->size[0] * r->size[1];
  r->size[0] = loop_ub;
  if (in4->size[1] == 1) {
    b_loop_ub = in5->size[1];
  } else {
    b_loop_ub = in4->size[1];
  }
  if (b_loop_ub == 1) {
    if (in4->size[1] == 1) {
      stride_2_0 = in3->size[1];
      if (stride_2_0 == 1) {
        if (in4->size[1] == 1) {
          stride_2_0 = in3->size[1];
        } else {
          stride_2_0 = in4->size[1];
        }
        if (stride_2_0 == 1) {
          b_loop_ub = in2[1];
        } else if (in4->size[1] == 1) {
          b_loop_ub = in3->size[1];
        } else {
          b_loop_ub = in4->size[1];
        }
      } else if (in4->size[1] == 1) {
        b_loop_ub = in3->size[1];
      } else {
        b_loop_ub = in4->size[1];
      }
    } else {
      b_loop_ub = in4->size[1];
    }
  }
  if (b_loop_ub == 1) {
    b_loop_ub = in2[1];
  }
  r->size[1] = b_loop_ub;
  emxEnsureCapacity_boolean_T(r, stride_2_1);
  r1 = r->data;
  stride_2_0 = (in3->size[0] != 1);
  stride_2_1 = (in3->size[1] != 1);
  stride_3_0 = (in4->size[0] != 1);
  stride_3_1 = (in4->size[1] != 1);
  stride_8_0 = (in5->size[0] != 1);
  stride_8_1 = (in5->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      int i2;
      int i3;
      unsigned char u;
      i2 = i1 * stride_2_0;
      i3 = i * stride_2_1;
      u = in4_data[i1 * stride_3_0 + in4->size[0] * (i * stride_3_1)];
      r1[i1 + r->size[0] * i] =
          (((in3_data[(i2 + in3->size[0] * i3) + in3->size[0] * in3->size[1]] ==
             u) ||
            (in3_data[(i2 + in3->size[0] * i3) +
                      in3->size[0] * in3->size[1] * 2] == u)) &&
           (u >= 40) &&
           (in5_data[i1 * stride_8_0 + in5->size[0] * (i * stride_8_1)] * 255 >=
            69 * u));
    }
  }
  findHelper(r, in1);
  emxFree_boolean_T(&r);
}

/* End of code generation (find.c) */
