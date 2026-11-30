/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * pose_camara.c
 *
 * Code generation for function 'pose_camara'
 *
 */

/* Include files */
#include "pose_camara.h"
#include "all.h"
#include "any.h"
#include "det.h"
#include "diag.h"
#include "eye.h"
#include "mldivide.h"
#include "norm.h"
#include "rt_nonfinite.h"
#include "svd.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
bool pose_camara(const double esq[8], const double K[9], double R[9],
                 double t[3])
{
  static const double y[36] = {
      1.0E-12, 0.0,     0.0, 0.0,     0.0, 0.0,     0.0, 1.0E-12, 0.0,
      0.0,     0.0,     0.0, 0.0,     0.0, 1.0E-12, 0.0, 0.0,     0.0,
      0.0,     0.0,     0.0, 1.0E-12, 0.0, 0.0,     0.0, 0.0,     0.0,
      0.0,     1.0E-12, 0.0, 0.0,     0.0, 0.0,     0.0, 0.0,     1.0E-12};
  static const double X[12] = {0.0,   0.0,   0.0, 234.8, 0.0,   0.0,
                               234.8, 234.8, 0.0, 0.0,   234.8, 0.0};
  double A[64];
  double Y[12];
  double xn[12];
  double Hn[9];
  double Kx[9];
  double V[9];
  double b_r1[9];
  double b[8];
  double b_Y[8];
  double b_xn[8];
  double d[6];
  double r1[3];
  double b_th;
  double lam;
  double r2_idx_0;
  double r2_idx_1;
  double th;
  int b_i;
  int i;
  int it;
  int k;
  int r1_tmp;
  int xn_tmp;
  bool b_bv[9];
  bool exitg1;
  bool ok;
  /*  Pose de la camara con las 4 esquinas del marco (como cv2.solvePnP con
   * SOLVEPNP_IPPE). */
  /*  esq: 4x2 en px (sup-izq, sup-der, inf-der, inf-izq). Devuelve R (3x3) y t
   * (3x1) del */
  /*  marco del tablero a la camara; ok = false si fallo (como cuando solvePnP
   * falla). */
  /*  Se parte de la homografia y se afina con Gauss-Newton */
  /*  minimizando el error de reproyeccion. */
  for (i = 0; i < 4; i++) {
    xn[3 * i] = esq[i];
    xn[3 * i + 1] = esq[i + 4];
    xn[3 * i + 2] = 1.0;
  }
  mldivide(K, xn, Y);
  for (i = 0; i < 3; i++) {
    xn_tmp = i << 2;
    xn[xn_tmp] = Y[i];
    xn[xn_tmp + 1] = Y[i + 3];
    xn[xn_tmp + 2] = Y[i + 6];
    xn[xn_tmp + 3] = Y[i + 9];
  }
  th = xn[8];
  b_th = xn[9];
  r2_idx_0 = xn[10];
  r2_idx_1 = xn[11];
  for (i = 0; i < 2; i++) {
    xn_tmp = i << 2;
    b_xn[xn_tmp] = xn[xn_tmp] / th;
    b_xn[xn_tmp + 1] = xn[xn_tmp + 1] / b_th;
    b_xn[xn_tmp + 2] = xn[xn_tmp + 2] / r2_idx_0;
    b_xn[xn_tmp + 3] = xn[xn_tmp + 3] / r2_idx_1;
  }
  /*  cv2.getPerspectiveTransform: homografia 3x3 que lleva 4 puntos src a 4
   * puntos dst (filas [x y]). */
  A[0] = 0.0;
  A[8] = 0.0;
  A[16] = 1.0;
  A[24] = 0.0;
  A[32] = 0.0;
  A[40] = 0.0;
  th = -0.0 * b_xn[0];
  A[48] = th;
  A[56] = th;
  A[4] = 0.0;
  A[12] = 0.0;
  A[20] = 0.0;
  A[28] = 0.0;
  A[36] = 0.0;
  A[44] = 1.0;
  th = -0.0 * b_xn[4];
  A[52] = th;
  A[60] = th;
  b[0] = b_xn[0];
  b[4] = b_xn[4];
  A[1] = 234.8;
  A[9] = 0.0;
  A[17] = 1.0;
  A[25] = 0.0;
  A[33] = 0.0;
  A[41] = 0.0;
  A[49] = -234.8 * b_xn[1];
  A[57] = -0.0 * b_xn[1];
  A[5] = 0.0;
  A[13] = 0.0;
  A[21] = 0.0;
  A[29] = 234.8;
  A[37] = 0.0;
  A[45] = 1.0;
  A[53] = -234.8 * b_xn[5];
  A[61] = -0.0 * b_xn[5];
  b[1] = b_xn[1];
  b[5] = b_xn[5];
  A[2] = 234.8;
  A[10] = 234.8;
  A[18] = 1.0;
  A[26] = 0.0;
  A[34] = 0.0;
  A[42] = 0.0;
  th = -234.8 * b_xn[2];
  A[50] = th;
  A[58] = th;
  A[6] = 0.0;
  A[14] = 0.0;
  A[22] = 0.0;
  A[30] = 234.8;
  A[38] = 234.8;
  A[46] = 1.0;
  th = -234.8 * b_xn[6];
  A[54] = th;
  A[62] = th;
  b[2] = b_xn[2];
  b[6] = b_xn[6];
  A[3] = 0.0;
  A[11] = 234.8;
  A[19] = 1.0;
  A[27] = 0.0;
  A[35] = 0.0;
  A[43] = 0.0;
  A[51] = -0.0 * b_xn[3];
  A[59] = -234.8 * b_xn[3];
  A[7] = 0.0;
  A[15] = 0.0;
  A[23] = 0.0;
  A[31] = 0.0;
  A[39] = 234.8;
  A[47] = 1.0;
  A[55] = -0.0 * b_xn[7];
  A[63] = -234.8 * b_xn[7];
  b[3] = b_xn[3];
  b[7] = b_xn[7];
  b_mldivide(A, b);
  Hn[0] = b[0];
  Hn[1] = b[3];
  Hn[3] = b[1];
  Hn[4] = b[4];
  Hn[6] = b[2];
  Hn[7] = b[5];
  Hn[2] = b[6];
  Hn[5] = b[7];
  Hn[8] = 1.0;
  lam = 2.0 / (b_norm(&Hn[0]) + b_norm(&Hn[3]));
  th = b[0] * lam;
  r1[0] = th;
  b_th = b[1] * lam;
  r2_idx_0 = b_th;
  b_r1[0] = th;
  b_r1[3] = b_th;
  th = b[3] * lam;
  r1[1] = th;
  b_th = b[4] * lam;
  r2_idx_1 = b_th;
  b_r1[1] = th;
  b_r1[4] = b_th;
  th = b[6] * lam;
  b_th = b[7] * lam;
  b_r1[2] = th;
  b_r1[5] = b_th;
  b_r1[6] = r1[1] * b_th - r2_idx_1 * th;
  b_r1[7] = r2_idx_0 * th - r1[0] * b_th;
  b_r1[8] = r1[0] * r2_idx_1 - r2_idx_0 * r1[1];
  svd(b_r1, R, Kx, V);
  memset(&b_r1[0], 0, 9U * sizeof(double));
  for (i = 0; i < 3; i++) {
    th = b_r1[3 * i];
    xn_tmp = 3 * i + 1;
    r1_tmp = 3 * i + 2;
    for (b_i = 0; b_i < 3; b_i++) {
      b_th = V[i + 3 * b_i];
      Kx[b_i + 3 * i] = b_th;
      th += R[3 * b_i] * b_th;
      b_r1[xn_tmp] += R[3 * b_i + 1] * b_th;
      b_r1[r1_tmp] += R[3 * b_i + 2] * b_th;
    }
    b_r1[3 * i] = th;
  }
  r1[0] = 1.0;
  r1[1] = 1.0;
  r1[2] = det(b_r1);
  diag(r1, V);
  memset(&b_r1[0], 0, 9U * sizeof(double));
  for (i = 0; i < 3; i++) {
    th = b_r1[3 * i];
    xn_tmp = 3 * i + 1;
    r1_tmp = 3 * i + 2;
    for (b_i = 0; b_i < 3; b_i++) {
      b_th = V[b_i + 3 * i];
      th += R[3 * b_i] * b_th;
      b_r1[xn_tmp] += R[3 * b_i + 1] * b_th;
      b_r1[r1_tmp] += R[3 * b_i + 2] * b_th;
    }
    b_r1[3 * i] = th;
  }
  memset(&R[0], 0, 9U * sizeof(double));
  for (i = 0; i < 3; i++) {
    th = R[3 * i];
    xn_tmp = 3 * i + 1;
    r1_tmp = 3 * i + 2;
    for (b_i = 0; b_i < 3; b_i++) {
      b_th = Kx[b_i + 3 * i];
      th += b_r1[3 * b_i] * b_th;
      R[xn_tmp] += b_r1[3 * b_i + 1] * b_th;
      R[r1_tmp] += b_r1[3 * b_i + 2] * b_th;
    }
    R[3 * i] = th;
    t[i] = Hn[i + 6] * lam;
  }
  it = 0;
  exitg1 = false;
  while (!exitg1 && (it < 20)) {
    double J[48];
    double y_tmp[48];
    double b_y_tmp[36];
    bool bv2[6];
    memset(&Y[0], 0, 12U * sizeof(double));
    for (b_i = 0; b_i < 4; b_i++) {
      th = Y[3 * b_i];
      xn_tmp = 3 * b_i + 1;
      r1_tmp = 3 * b_i + 2;
      for (i = 0; i < 3; i++) {
        b_th = X[i + 3 * b_i];
        th += R[3 * i] * b_th;
        Y[xn_tmp] += R[3 * i + 1] * b_th;
        Y[r1_tmp] += R[3 * i + 2] * b_th;
      }
      Y[3 * b_i] = th + t[0];
      xn_tmp = 3 * b_i + 1;
      Y[xn_tmp] += t[1];
      xn_tmp = 3 * b_i + 2;
      Y[xn_tmp] += t[2];
    }
    for (i = 0; i < 2; i++) {
      xn_tmp = i << 2;
      b_Y[xn_tmp] = Y[i] / Y[2] - b_xn[xn_tmp];
      b_Y[xn_tmp + 1] = Y[i + 3] / Y[5] - b_xn[xn_tmp + 1];
      b_Y[xn_tmp + 2] = Y[i + 6] / Y[8] - b_xn[xn_tmp + 2];
      b_Y[xn_tmp + 3] = Y[i + 9] / Y[11] - b_xn[xn_tmp + 3];
    }
    memcpy(&b[0], &b_Y[0], 8U * sizeof(double));
    for (k = 0; k < 6; k++) {
      for (i = 0; i < 6; i++) {
        d[i] = 0.0;
      }
      d[k] = 1.0E-7;
      th = b_norm(&d[0]);
      if (th < 1.0E-15) {
        eye(V);
      } else {
        r1[0] = d[0] / th;
        r1[1] = d[1] / th;
        r1[2] = d[2] / th;
        Kx[0] = 0.0;
        Kx[3] = -r1[2];
        Kx[6] = r1[1];
        Kx[1] = r1[2];
        Kx[4] = 0.0;
        Kx[7] = -r1[0];
        Kx[2] = -r1[1];
        Kx[5] = r1[0];
        Kx[8] = 0.0;
        r2_idx_1 = sin(th);
        th = 1.0 - cos(th);
        eye(V);
        memset(&b_r1[0], 0, 9U * sizeof(double));
        for (i = 0; i < 3; i++) {
          b_th = b_r1[3 * i];
          xn_tmp = 3 * i + 1;
          r1_tmp = 3 * i + 2;
          for (b_i = 0; b_i < 3; b_i++) {
            r2_idx_0 = Kx[b_i + 3 * i];
            b_th += Kx[3 * b_i] * r2_idx_0;
            b_r1[xn_tmp] += Kx[3 * b_i + 1] * r2_idx_0;
            b_r1[r1_tmp] += Kx[3 * b_i + 2] * r2_idx_0;
          }
          b_r1[3 * i] = b_th;
        }
        for (i = 0; i < 9; i++) {
          V[i] = (V[i] + r2_idx_1 * Kx[i]) + th * b_r1[i];
        }
      }
      memset(&b_r1[0], 0, 9U * sizeof(double));
      for (i = 0; i < 3; i++) {
        r1[i] = t[i] + d[i + 3];
        b_th = b_r1[3 * i];
        xn_tmp = 3 * i + 1;
        r1_tmp = 3 * i + 2;
        for (b_i = 0; b_i < 3; b_i++) {
          th = V[b_i + 3 * i];
          b_th += R[3 * b_i] * th;
          b_r1[xn_tmp] += R[3 * b_i + 1] * th;
          b_r1[r1_tmp] += R[3 * b_i + 2] * th;
        }
        b_r1[3 * i] = b_th;
      }
      memset(&xn[0], 0, 12U * sizeof(double));
      for (b_i = 0; b_i < 4; b_i++) {
        b_th = xn[3 * b_i];
        xn_tmp = 3 * b_i + 1;
        r1_tmp = 3 * b_i + 2;
        for (i = 0; i < 3; i++) {
          th = X[i + 3 * b_i];
          b_th += b_r1[3 * i] * th;
          xn[xn_tmp] += b_r1[3 * i + 1] * th;
          xn[r1_tmp] += b_r1[3 * i + 2] * th;
        }
        xn[3 * b_i] = b_th + r1[0];
        xn_tmp = 3 * b_i + 1;
        xn[xn_tmp] += r1[1];
        xn_tmp = 3 * b_i + 2;
        xn[xn_tmp] += r1[2];
      }
      for (i = 0; i < 2; i++) {
        xn_tmp = i << 2;
        b_Y[xn_tmp] = xn[i] / xn[2] - b_xn[xn_tmp];
        b_Y[xn_tmp + 1] = xn[i + 3] / xn[5] - b_xn[xn_tmp + 1];
        b_Y[xn_tmp + 2] = xn[i + 6] / xn[8] - b_xn[xn_tmp + 2];
        b_Y[xn_tmp + 3] = xn[i + 9] / xn[11] - b_xn[xn_tmp + 3];
      }
      for (i = 0; i < 8; i++) {
        J[i + (k << 3)] = (b_Y[i] - b[i]) / 1.0E-7;
      }
    }
    for (i = 0; i < 8; i++) {
      for (b_i = 0; b_i < 6; b_i++) {
        y_tmp[b_i + 6 * i] = J[i + (b_i << 3)];
      }
    }
    for (i = 0; i < 2; i++) {
      xn_tmp = i << 2;
      b_Y[xn_tmp] = Y[i] / Y[2] - b_xn[xn_tmp];
      b_Y[xn_tmp + 1] = Y[i + 3] / Y[5] - b_xn[xn_tmp + 1];
      b_Y[xn_tmp + 2] = Y[i + 6] / Y[8] - b_xn[xn_tmp + 2];
      b_Y[xn_tmp + 3] = Y[i + 9] / Y[11] - b_xn[xn_tmp + 3];
    }
    memset(&d[0], 0, 6U * sizeof(double));
    for (i = 0; i < 8; i++) {
      th = b_Y[i];
      for (b_i = 0; b_i < 6; b_i++) {
        d[b_i] += y_tmp[b_i + 6 * i] * th;
      }
    }
    for (b_i = 0; b_i < 6; b_i++) {
      for (k = 0; k < 6; k++) {
        th = 0.0;
        for (i = 0; i < 8; i++) {
          th += y_tmp[b_i + 6 * i] * J[i + (k << 3)];
        }
        xn_tmp = b_i + 6 * k;
        b_y_tmp[xn_tmp] = -(th + y[xn_tmp]);
      }
    }
    c_mldivide(b_y_tmp, d);
    for (i = 0; i < 6; i++) {
      th = d[i];
      bv2[i] = (rtIsInf(th) || rtIsNaN(th));
    }
    if (c_any(bv2)) {
      exitg1 = true;
    } else {
      b_th = b_norm(&d[0]);
      if (b_th < 1.0E-15) {
        eye(V);
      } else {
        r1[0] = d[0] / b_th;
        r1[1] = d[1] / b_th;
        r1[2] = d[2] / b_th;
        Kx[0] = 0.0;
        Kx[3] = -r1[2];
        Kx[6] = r1[1];
        Kx[1] = r1[2];
        Kx[4] = 0.0;
        Kx[7] = -r1[0];
        Kx[2] = -r1[1];
        Kx[5] = r1[0];
        Kx[8] = 0.0;
        r2_idx_1 = sin(b_th);
        th = 1.0 - cos(b_th);
        eye(V);
        memset(&b_r1[0], 0, 9U * sizeof(double));
        for (i = 0; i < 3; i++) {
          b_th = b_r1[3 * i];
          xn_tmp = 3 * i + 1;
          r1_tmp = 3 * i + 2;
          for (b_i = 0; b_i < 3; b_i++) {
            r2_idx_0 = Kx[b_i + 3 * i];
            b_th += Kx[3 * b_i] * r2_idx_0;
            b_r1[xn_tmp] += Kx[3 * b_i + 1] * r2_idx_0;
            b_r1[r1_tmp] += Kx[3 * b_i + 2] * r2_idx_0;
          }
          b_r1[3 * i] = b_th;
        }
        for (i = 0; i < 9; i++) {
          V[i] = (V[i] + r2_idx_1 * Kx[i]) + th * b_r1[i];
        }
      }
      memset(&b_r1[0], 0, 9U * sizeof(double));
      for (i = 0; i < 3; i++) {
        th = b_r1[3 * i];
        xn_tmp = 3 * i + 1;
        r1_tmp = 3 * i + 2;
        for (b_i = 0; b_i < 3; b_i++) {
          b_th = V[b_i + 3 * i];
          th += R[3 * b_i] * b_th;
          b_r1[xn_tmp] += R[3 * b_i + 1] * b_th;
          b_r1[r1_tmp] += R[3 * b_i + 2] * b_th;
        }
        b_r1[3 * i] = th;
      }
      memcpy(&R[0], &b_r1[0], 9U * sizeof(double));
      t[0] += d[3];
      t[1] += d[4];
      t[2] += d[5];
      if (c_norm(d) < 1.0E-12) {
        exitg1 = true;
      } else {
        it++;
      }
    }
  }
  for (i = 0; i < 9; i++) {
    th = R[i];
    b_bv[i] = (!rtIsInf(th) && !rtIsNaN(th));
  }
  if (all(b_bv)) {
    bool bv1[3];
    bv1[0] = (!rtIsInf(t[0]) && !rtIsNaN(t[0]));
    bv1[1] = (!rtIsInf(t[1]) && !rtIsNaN(t[1]));
    bv1[2] = (!rtIsInf(t[2]) && !rtIsNaN(t[2]));
    if (b_all(bv1) && (t[2] > 0.0)) {
      ok = true;
    } else {
      ok = false;
    }
  } else {
    ok = false;
  }
  return ok;
}

/* End of code generation (pose_camara.c) */
