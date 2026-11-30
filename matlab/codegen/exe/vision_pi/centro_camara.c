/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * centro_camara.c
 *
 * Code generation for function 'centro_camara'
 *
 */

/* Include files */
#include "centro_camara.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
double centro_camara(const double R[9], const double t[3], double nadir[2])
{
  double C[3];
  double altura;
  double d;
  double d1;
  int i;
  /*  Nadir de la camara en px del plano rectificado y su altura sobre el
   * tablero (mm). */
  memset(&C[0], 0, 3U * sizeof(double));
  altura = C[0];
  d = C[1];
  d1 = C[2];
  for (i = 0; i < 3; i++) {
    double d2;
    d2 = t[i];
    altura += -R[i] * d2;
    d += -R[i + 3] * d2;
    d1 += -R[i + 6] * d2;
  }
  nadir[0] = altura * 3.4028960817717206;
  nadir[1] = d * 3.4028960817717206;
  return -d1;
}

/* End of code generation (centro_camara.c) */
