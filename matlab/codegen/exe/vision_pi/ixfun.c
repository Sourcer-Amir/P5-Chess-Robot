/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ixfun.c
 *
 * Code generation for function 'ixfun'
 *
 */

/* Include files */
#include "ixfun.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
void expand_max(const emxArray_uint8_T *a, const emxArray_uint8_T *b,
                emxArray_uint8_T *c)
{
  int b_k;
  int i;
  int k;
  short csz_idx_0;
  short csz_idx_1;
  const unsigned char *a_data;
  const unsigned char *b_data;
  unsigned char *c_data;
  b_data = b->data;
  a_data = a->data;
  if (b->size[0] == 1) {
    csz_idx_0 = (short)a->size[0];
  } else if (a->size[0] == 1) {
    csz_idx_0 = (short)b->size[0];
  } else if (a->size[0] <= b->size[0]) {
    csz_idx_0 = (short)a->size[0];
  } else {
    csz_idx_0 = (short)b->size[0];
  }
  if (b->size[1] == 1) {
    csz_idx_1 = (short)a->size[1];
  } else if (a->size[1] == 1) {
    csz_idx_1 = (short)b->size[1];
  } else if (a->size[1] <= b->size[1]) {
    csz_idx_1 = (short)a->size[1];
  } else {
    csz_idx_1 = (short)b->size[1];
  }
  i = c->size[0] * c->size[1];
  c->size[0] = csz_idx_0;
  c->size[1] = csz_idx_1;
  emxEnsureCapacity_uint8_T(c, i);
  c_data = c->data;
  if ((csz_idx_0 != 0) && (csz_idx_1 != 0)) {
    bool b1;
    bool b2;
    bool b3;
    bool b_b;
    b_b = (a->size[1] != 1);
    b1 = (b->size[1] != 1);
    i = csz_idx_1;
    b2 = (a->size[0] != 1);
    b3 = (b->size[0] != 1);
    for (k = 0; k < i; k++) {
      int i1;
      int varargin_2;
      int varargin_3;
      varargin_2 = b_b * k;
      varargin_3 = b1 * k;
      i1 = c->size[0];
      for (b_k = 0; b_k < i1; b_k++) {
        unsigned char u0;
        unsigned char u1;
        u0 = a_data[b2 * b_k + a->size[0] * varargin_2];
        u1 = b_data[b3 * b_k + b->size[0] * varargin_3];
        if (u0 >= u1) {
          u1 = u0;
        }
        c_data[b_k + c->size[0] * k] = u1;
      }
    }
  }
}

void expand_min(const emxArray_uint8_T *a, const emxArray_uint8_T *b,
                emxArray_uint8_T *c)
{
  int b_k;
  int i;
  int k;
  short csz_idx_0;
  short csz_idx_1;
  const unsigned char *a_data;
  const unsigned char *b_data;
  unsigned char *c_data;
  b_data = b->data;
  a_data = a->data;
  if (b->size[0] == 1) {
    csz_idx_0 = (short)a->size[0];
  } else if (a->size[0] == 1) {
    csz_idx_0 = (short)b->size[0];
  } else if (a->size[0] <= b->size[0]) {
    csz_idx_0 = (short)a->size[0];
  } else {
    csz_idx_0 = (short)b->size[0];
  }
  if (b->size[1] == 1) {
    csz_idx_1 = (short)a->size[1];
  } else if (a->size[1] == 1) {
    csz_idx_1 = (short)b->size[1];
  } else if (a->size[1] <= b->size[1]) {
    csz_idx_1 = (short)a->size[1];
  } else {
    csz_idx_1 = (short)b->size[1];
  }
  i = c->size[0] * c->size[1];
  c->size[0] = csz_idx_0;
  c->size[1] = csz_idx_1;
  emxEnsureCapacity_uint8_T(c, i);
  c_data = c->data;
  if ((csz_idx_0 != 0) && (csz_idx_1 != 0)) {
    bool b1;
    bool b2;
    bool b3;
    bool b_b;
    b_b = (a->size[1] != 1);
    b1 = (b->size[1] != 1);
    i = csz_idx_1;
    b2 = (a->size[0] != 1);
    b3 = (b->size[0] != 1);
    for (k = 0; k < i; k++) {
      int i1;
      int varargin_2;
      int varargin_3;
      varargin_2 = b_b * k;
      varargin_3 = b1 * k;
      i1 = c->size[0];
      for (b_k = 0; b_k < i1; b_k++) {
        unsigned char u0;
        unsigned char u1;
        u0 = a_data[b2 * b_k + a->size[0] * varargin_2];
        u1 = b_data[b3 * b_k + b->size[0] * varargin_3];
        if (u0 <= u1) {
          u1 = u0;
        }
        c_data[b_k + c->size[0] * k] = u1;
      }
    }
  }
}

/* End of code generation (ixfun.c) */
