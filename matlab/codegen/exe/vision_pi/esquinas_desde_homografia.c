/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * esquinas_desde_homografia.c
 *
 * Code generation for function 'esquinas_desde_homografia'
 *
 */

/* Include files */
#include "esquinas_desde_homografia.h"
#include "mldivide.h"
#include "rt_nonfinite.h"
#include "vision_pi_data.h"

/* Function Definitions */
void esquinas_desde_homografia(const double M[9], double esq[8])
{
  double b_dv[12];
  double p[12];
  double y_idx_0;
  double y_idx_1;
  double y_idx_2;
  double y_idx_3;
  int i;
  int p_tmp;
  /*  Las 4 esquinas en la imagen (sup-izq, sup-der, inf-der, inf-izq) a partir
   * de M. */
  mldivide(M, dv2, b_dv);
  for (i = 0; i < 3; i++) {
    p_tmp = i << 2;
    p[p_tmp] = b_dv[i];
    p[p_tmp + 1] = b_dv[i + 3];
    p[p_tmp + 2] = b_dv[i + 6];
    p[p_tmp + 3] = b_dv[i + 9];
  }
  y_idx_0 = p[8];
  y_idx_1 = p[9];
  y_idx_2 = p[10];
  y_idx_3 = p[11];
  for (i = 0; i < 2; i++) {
    p_tmp = i << 2;
    esq[p_tmp] = p[p_tmp] / y_idx_0;
    esq[p_tmp + 1] = p[p_tmp + 1] / y_idx_1;
    esq[p_tmp + 2] = p[p_tmp + 2] / y_idx_2;
    esq[p_tmp + 3] = p[p_tmp + 3] / y_idx_3;
  }
}

/* End of code generation (esquinas_desde_homografia.c) */
