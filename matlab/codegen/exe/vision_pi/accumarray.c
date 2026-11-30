/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * accumarray.c
 *
 * Code generation for function 'accumarray'
 *
 */

/* Include files */
#include "accumarray.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <string.h>

/* Function Definitions */
void accumarray(const emxArray_real_T *subs, const double sz[2],
                emxArray_real_T *A)
{
  emxArray_int32_T *counts;
  const double *subs_data;
  double *A_data;
  int SZ_idx_0;
  int counts_tmp;
  int k;
  int nsubs;
  int *counts_data;
  subs_data = subs->data;
  SZ_idx_0 = (int)sz[0];
  nsubs = subs->size[0];
  emxInit_int32_T(&counts, 1);
  counts_tmp = counts->size[0];
  counts->size[0] = SZ_idx_0;
  emxEnsureCapacity_int32_T(counts, counts_tmp);
  counts_data = counts->data;
  for (k = 0; k < SZ_idx_0; k++) {
    counts_data[k] = 0;
  }
  for (k = 0; k < nsubs; k++) {
    counts_tmp = (int)subs_data[k] - 1;
    counts_data[counts_tmp]++;
  }
  counts_tmp = A->size[0];
  A->size[0] = SZ_idx_0;
  emxEnsureCapacity_real_T(A, counts_tmp);
  A_data = A->data;
  for (k = 0; k < SZ_idx_0; k++) {
    if (counts_data[k] == 0) {
      A_data[k] = 0.0;
    } else {
      A_data[k] = counts_data[k];
    }
  }
  emxFree_int32_T(&counts);
}

void b_accumarray(const emxArray_real_T *subs, double A[511])
{
  const double *subs_data;
  int counts[511];
  int k;
  subs_data = subs->data;
  memset(&counts[0], 0, 511U * sizeof(int));
  for (k = 0; k < 640000; k++) {
    int counts_tmp;
    counts_tmp = (int)subs_data[k] - 1;
    counts[counts_tmp]++;
  }
  for (k = 0; k < 511; k++) {
    if (counts[k] == 0) {
      A[k] = 0.0;
    } else {
      A[k] = counts[k];
    }
  }
}

/* End of code generation (accumarray.c) */
