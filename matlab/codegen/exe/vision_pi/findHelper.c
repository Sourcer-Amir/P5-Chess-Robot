/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * findHelper.c
 *
 * Code generation for function 'findHelper'
 *
 */

/* Include files */
#include "findHelper.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
int b_findHelper(const bool x_data[], int x_size, int i_data[])
{
  emxArray_int16_T *i;
  int b_i;
  int i_size;
  int ii;
  int numFound;
  short *b_i_data;
  bool exitg1;
  i_size = (x_size >= 1);
  numFound = 0;
  ii = 0;
  exitg1 = false;
  while (!exitg1 && (ii <= x_size - 1)) {
    if (x_data[ii]) {
      numFound = 1;
      i_data[0] = ii + 1;
      exitg1 = true;
    } else {
      ii++;
    }
  }
  emxInit_int16_T(&i, 1);
  ii = i->size[0];
  i->size[0] = i_size;
  emxEnsureCapacity_int16_T(i, ii);
  b_i_data = i->data;
  for (b_i = 0; b_i < i_size; b_i++) {
    b_i_data[0] = (short)i_data[0];
  }
  if ((i_size == 1) && (numFound == 0)) {
    i->size[0] = 0;
  } else {
    ii = i->size[0];
    i->size[0] = (numFound >= 1);
    emxEnsureCapacity_int16_T(i, ii);
    b_i_data = i->data;
  }
  ii = i->size[0];
  i_size = i->size[0];
  for (b_i = 0; b_i < ii; b_i++) {
    i_data[0] = b_i_data[0];
  }
  emxFree_int16_T(&i);
  return i_size;
}

void c_findHelper(const bool x_data[], const int x_size[2], int i_data[],
                  int i_size[2])
{
  int ii;
  int numFound;
  bool exitg1;
  numFound = 0;
  i_size[0] = 1;
  ii = 0;
  exitg1 = false;
  while (!exitg1 && (ii <= x_size[1] - 1)) {
    if (x_data[ii]) {
      numFound = 1;
      i_data[0] = ii + 1;
      exitg1 = true;
    } else {
      ii++;
    }
  }
  if ((x_size[1] >= 1) && (numFound == 0)) {
    i_size[0] = 1;
    i_size[1] = 0;
  } else {
    i_size[1] = (numFound >= 1);
  }
}

void d_findHelper(const bool x[2742336], emxArray_int32_T *i)
{
  int idx;
  int ii;
  int *i_data;
  bool exitg1;
  idx = 0;
  ii = i->size[0];
  i->size[0] = 2742336;
  emxEnsureCapacity_int32_T(i, ii);
  i_data = i->data;
  ii = 0;
  exitg1 = false;
  while (!exitg1 && (ii < 2742336)) {
    if (x[ii]) {
      idx++;
      i_data[idx - 1] = ii + 1;
      if (idx >= 2742336) {
        exitg1 = true;
      } else {
        ii++;
      }
    } else {
      ii++;
    }
  }
  ii = i->size[0];
  if (idx < 1) {
    i->size[0] = 0;
  } else {
    i->size[0] = idx;
  }
  emxEnsureCapacity_int32_T(i, ii);
}

int e_findHelper(const bool x[1242], int i_data[])
{
  int i_size;
  int ii;
  bool exitg1;
  i_size = 0;
  ii = 0;
  exitg1 = false;
  while (!exitg1 && (ii < 1242)) {
    if (x[ii]) {
      i_size = 1;
      i_data[0] = ii + 1;
      exitg1 = true;
    } else {
      ii++;
    }
  }
  if (i_size == 0) {
    i_size = 0;
  } else {
    ii = i_data[0];
    i_size = 1;
    i_data[0] = ii;
  }
  return i_size;
}

void f_findHelper(const bool x[2208], int i_data[], int i_size[2])
{
  int ii;
  int numFound;
  bool exitg1;
  numFound = 0;
  ii = 0;
  exitg1 = false;
  while (!exitg1 && (ii < 2208)) {
    if (x[ii]) {
      numFound = 1;
      i_data[0] = ii + 1;
      exitg1 = true;
    } else {
      ii++;
    }
  }
  if (numFound == 0) {
    i_size[0] = 1;
    i_size[1] = 0;
  } else {
    numFound = i_data[0];
    i_size[0] = 1;
    i_size[1] = 1;
    i_data[0] = numFound;
  }
}

void findHelper(const emxArray_boolean_T *x, emxArray_int32_T *i)
{
  int idx;
  int ii;
  int nx;
  int *i_data;
  const bool *x_data;
  bool exitg1;
  x_data = x->data;
  nx = x->size[0] * x->size[1];
  idx = 0;
  ii = i->size[0];
  i->size[0] = nx;
  emxEnsureCapacity_int32_T(i, ii);
  i_data = i->data;
  ii = 0;
  exitg1 = false;
  while (!exitg1 && (ii <= nx - 1)) {
    if (x_data[ii]) {
      idx++;
      i_data[idx - 1] = ii + 1;
      if (idx >= nx) {
        exitg1 = true;
      } else {
        ii++;
      }
    } else {
      ii++;
    }
  }
  if ((nx == 1) && (idx == 0)) {
    i->size[0] = 0;
  } else {
    ii = i->size[0];
    if (idx < 1) {
      i->size[0] = 0;
    } else {
      i->size[0] = idx;
    }
    emxEnsureCapacity_int32_T(i, ii);
  }
}

int g_findHelper(const bool x[511], int i_data[])
{
  int i_size;
  int ii;
  bool exitg1;
  i_size = 0;
  ii = 0;
  exitg1 = false;
  while (!exitg1 && (ii < 511)) {
    if (x[ii]) {
      i_size = 1;
      i_data[0] = ii + 1;
      exitg1 = true;
    } else {
      ii++;
    }
  }
  if (i_size == 0) {
    i_size = 0;
  } else {
    ii = i_data[0];
    i_size = 1;
    i_data[0] = ii;
  }
  return i_size;
}

void h_findHelper(const emxArray_boolean_T *x, emxArray_int32_T *i,
                  emxArray_int32_T *j)
{
  int idx;
  int ii;
  int jj;
  int *i_data;
  int *j_data;
  const bool *x_data;
  bool exitg1;
  x_data = x->data;
  idx = 0;
  ii = i->size[0];
  i->size[0] = 640000;
  emxEnsureCapacity_int32_T(i, ii);
  i_data = i->data;
  ii = j->size[0];
  j->size[0] = 640000;
  emxEnsureCapacity_int32_T(j, ii);
  j_data = j->data;
  ii = 1;
  jj = 1;
  exitg1 = false;
  while (!exitg1 && (jj <= 800)) {
    bool guard1;
    guard1 = false;
    if (x_data[(ii + 800 * (jj - 1)) - 1]) {
      idx++;
      i_data[idx - 1] = ii;
      j_data[idx - 1] = jj;
      if (idx >= 640000) {
        exitg1 = true;
      } else {
        guard1 = true;
      }
    } else {
      guard1 = true;
    }
    if (guard1) {
      ii++;
      if (ii > 800) {
        ii = 1;
        jj++;
      }
    }
  }
  if (idx < 1) {
    idx = 0;
  }
  ii = i->size[0];
  i->size[0] = idx;
  emxEnsureCapacity_int32_T(i, ii);
  ii = j->size[0];
  j->size[0] = idx;
  emxEnsureCapacity_int32_T(j, ii);
}

/* End of code generation (findHelper.c) */
