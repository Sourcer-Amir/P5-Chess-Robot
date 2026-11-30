/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * interp2.c
 *
 * Code generation for function 'interp2'
 *
 */

/* Include files */
#include "interp2.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include "omp.h"
#include <math.h>

/* Function Definitions */
void interp2_local(const float V[2742336], const emxArray_real32_T *Xq,
                   const emxArray_real32_T *Yq, emxArray_real32_T *Vq)
{
  const float *Xq_data;
  const float *Yq_data;
  float qx1;
  float qx2;
  float rx;
  float ry;
  float *Vq_data;
  int i;
  int ix;
  int iy;
  int k;
  int qx1_tmp_tmp;
  Yq_data = Yq->data;
  Xq_data = Xq->data;
  i = Vq->size[0] * Vq->size[1];
  Vq->size[0] = 800;
  Vq->size[1] = 800;
  emxEnsureCapacity_real32_T(Vq, i);
  Vq_data = Vq->data;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        ix, iy, qx1, qx2, ry, rx, qx1_tmp_tmp)

  for (k = 0; k < 640000; k++) {
    if ((Xq_data[k] >= 1.0F) && (Xq_data[k] <= 2208.0F) &&
        (Yq_data[k] >= 1.0F) && (Yq_data[k] <= 1242.0F)) {
      if (Xq_data[k] <= 1.0F) {
        ix = 1;
      } else if ((int)ceilf(Xq_data[k]) <= 2207) {
        ix = (int)floorf(Xq_data[k]);
      } else {
        ix = 2207;
      }
      if (Yq_data[k] <= 1.0F) {
        iy = 1;
      } else if ((int)ceilf(Yq_data[k]) <= 1241) {
        iy = (int)floorf(Yq_data[k]);
      } else {
        iy = 1241;
      }
      if (Xq_data[k] == ix) {
        ix = iy + 1242 * (ix - 1);
        qx1 = V[ix - 1];
        qx2 = V[ix];
      } else if (Xq_data[k] == (float)ix + 1.0F) {
        ix = iy + 1242 * ix;
        qx1 = V[ix - 1];
        qx2 = V[ix];
      } else {
        rx = (Xq_data[k] - (float)ix) / (((float)ix + 1.0F) - (float)ix);
        qx1_tmp_tmp = iy + 1242 * (ix - 1);
        qx1 = V[qx1_tmp_tmp - 1];
        ix = iy + 1242 * ix;
        ry = V[ix - 1];
        if (!(qx1 == ry)) {
          qx1 = (1.0F - rx) * qx1 + rx * ry;
        }
        qx2 = V[qx1_tmp_tmp];
        ry = V[ix];
        if (!(qx2 == ry)) {
          qx2 = (1.0F - rx) * qx2 + rx * ry;
        }
      }
      if ((Yq_data[k] == iy) || (qx1 == qx2)) {
        Vq_data[k] = qx1;
      } else if (Yq_data[k] == (float)iy + 1.0F) {
        Vq_data[k] = qx2;
      } else {
        ry = (Yq_data[k] - (float)iy) / (((float)iy + 1.0F) - (float)iy);
        Vq_data[k] = (1.0F - ry) * qx1 + ry * qx2;
      }
    } else {
      Vq_data[k] = 0.0F;
    }
  }
}

/* End of code generation (interp2.c) */
