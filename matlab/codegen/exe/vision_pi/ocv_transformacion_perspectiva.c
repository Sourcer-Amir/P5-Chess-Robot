/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv_transformacion_perspectiva.c
 *
 * Code generation for function 'ocv_transformacion_perspectiva'
 *
 */

/* Include files */
#include "ocv_transformacion_perspectiva.h"
#include "mldivide.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void ocv_transformacion_perspectiva(const double src[8], double M[9])
{
  double A[64];
  double b[8];
  double A_tmp;
  double b_A_tmp;
  /*  cv2.getPerspectiveTransform: homografia 3x3 que lleva 4 puntos src a 4
   * puntos dst (filas [x y]). */
  A[0] = src[0];
  A[8] = src[4];
  A[16] = 1.0;
  A[24] = 0.0;
  A[32] = 0.0;
  A[40] = 0.0;
  A_tmp = -src[0] * 0.0;
  A[48] = A_tmp;
  b_A_tmp = -src[4] * 0.0;
  A[56] = b_A_tmp;
  A[4] = 0.0;
  A[12] = 0.0;
  A[20] = 0.0;
  A[28] = src[0];
  A[36] = src[4];
  A[44] = 1.0;
  A[52] = A_tmp;
  A[60] = b_A_tmp;
  b[0] = 0.0;
  b[4] = 0.0;
  A[1] = src[1];
  A[9] = src[5];
  A[17] = 1.0;
  A[25] = 0.0;
  A[33] = 0.0;
  A[41] = 0.0;
  A[49] = -src[1] * 799.0;
  A[57] = -src[5] * 799.0;
  A[5] = 0.0;
  A[13] = 0.0;
  A[21] = 0.0;
  A[29] = src[1];
  A[37] = src[5];
  A[45] = 1.0;
  A[53] = -src[1] * 0.0;
  A[61] = -src[5] * 0.0;
  b[1] = 799.0;
  b[5] = 0.0;
  A[2] = src[2];
  A[10] = src[6];
  A[18] = 1.0;
  A[26] = 0.0;
  A[34] = 0.0;
  A[42] = 0.0;
  A_tmp = -src[2] * 799.0;
  A[50] = A_tmp;
  b_A_tmp = -src[6] * 799.0;
  A[58] = b_A_tmp;
  A[6] = 0.0;
  A[14] = 0.0;
  A[22] = 0.0;
  A[30] = src[2];
  A[38] = src[6];
  A[46] = 1.0;
  A[54] = A_tmp;
  A[62] = b_A_tmp;
  b[2] = 799.0;
  b[6] = 799.0;
  A[3] = src[3];
  A[11] = src[7];
  A[19] = 1.0;
  A[27] = 0.0;
  A[35] = 0.0;
  A[43] = 0.0;
  A[51] = -src[3] * 0.0;
  A[59] = -src[7] * 0.0;
  A[7] = 0.0;
  A[15] = 0.0;
  A[23] = 0.0;
  A[31] = src[3];
  A[39] = src[7];
  A[47] = 1.0;
  A[55] = -src[3] * 799.0;
  A[63] = -src[7] * 799.0;
  b[3] = 0.0;
  b[7] = 799.0;
  b_mldivide(A, b);
  M[0] = b[0];
  M[1] = b[3];
  M[3] = b[1];
  M[4] = b[4];
  M[6] = b[2];
  M[7] = b[5];
  M[2] = b[6];
  M[5] = b[7];
  M[8] = 1.0;
}

/* End of code generation (ocv_transformacion_perspectiva.c) */
