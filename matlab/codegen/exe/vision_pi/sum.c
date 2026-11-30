/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sum.c
 *
 * Code generation for function 'sum'
 *
 */

/* Include files */
#include "sum.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
double b_sum(const emxArray_real_T *x)
{
  const double *x_data;
  double y;
  int b_k;
  int k;
  x_data = x->data;
  if (x->size[0] == 0) {
    y = 0.0;
  } else {
    int firstBlockLength;
    int lastBlockLength;
    int nblocks;
    if (x->size[0] <= 1024) {
      firstBlockLength = x->size[0];
      lastBlockLength = 0;
      nblocks = 1;
    } else {
      firstBlockLength = 1024;
      nblocks = (int)((unsigned int)x->size[0] >> 10);
      lastBlockLength = x->size[0] - (nblocks << 10);
      if (lastBlockLength > 0) {
        nblocks++;
      } else {
        lastBlockLength = 1024;
      }
    }
    y = x_data[0];
    for (k = 2; k <= firstBlockLength; k++) {
      y += x_data[k - 1];
    }
    for (k = 2; k <= nblocks; k++) {
      double bsum;
      int hi;
      firstBlockLength = (k - 1) << 10;
      bsum = x_data[firstBlockLength];
      if (k == nblocks) {
        hi = lastBlockLength;
      } else {
        hi = 1024;
      }
      for (b_k = 2; b_k <= hi; b_k++) {
        bsum += x_data[(firstBlockLength + b_k) - 1];
      }
      y += bsum;
    }
  }
  return y;
}

void c_sum(const emxArray_real32_T *x, emxArray_real32_T *y)
{
  const float *x_data;
  float *y_data;
  int k;
  int xi;
  x_data = x->data;
  if ((x->size[1] == 0) || (x->size[3] == 0)) {
    int xpageoffset;
    short sz[5];
    for (xi = 0; xi < 5; xi++) {
      sz[xi] = (short)x->size[xi];
    }
    xpageoffset =
        y->size[0] * y->size[1] * y->size[2] * y->size[3] * y->size[4];
    y->size[0] = 1;
    y->size[1] = sz[1];
    y->size[2] = 8;
    y->size[3] = sz[3];
    y->size[4] = 3;
    emxEnsureCapacity_real32_T(y, xpageoffset);
    y_data = y->data;
    xpageoffset = (sz[1] << 3) * sz[3] * 3;
    for (xi = 0; xi < xpageoffset; xi++) {
      y_data[xi] = 0.0F;
    }
  } else {
    int npages;
    int xpageoffset;
    short sz[5];
    npages = (x->size[1] << 3) * x->size[3] * 3;
    for (xi = 0; xi < 5; xi++) {
      sz[xi] = (short)x->size[xi];
    }
    xpageoffset =
        y->size[0] * y->size[1] * y->size[2] * y->size[3] * y->size[4];
    y->size[0] = 1;
    y->size[1] = sz[1];
    y->size[2] = 8;
    y->size[3] = sz[3];
    y->size[4] = 3;
    emxEnsureCapacity_real32_T(y, xpageoffset);
    y_data = y->data;
    for (xi = 0; xi < npages; xi++) {
      xpageoffset = xi << 3;
      y_data[xi] = x_data[xpageoffset];
      for (k = 0; k < 7; k++) {
        y_data[xi] += x_data[(xpageoffset + k) + 1];
      }
    }
  }
}

void d_sum(const emxArray_real32_T *x, emxArray_real32_T *y)
{
  const float *x_data;
  float *y_data;
  int b_xj;
  int xi;
  int xj;
  x_data = x->data;
  if ((x->size[1] == 0) || (x->size[3] == 0)) {
    int xoffset;
    short sz[5];
    for (xj = 0; xj < 5; xj++) {
      sz[xj] = (short)x->size[xj];
    }
    xoffset = y->size[0] * y->size[1] * y->size[2] * y->size[3] * y->size[4];
    y->size[0] = 1;
    y->size[1] = sz[1];
    y->size[2] = 1;
    y->size[3] = sz[3];
    y->size[4] = 3;
    emxEnsureCapacity_real32_T(y, xoffset);
    y_data = y->data;
    xoffset = sz[1] * sz[3] * 3;
    for (xj = 0; xj < xoffset; xj++) {
      y_data[xj] = 0.0F;
    }
  } else {
    int i;
    int pagesize;
    int vstride;
    int xoffset;
    short sz[5];
    vstride = x->size[1];
    pagesize = x->size[1] << 3;
    i = x->size[3] * 3;
    for (xj = 0; xj < 5; xj++) {
      sz[xj] = (short)x->size[xj];
    }
    xoffset = y->size[0] * y->size[1] * y->size[2] * y->size[3] * y->size[4];
    y->size[0] = 1;
    y->size[1] = sz[1];
    y->size[2] = 1;
    y->size[3] = sz[3];
    y->size[4] = 3;
    emxEnsureCapacity_real32_T(y, xoffset);
    y_data = y->data;
    for (xi = 0; xi < i; xi++) {
      int xpageoffset;
      int ypageoffset;
      xpageoffset = xi * pagesize;
      ypageoffset = xi * vstride;
      for (xj = 0; xj < vstride; xj++) {
        y_data[ypageoffset + xj] = x_data[xpageoffset + xj];
      }
      for (xj = 0; xj < 7; xj++) {
        xoffset = xpageoffset + (xj + 1) * vstride;
        for (b_xj = 0; b_xj < vstride; b_xj++) {
          int iy;
          iy = ypageoffset + b_xj;
          y_data[iy] += x_data[xoffset + b_xj];
        }
      }
    }
  }
}

void sum(const emxArray_real_T *x, emxArray_real_T *y)
{
  const double *x_data;
  double *y_data;
  int xj;
  x_data = x->data;
  if (x->size[0] == 0) {
    y->size[0] = 0;
  } else {
    int i;
    int vstride;
    vstride = x->size[0];
    i = y->size[0];
    y->size[0] = x->size[0];
    emxEnsureCapacity_real_T(y, i);
    y_data = y->data;
    for (xj = 0; xj < vstride; xj++) {
      y_data[xj] = x_data[xj] + x_data[vstride + xj];
    }
  }
}

/* End of code generation (sum.c) */
