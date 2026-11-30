/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * rellenar_huecos.c
 *
 * Code generation for function 'rellenar_huecos'
 *
 */

/* Include files */
#include "rellenar_huecos.h"
#include "bwlabel.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"

/* Function Declarations */
static void binary_expand_op_37(emxArray_boolean_T *in1,
                                const emxArray_boolean_T *in2,
                                const emxArray_real_T *in3);

/* Function Definitions */
static void binary_expand_op_37(emxArray_boolean_T *in1,
                                const emxArray_boolean_T *in2,
                                const emxArray_real_T *in3)
{
  emxArray_boolean_T *b_in1;
  const double *in3_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  const bool *in2_data;
  bool *b_in1_data;
  bool *in1_data;
  in3_data = in3->data;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_boolean_T(&b_in1, 2);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in2->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_boolean_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      int b_in1_tmp;
      int in1_tmp;
      in1_tmp = i1 * stride_1_0;
      b_in1_tmp = i * stride_1_1;
      b_in1_data[i1 + b_in1->size[0] * i] =
          (in1_data[i1 * stride_0_0 + in1->size[0] * (i * stride_0_1)] ||
           (in2_data[in1_tmp + in2->size[0] * b_in1_tmp] &&
            (in3_data[in1_tmp + in3->size[0] * b_in1_tmp] > 0.0)));
    }
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_boolean_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_boolean_T(&b_in1);
}

void rellenar_huecos(emxArray_boolean_T *m)
{
  emxArray_boolean_T *borde;
  emxArray_boolean_T *hueco;
  emxArray_real_T *L;
  double *L_data;
  int tmp_data[800];
  int b_loop_ub;
  int c_loop_ub;
  int d_loop_ub;
  int i;
  int i1;
  int loop_ub;
  bool *borde_data;
  bool *hueco_data;
  bool *m_data;
  m_data = m->data;
  /*  Rellena los huecos de una mascara (fondo 4-conexo que no toca el borde),
   * como dibujar */
  /*  rellenos los contornos hijos de cv2.findContours(RETR_CCOMP). */
  emxInit_boolean_T(&hueco, 2);
  loop_ub = m->size[0];
  b_loop_ub = hueco->size[0] * hueco->size[1];
  hueco->size[0] = loop_ub;
  c_loop_ub = m->size[1];
  hueco->size[1] = c_loop_ub;
  emxEnsureCapacity_boolean_T(hueco, b_loop_ub);
  hueco_data = hueco->data;
  b_loop_ub = m->size[0] * m->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    hueco_data[i] = !m_data[i];
  }
  double n;
  emxInit_real_T(&L, 2);
  n = b_bwlabel(hueco, L);
  L_data = L->data;
  emxInit_boolean_T(&borde, 1);
  d_loop_ub = (int)(n + 1.0);
  b_loop_ub = borde->size[0];
  borde->size[0] = (int)(n + 1.0);
  emxEnsureCapacity_boolean_T(borde, b_loop_ub);
  borde_data = borde->data;
  for (i = 0; i < d_loop_ub; i++) {
    borde_data[i] = false;
  }
  b_loop_ub = L->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    tmp_data[i] = (int)(L_data[L->size[0] * i] + 1.0);
  }
  for (i = 0; i < b_loop_ub; i++) {
    borde_data[tmp_data[i] - 1] = true;
  }
  for (i = 0; i < b_loop_ub; i++) {
    tmp_data[i] = (int)(L_data[(L->size[0] + L->size[0] * i) - 1] + 1.0);
  }
  for (i = 0; i < b_loop_ub; i++) {
    borde_data[tmp_data[i] - 1] = true;
  }
  b_loop_ub = L->size[0];
  for (i = 0; i < b_loop_ub; i++) {
    tmp_data[i] = (int)(L_data[i] + 1.0);
  }
  for (i = 0; i < b_loop_ub; i++) {
    borde_data[tmp_data[i] - 1] = true;
  }
  for (i = 0; i < b_loop_ub; i++) {
    tmp_data[i] = (int)(L_data[i + L->size[0] * (L->size[1] - 1)] + 1.0);
  }
  for (i = 0; i < b_loop_ub; i++) {
    borde_data[tmp_data[i] - 1] = true;
  }
  b_loop_ub = hueco->size[0] * hueco->size[1];
  hueco->size[0] = L->size[0];
  hueco->size[1] = L->size[1];
  emxEnsureCapacity_boolean_T(hueco, b_loop_ub);
  hueco_data = hueco->data;
  b_loop_ub = L->size[0] * L->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    hueco_data[i] = !borde_data[(int)(L_data[i] + 1.0) - 1];
  }
  emxFree_boolean_T(&borde);
  if ((m->size[0] == hueco->size[0]) && (m->size[1] == hueco->size[1])) {
    for (i = 0; i < c_loop_ub; i++) {
      for (i1 = 0; i1 < loop_ub; i1++) {
        m_data[i1 + m->size[0] * i] = (m_data[i1 + m->size[0] * i] ||
                                       (hueco_data[i1 + hueco->size[0] * i] &&
                                        (L_data[i1 + L->size[0] * i] > 0.0)));
      }
    }
  } else {
    binary_expand_op_37(m, hueco, L);
  }
  emxFree_real_T(&L);
  emxFree_boolean_T(&hueco);
}

/* End of code generation (rellenar_huecos.c) */
