/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sort.c
 *
 * Code generation for function 'sort'
 *
 */

/* Include files */
#include "sort.h"
#include "rt_nonfinite.h"
#include "sortIdx.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
void sort(emxArray_real_T *x)
{
  emxArray_int32_T *iidx;
  emxArray_int32_T *iwork;
  emxArray_real_T *vwork;
  double *vwork_data;
  double *x_data;
  int b;
  int b_b;
  int b_k;
  int dim;
  int i;
  int i2;
  int j;
  int k;
  int vstride;
  int *iidx_data;
  int *iwork_data;
  x_data = x->data;
  dim = 2;
  if (x->size[0] != 1) {
    dim = 1;
  }
  if (dim <= 1) {
    i = x->size[0];
  } else {
    i = 1;
  }
  emxInit_real_T(&vwork, 1);
  i2 = vwork->size[0];
  vwork->size[0] = i;
  emxEnsureCapacity_real_T(vwork, i2);
  vwork_data = vwork->data;
  vstride = 1;
  i2 = dim - 2;
  for (k = 0; k <= i2; k++) {
    vstride *= x->size[0];
  }
  emxInit_int32_T(&iidx, 1);
  emxInit_int32_T(&iwork, 1);
  emxInit_real_T(&x, 1);
  for (j = 0; j < vstride; j++) {
    int bLen;
    for (k = 0; k < i; k++) {
      vwork_data[k] = x_data[j + k * vstride];
    }
    bLen = vwork->size[0];
    dim = iidx->size[0];
    iidx->size[0] = vwork->size[0];
    emxEnsureCapacity_int32_T(iidx, dim);
    iidx_data = iidx->data;
    for (k = 0; k < bLen; k++) {
      iidx_data[k] = 0;
    }
    if (vwork->size[0] != 0) {
      double x4[4];
      int idx4[4];
      int i3;
      int ib;
      int nBlocks;
      int offset;
      dim = iwork->size[0];
      iwork->size[0] = vwork->size[0];
      emxEnsureCapacity_int32_T(iwork, dim);
      iwork_data = iwork->data;
      for (k = 0; k < bLen; k++) {
        iwork_data[k] = 0;
      }
      dim = x->size[0];
      x->size[0] = vwork->size[0];
      emxEnsureCapacity_real_T(x, dim);
      x4[0] = 0.0;
      idx4[0] = 0;
      x4[1] = 0.0;
      idx4[1] = 0;
      x4[2] = 0.0;
      idx4[2] = 0;
      x4[3] = 0.0;
      idx4[3] = 0;
      ib = 0;
      for (k = 0; k < bLen; k++) {
        ib++;
        idx4[ib - 1] = k + 1;
        x4[ib - 1] = vwork_data[k];
        if (ib == 4) {
          double d;
          double d1;
          if (x4[0] <= x4[1]) {
            dim = 1;
            i2 = 2;
          } else {
            dim = 2;
            i2 = 1;
          }
          if (x4[2] <= x4[3]) {
            i3 = 3;
            ib = 4;
          } else {
            i3 = 4;
            ib = 3;
          }
          d = x4[dim - 1];
          d1 = x4[i3 - 1];
          if (d <= d1) {
            if (x4[i2 - 1] <= d1) {
              nBlocks = dim;
              offset = i2;
              dim = i3;
              i2 = ib;
            } else if (x4[i2 - 1] <= x4[ib - 1]) {
              nBlocks = dim;
              offset = i3;
              dim = i2;
              i2 = ib;
            } else {
              nBlocks = dim;
              offset = i3;
              dim = ib;
            }
          } else if (d <= x4[ib - 1]) {
            if (x4[i2 - 1] <= x4[ib - 1]) {
              nBlocks = i3;
              offset = dim;
              dim = i2;
              i2 = ib;
            } else {
              nBlocks = i3;
              offset = dim;
              dim = ib;
            }
          } else {
            nBlocks = i3;
            offset = ib;
          }
          iidx_data[k - 3] = idx4[nBlocks - 1];
          iidx_data[k - 2] = idx4[offset - 1];
          iidx_data[k - 1] = idx4[dim - 1];
          iidx_data[k] = idx4[i2 - 1];
          vwork_data[k - 3] = x4[nBlocks - 1];
          vwork_data[k - 2] = x4[offset - 1];
          vwork_data[k - 1] = x4[dim - 1];
          vwork_data[k] = x4[i2 - 1];
          ib = 0;
        }
      }
      if (ib > 0) {
        signed char perm[4];
        perm[1] = 0;
        perm[2] = 0;
        perm[3] = 0;
        if (ib == 1) {
          perm[0] = 1;
        } else if (ib == 2) {
          if (x4[0] <= x4[1]) {
            perm[0] = 1;
            perm[1] = 2;
          } else {
            perm[0] = 2;
            perm[1] = 1;
          }
        } else if (x4[0] <= x4[1]) {
          if (x4[1] <= x4[2]) {
            perm[0] = 1;
            perm[1] = 2;
            perm[2] = 3;
          } else if (x4[0] <= x4[2]) {
            perm[0] = 1;
            perm[1] = 3;
            perm[2] = 2;
          } else {
            perm[0] = 3;
            perm[1] = 1;
            perm[2] = 2;
          }
        } else if (x4[0] <= x4[2]) {
          perm[0] = 2;
          perm[1] = 1;
          perm[2] = 3;
        } else if (x4[1] <= x4[2]) {
          perm[0] = 2;
          perm[1] = 3;
          perm[2] = 1;
        } else {
          perm[0] = 3;
          perm[1] = 2;
          perm[2] = 1;
        }
        dim = (unsigned char)ib;
        for (k = 0; k < dim; k++) {
          i2 = (bLen - ib) + k;
          i3 = perm[k];
          iidx_data[i2] = idx4[i3 - 1];
          vwork_data[i2] = x4[i3 - 1];
        }
      }
      i2 = 2;
      if (vwork->size[0] > 1) {
        if (vwork->size[0] >= 256) {
          nBlocks = vwork->size[0] >> 8;
          for (b = 0; b < nBlocks; b++) {
            double xwork[256];
            int b_iwork[256];
            offset = (b << 8) - 1;
            for (b_b = 0; b_b < 6; b_b++) {
              int bLen2;
              int i1;
              bLen = 1 << (b_b + 2);
              bLen2 = bLen << 1;
              i1 = 256 >> (b_b + 3);
              for (b_k = 0; b_k < i1; b_k++) {
                i2 = (offset + b_k * bLen2) + 1;
                for (k = 0; k < bLen2; k++) {
                  dim = i2 + k;
                  b_iwork[k] = iidx_data[dim];
                  xwork[k] = vwork_data[dim];
                }
                i3 = 0;
                ib = bLen;
                dim = i2 - 1;
                int exitg1;
                do {
                  exitg1 = 0;
                  dim++;
                  if (xwork[i3] <= xwork[ib]) {
                    iidx_data[dim] = b_iwork[i3];
                    vwork_data[dim] = xwork[i3];
                    if (i3 + 1 < bLen) {
                      i3++;
                    } else {
                      exitg1 = 1;
                    }
                  } else {
                    iidx_data[dim] = b_iwork[ib];
                    vwork_data[dim] = xwork[ib];
                    if (ib + 1 < bLen2) {
                      ib++;
                    } else {
                      dim -= i3;
                      for (k = i3 + 1; k <= bLen; k++) {
                        ib = dim + k;
                        iidx_data[ib] = b_iwork[k - 1];
                        vwork_data[ib] = xwork[k - 1];
                      }
                      exitg1 = 1;
                    }
                  }
                } while (exitg1 == 0);
              }
            }
          }
          dim = nBlocks << 8;
          i2 = vwork->size[0] - dim;
          if (i2 > 0) {
            merge_block(iidx, vwork, dim, i2, 2, iwork, x);
          }
          i2 = 8;
        }
        merge_block(iidx, vwork, 0, vwork->size[0], i2, iwork, x);
        vwork_data = vwork->data;
      }
    }
    for (k = 0; k < i; k++) {
      x_data[j + k * vstride] = vwork_data[k];
    }
  }
  emxFree_real_T(&x);
  emxFree_int32_T(&iwork);
  emxFree_int32_T(&iidx);
  emxFree_real_T(&vwork);
}

/* End of code generation (sort.c) */
