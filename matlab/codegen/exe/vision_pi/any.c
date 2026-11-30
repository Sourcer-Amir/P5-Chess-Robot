/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * any.c
 *
 * Code generation for function 'any'
 *
 */

/* Include files */
#include "any.h"
#include "rt_nonfinite.h"
#include "vision_pi_types.h"
#include <string.h>

/* Function Definitions */
int any(const emxArray_boolean_T *x, bool y_data[])
{
  int i1;
  int i2;
  int j;
  int vstride;
  int y_size;
  const bool *x_data;
  x_data = x->data;
  y_size = (short)x->size[0];
  vstride = (short)x->size[0];
  if (vstride - 1 >= 0) {
    memset(&y_data[0], 0, (unsigned int)vstride * sizeof(bool));
  }
  vstride = x->size[0];
  i2 = (x->size[1] - 1) * x->size[0];
  i1 = 1;
  for (j = 0; j < vstride; j++) {
    int i1_tmp;
    int ix;
    bool exitg1;
    i1_tmp = i1;
    i1++;
    i2++;
    ix = i1_tmp;
    exitg1 = false;
    while (!exitg1 && ((vstride > 0) && (ix <= i2))) {
      if (x_data[ix - 1]) {
        y_data[i1_tmp - 1] = true;
        exitg1 = true;
      } else {
        ix += vstride;
      }
    }
  }
  return y_size;
}

void b_any(const bool x[2742336], bool y[1242])
{
  int i1;
  int i2;
  int j;
  memset(&y[0], 0, 1242U * sizeof(bool));
  i1 = 1;
  i2 = 2741094;
  for (j = 0; j < 1242; j++) {
    int i1_tmp;
    int ix;
    bool exitg1;
    i1_tmp = i1;
    i1++;
    i2++;
    ix = i1_tmp;
    exitg1 = false;
    while (!exitg1 && (ix <= i2)) {
      if (x[ix - 1]) {
        y[i1_tmp - 1] = true;
        exitg1 = true;
      } else {
        ix += 1242;
      }
    }
  }
}

bool c_any(const bool x[6])
{
  int k;
  bool exitg1;
  bool y;
  y = false;
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k < 6)) {
    if (x[k]) {
      y = true;
      exitg1 = true;
    } else {
      k++;
    }
  }
  return y;
}

void d_any(const emxArray_boolean_T *x, bool y_data[], int y_size[2])
{
  int i1;
  int i2;
  int j;
  int vstride;
  const bool *x_data;
  x_data = x->data;
  y_size[0] = (short)x->size[0];
  y_size[1] = (short)x->size[1];
  vstride = (short)x->size[0] * (short)x->size[1];
  if (vstride - 1 >= 0) {
    memset(&y_data[0], 0, (unsigned int)vstride * sizeof(bool));
  }
  vstride = x->size[0] * x->size[1];
  i2 = vstride << 1;
  i1 = 1;
  for (j = 0; j < vstride; j++) {
    int i1_tmp;
    int ix;
    bool exitg1;
    i1_tmp = i1;
    i1++;
    i2++;
    ix = i1_tmp;
    exitg1 = false;
    while (!exitg1 && ((vstride > 0) && (ix <= i2))) {
      if (x_data[ix - 1]) {
        y_data[i1_tmp - 1] = true;
        exitg1 = true;
      } else {
        ix += vstride;
      }
    }
  }
}

/* End of code generation (any.c) */
