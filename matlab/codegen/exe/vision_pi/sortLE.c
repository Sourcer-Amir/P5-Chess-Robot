/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sortLE.c
 *
 * Code generation for function 'sortLE'
 *
 */

/* Include files */
#include "sortLE.h"
#include "rt_nonfinite.h"
#include "vision_pi_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
bool sortLE(const emxArray_real_T *v, const int dir_data[],
            const int dir_size[2], int idx1, int idx2)
{
  const double *v_data;
  int k;
  bool exitg1;
  bool p;
  v_data = v->data;
  p = true;
  k = 0;
  exitg1 = false;
  while (!exitg1 && (k <= dir_size[1] - 1)) {
    double v1;
    double v2;
    bool isnanv2;
    v1 = v_data[(idx1 + v->size[0] * (dir_data[k] - 1)) - 1];
    v2 = v_data[(idx2 + v->size[0] * (dir_data[k] - 1)) - 1];
    isnanv2 = rtIsNaN(v2);
    if ((v1 == v2) || (rtIsNaN(v1) && isnanv2)) {
      k++;
    } else {
      if (!(v1 <= v2) && !isnanv2) {
        p = false;
      }
      exitg1 = true;
    }
  }
  return p;
}

/* End of code generation (sortLE.c) */
