/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * contornos_figuras.c
 *
 * Code generation for function 'contornos_figuras'
 *
 */

/* Include files */
#include "contornos_figuras.h"
#include "bwlabel.h"
#include "primer_pixel.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Definitions */
double contornos_figuras(const emxArray_boolean_T *m, emxArray_real_T *L,
                         emxArray_real_T *xs, emxArray_real_T *ys,
                         emxArray_real_T *cuenta, emxArray_boolean_T *mp)
{
  emxArray_real_T *b_L;
  double n;
  double *L_data;
  double *b_L_data;
  int i;
  int i1;
  int i2;
  const bool *m_data;
  bool *mp_data;
  m_data = m->data;
  /*  Etiqueta las figuras (8-conexas) de la mascara y prepara lo necesario para
   * trazar su */
  /*  borde externo con trazar_contorno(mp, xs(k)+1, ys(k)+1, false, ...): */
  /*  mp = mascara con un pixel de ceros alrededor; (xs, ys) primer pixel de
   * cada figura. */
  emxInit_real_T(&b_L, 2);
  n = bwlabel(m, b_L);
  L_data = b_L->data;
  i = L->size[0] * L->size[1];
  L->size[0] = 800;
  L->size[1] = 800;
  emxEnsureCapacity_real_T(L, i);
  b_L_data = L->data;
  for (i1 = 0; i1 < 640000; i1++) {
    b_L_data[i1] = L_data[i1];
  }
  primer_pixel(b_L, n, xs, ys, cuenta);
  emxFree_real_T(&b_L);
  i = mp->size[0] * mp->size[1];
  mp->size[0] = 802;
  mp->size[1] = 802;
  emxEnsureCapacity_boolean_T(mp, i);
  mp_data = mp->data;
  for (i1 = 0; i1 < 643204; i1++) {
    mp_data[i1] = false;
  }
  for (i1 = 0; i1 < 800; i1++) {
    for (i2 = 0; i2 < 800; i2++) {
      mp_data[(i2 + 802 * (i1 + 1)) + 1] = m_data[i2 + 800 * i1];
    }
  }
  return n;
}

/* End of code generation (contornos_figuras.c) */
