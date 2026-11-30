/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * minOrMax.c
 *
 * Code generation for function 'minOrMax'
 *
 */

/* Include files */
#include "minOrMax.h"
#include "ixfun.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
double b_maximum(const double x[4])
{
  double ex;
  int b_k;
  int idx;
  if (!rtIsNaN(x[0])) {
    idx = 1;
  } else {
    int k;
    bool exitg1;
    idx = 0;
    k = 2;
    exitg1 = false;
    while (!exitg1 && (k < 5)) {
      if (!rtIsNaN(x[k - 1])) {
        idx = k;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }
  if (idx == 0) {
    ex = x[0];
  } else {
    ex = x[idx - 1];
    for (b_k = idx + 1; b_k < 5; b_k++) {
      double d;
      d = x[b_k - 1];
      if (ex < d) {
        ex = d;
      }
    }
  }
  return ex;
}

void b_maximum2(const emxArray_int16_T *x, const emxArray_int16_T *y,
                emxArray_int16_T *ex)
{
  int i;
  int k;
  const short *x_data;
  const short *y_data;
  short *ex_data;
  y_data = y->data;
  x_data = x->data;
  i = ex->size[0] * ex->size[1];
  ex->size[0] = 800;
  ex->size[1] = 800;
  emxEnsureCapacity_int16_T(ex, i);
  ex_data = ex->data;
  for (k = 0; k < 640000; k++) {
    short u0;
    short u1;
    u0 = x_data[k];
    u1 = y_data[k];
    if (u0 >= u1) {
      u1 = u0;
    }
    ex_data[k] = u1;
  }
}

double b_minimum(const double x[4])
{
  double ex;
  int b_k;
  int idx;
  if (!rtIsNaN(x[0])) {
    idx = 1;
  } else {
    int k;
    bool exitg1;
    idx = 0;
    k = 2;
    exitg1 = false;
    while (!exitg1 && (k < 5)) {
      if (!rtIsNaN(x[k - 1])) {
        idx = k;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }
  if (idx == 0) {
    ex = x[0];
  } else {
    ex = x[idx - 1];
    for (b_k = idx + 1; b_k < 5; b_k++) {
      double d;
      d = x[b_k - 1];
      if (ex > d) {
        ex = d;
      }
    }
  }
  return ex;
}

double c_maximum(const double x[8])
{
  double ex;
  int b_k;
  int idx;
  if (!rtIsNaN(x[0])) {
    idx = 1;
  } else {
    int k;
    bool exitg1;
    idx = 0;
    k = 2;
    exitg1 = false;
    while (!exitg1 && (k < 9)) {
      if (!rtIsNaN(x[k - 1])) {
        idx = k;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }
  if (idx == 0) {
    ex = x[0];
  } else {
    ex = x[idx - 1];
    for (b_k = idx + 1; b_k < 9; b_k++) {
      double d;
      d = x[b_k - 1];
      if (ex < d) {
        ex = d;
      }
    }
  }
  return ex;
}

double c_minimum(const emxArray_real_T *x)
{
  const double *x_data;
  double ex;
  int b_k;
  int last;
  x_data = x->data;
  last = x->size[0];
  if (x->size[0] <= 2) {
    if (x->size[0] == 1) {
      ex = x_data[0];
    } else {
      ex = x_data[x->size[0] - 1];
      if (!(x_data[0] > ex) && (!rtIsNaN(x_data[0]) || rtIsNaN(ex))) {
        ex = x_data[0];
      }
    }
  } else {
    int idx;
    if (!rtIsNaN(x_data[0])) {
      idx = 1;
    } else {
      int k;
      bool exitg1;
      idx = 0;
      k = 2;
      exitg1 = false;
      while (!exitg1 && (k <= last)) {
        if (!rtIsNaN(x_data[k - 1])) {
          idx = k;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (idx == 0) {
      ex = x_data[0];
    } else {
      ex = x_data[idx - 1];
      for (b_k = idx + 1; b_k <= last; b_k++) {
        double d;
        d = x_data[b_k - 1];
        if (ex > d) {
          ex = d;
        }
      }
    }
  }
  return ex;
}

double d_maximum(const emxArray_real_T *x)
{
  const double *x_data;
  double ex;
  int b_k;
  int last;
  x_data = x->data;
  last = x->size[0];
  if (x->size[0] <= 2) {
    if (x->size[0] == 1) {
      ex = x_data[0];
    } else {
      ex = x_data[x->size[0] - 1];
      if (!(x_data[0] < ex) && (!rtIsNaN(x_data[0]) || rtIsNaN(ex))) {
        ex = x_data[0];
      }
    }
  } else {
    int idx;
    if (!rtIsNaN(x_data[0])) {
      idx = 1;
    } else {
      int k;
      bool exitg1;
      idx = 0;
      k = 2;
      exitg1 = false;
      while (!exitg1 && (k <= last)) {
        if (!rtIsNaN(x_data[k - 1])) {
          idx = k;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (idx == 0) {
      ex = x_data[0];
    } else {
      ex = x_data[idx - 1];
      for (b_k = idx + 1; b_k <= last; b_k++) {
        double d;
        d = x_data[b_k - 1];
        if (ex < d) {
          ex = d;
        }
      }
    }
  }
  return ex;
}

double e_maximum(const emxArray_real_T *x, int *idx)
{
  const double *x_data;
  double ex;
  int b_k;
  int last;
  x_data = x->data;
  last = x->size[0];
  if (x->size[0] <= 2) {
    if (x->size[0] == 1) {
      ex = x_data[0];
      *idx = 1;
    } else {
      ex = x_data[x->size[0] - 1];
      if ((x_data[0] < ex) || (rtIsNaN(x_data[0]) && !rtIsNaN(ex))) {
        *idx = x->size[0];
      } else {
        ex = x_data[0];
        *idx = 1;
      }
    }
  } else {
    int b_idx;
    if (!rtIsNaN(x_data[0])) {
      b_idx = 1;
    } else {
      int k;
      bool exitg1;
      b_idx = 0;
      k = 2;
      exitg1 = false;
      while (!exitg1 && (k <= last)) {
        if (!rtIsNaN(x_data[k - 1])) {
          b_idx = k;
          exitg1 = true;
        } else {
          k++;
        }
      }
    }
    if (b_idx == 0) {
      ex = x_data[0];
      *idx = 1;
    } else {
      ex = x_data[b_idx - 1];
      *idx = b_idx;
      for (b_k = b_idx + 1; b_k <= last; b_k++) {
        double d;
        d = x_data[b_k - 1];
        if (ex < d) {
          ex = d;
          *idx = b_k;
        }
      }
    }
  }
  return ex;
}

double maximum(const double x[4], int *idx)
{
  double ex;
  int b_idx;
  int b_k;
  if (!rtIsNaN(x[0])) {
    b_idx = 1;
  } else {
    int k;
    bool exitg1;
    b_idx = 0;
    k = 2;
    exitg1 = false;
    while (!exitg1 && (k < 5)) {
      if (!rtIsNaN(x[k - 1])) {
        b_idx = k;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }
  if (b_idx == 0) {
    ex = x[0];
    *idx = 1;
  } else {
    ex = x[b_idx - 1];
    *idx = b_idx;
    for (b_k = b_idx + 1; b_k < 5; b_k++) {
      double d;
      d = x[b_k - 1];
      if (ex < d) {
        ex = d;
        *idx = b_k;
      }
    }
  }
  return ex;
}

void maximum2(const emxArray_uint8_T *x, const emxArray_uint8_T *y,
              emxArray_uint8_T *ex)
{
  int i;
  const unsigned char *x_data;
  const unsigned char *y_data;
  unsigned char *ex_data;
  y_data = y->data;
  x_data = x->data;
  if ((x->size[0] == y->size[0]) && (x->size[1] == y->size[1])) {
    int loop_ub;
    loop_ub = ex->size[0] * ex->size[1];
    ex->size[0] = x->size[0];
    ex->size[1] = x->size[1];
    emxEnsureCapacity_uint8_T(ex, loop_ub);
    ex_data = ex->data;
    loop_ub = x->size[0] * x->size[1];
    for (i = 0; i < loop_ub; i++) {
      unsigned char varargin_1;
      unsigned char varargin_2;
      varargin_1 = x_data[i];
      varargin_2 = y_data[i];
      if (varargin_1 >= varargin_2) {
        varargin_2 = varargin_1;
      }
      ex_data[i] = varargin_2;
    }
  } else {
    expand_max(x, y, ex);
  }
}

double minimum(const double x[4], int *idx)
{
  double ex;
  int b_idx;
  int b_k;
  if (!rtIsNaN(x[0])) {
    b_idx = 1;
  } else {
    int k;
    bool exitg1;
    b_idx = 0;
    k = 2;
    exitg1 = false;
    while (!exitg1 && (k < 5)) {
      if (!rtIsNaN(x[k - 1])) {
        b_idx = k;
        exitg1 = true;
      } else {
        k++;
      }
    }
  }
  if (b_idx == 0) {
    ex = x[0];
    *idx = 1;
  } else {
    ex = x[b_idx - 1];
    *idx = b_idx;
    for (b_k = b_idx + 1; b_k < 5; b_k++) {
      double d;
      d = x[b_k - 1];
      if (ex > d) {
        ex = d;
        *idx = b_k;
      }
    }
  }
  return ex;
}

void minimum2(const emxArray_uint8_T *x, const emxArray_uint8_T *y,
              emxArray_uint8_T *ex)
{
  int i;
  const unsigned char *x_data;
  const unsigned char *y_data;
  unsigned char *ex_data;
  y_data = y->data;
  x_data = x->data;
  if ((x->size[0] == y->size[0]) && (x->size[1] == y->size[1])) {
    int loop_ub;
    loop_ub = ex->size[0] * ex->size[1];
    ex->size[0] = x->size[0];
    ex->size[1] = x->size[1];
    emxEnsureCapacity_uint8_T(ex, loop_ub);
    ex_data = ex->data;
    loop_ub = x->size[0] * x->size[1];
    for (i = 0; i < loop_ub; i++) {
      unsigned char varargin_1;
      unsigned char varargin_2;
      varargin_1 = x_data[i];
      varargin_2 = y_data[i];
      if (varargin_1 <= varargin_2) {
        varargin_2 = varargin_1;
      }
      ex_data[i] = varargin_2;
    }
  } else {
    expand_min(x, y, ex);
  }
}

/* End of code generation (minOrMax.c) */
