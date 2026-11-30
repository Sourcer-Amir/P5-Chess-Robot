/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * analizar_piezas.c
 *
 * Code generation for function 'analizar_piezas'
 *
 */

/* Include files */
#include "analizar_piezas.h"
#include "accumarray.h"
#include "acos.h"
#include "bwlabel.h"
#include "combineVectorElements.h"
#include "contar_esquinas.h"
#include "contornos_figuras.h"
#include "diff.h"
#include "findHelper.h"
#include "hsv_mascara.h"
#include "median.h"
#include "minOrMax.h"
#include "morf.h"
#include "nombre_color.h"
#include "ocv_centroide.h"
#include "rasgos_forma.h"
#include "rellenar_huecos.h"
#include "rt_nonfinite.h"
#include "separar_pegadas.h"
#include "sqrt.h"
#include "sum.h"
#include "trazar_contorno.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static void binary_expand_op_30(emxArray_real_T *in1,
                                const emxArray_real_T *in3);

/* Function Definitions */
static void binary_expand_op_30(emxArray_real_T *in1,
                                const emxArray_real_T *in3)
{
  emxArray_real_T *b_in1;
  const double *in3_data;
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in3->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] / in3_data[i * stride_1_0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }
  emxFree_real_T(&b_in1);
  for (i = 0; i < loop_ub; i++) {
    double varargin_1;
    varargin_1 = in1_data[i];
    in1_data[i] = fmin(fmax(varargin_1, -1.0), 1.0);
  }
}

double analizar_piezas(const emxArray_uint8_T *plano, double datos[416],
                       emxArray_real_T *cont_xy, double cont_ini[32],
                       double cont_n[32])
{
  emxArray_boolean_T *azul;
  emxArray_boolean_T *dentro;
  emxArray_boolean_T *grande;
  emxArray_boolean_T *k1;
  emxArray_boolean_T *mp;
  emxArray_int16_T *b_plano;
  emxArray_int16_T *c_plano;
  emxArray_int16_T *pa;
  emxArray_int32_T *b_y;
  emxArray_int32_T *ii;
  emxArray_int32_T *jj;
  emxArray_int32_T *r;
  emxArray_int32_T *r1;
  emxArray_int32_T *r2;
  emxArray_int32_T *r3;
  emxArray_int32_T *r4;
  emxArray_real_T *L;
  emxArray_real_T *La;
  emxArray_real_T *P;
  emxArray_real_T *V;
  emxArray_real_T *b;
  emxArray_real_T *b_La;
  emxArray_real_T *b_P;
  emxArray_real_T *b_pa;
  emxArray_real_T *b_yn;
  emxArray_real_T *c;
  emxArray_real_T *c2;
  emxArray_real_T *xn;
  emxArray_real_T *xs;
  emxArray_real_T *xx;
  emxArray_real_T *y;
  emxArray_real_T *ys;
  emxArray_uint8_T *d_plano;
  double acum[511];
  double b_acum[511];
  double n;
  double nf;
  double r_circ;
  double r_entrantes;
  double r_relleno;
  double r_solidez;
  double r_vertices;
  double *L_data;
  double *P_data;
  double *b_data;
  double *c2_data;
  double *c_data;
  double *cont_xy_data;
  double *xn_data;
  double *xs_data;
  double *y_data;
  double *yn_data;
  double *ys_data;
  int b_c;
  int b_k;
  int b_n;
  int c_k;
  int iindx;
  int k;
  int loop_ub;
  int tmp_data;
  int ua;
  int *ii_data;
  int *jj_data;
  short *b_plano_data;
  short *pa_data;
  const unsigned char *plano_data;
  unsigned char *c_plano_data;
  bool c_acum[511];
  bool *azul_data;
  bool *dentro_data;
  bool *grande_data;
  cont_xy_data = cont_xy->data;
  plano_data = plano->data;
  /*  Igual que vision.analizar_formas_tablero: mascara naranja, relleno de
   * huecos, quita manchas */
  /*  de area < 200, apertura 5x5 y, por cada figura naranja, sus rasgos, su
   * forma y su casilla. */
  /*  plano: imagen rectificada RGB uint8. u: umbrales. */
  /*  n: piezas encontradas (maximo MAXP). datos (MAXP x 13), una fila por
   * pieza: */
  /*    [fila col forma cx cy area vertices agudas circ relleno solidez
   * entrantes color] */
  /*    fila y col desde 0 (como en Python); forma: 1 cruz 2 triangulo 3
   * cuadrado 4 circulo */
  /*    5 pentagono 6 y; color (nombre_color): 4 rojo 5 naranja 6 amarillo 9
   * azul. */
  /*  Contornos (para dibujar): pieza k = cont_xy(cont_ini(k) :
   * cont_ini(k)+cont_n(k)-1, :). */
  emxInit_boolean_T(&dentro, 2);
  c_hsv_mascara(plano, dentro);
  /*  Azul aparte: puntaje B - max(R, G) (casillas negras 27-38, blancas 0-29,
   * piezas 100-158). */
  /*  azul_dif > 0: umbral fijo. azul_dif = 0: se ajusta a la luz (igual que
   * vision.umbral_azul): */
  /*  t = valor que alcanza el 0.2 % mas azul, umbral = floor(0.6 t) entre 60 y
   * 130. Un umbral fijo */
  /*  unia dos peones azules a 4 mm (el difuminado entre ellos da 65-87) o
   * perdia piezas con poca luz. */
  /*  Antes de juntarla se quitan las manchas de mas de 2 casillas (casillas
   * negras azuladas que se */
  /*  tocan por las esquinas harian que el relleno de huecos se tragara tambien
   * a las naranjas). */
  emxInit_int16_T(&b_plano, 2);
  tmp_data = b_plano->size[0] * b_plano->size[1];
  b_plano->size[0] = 800;
  b_plano->size[1] = 800;
  emxEnsureCapacity_int16_T(b_plano, tmp_data);
  pa_data = b_plano->data;
  emxInit_int16_T(&c_plano, 2);
  tmp_data = c_plano->size[0] * c_plano->size[1];
  c_plano->size[0] = 800;
  c_plano->size[1] = 800;
  emxEnsureCapacity_int16_T(c_plano, tmp_data);
  b_plano_data = c_plano->data;
  for (k = 0; k < 640000; k++) {
    pa_data[k] = plano_data[k];
    b_plano_data[k] = plano_data[k + 640000];
  }
  emxInit_int16_T(&pa, 2);
  b_maximum2(b_plano, c_plano, pa);
  emxFree_int16_T(&c_plano);
  emxFree_int16_T(&b_plano);
  tmp_data = pa->size[0] * pa->size[1];
  pa->size[0] = 800;
  pa->size[1] = 800;
  emxEnsureCapacity_int16_T(pa, tmp_data);
  pa_data = pa->data;
  for (k = 0; k < 640000; k++) {
    tmp_data = plano_data[k + 1280000] - pa_data[k];
    if (tmp_data > 32767) {
      tmp_data = 32767;
    }
    pa_data[k] = (short)tmp_data;
  }
  emxInit_real_T(&b_pa, 1);
  tmp_data = b_pa->size[0];
  b_pa->size[0] = 640000;
  emxEnsureCapacity_real_T(b_pa, tmp_data);
  c_data = b_pa->data;
  for (k = 0; k < 640000; k++) {
    c_data[k] = (double)pa_data[k] + 256.0;
  }
  b_accumarray(b_pa, acum);
  emxFree_real_T(&b_pa);
  for (k = 0; k < 511; k++) {
    b_acum[k] = acum[510 - k];
  }
  memcpy(&acum[0], &b_acum[0], 511U * sizeof(double));
  for (k = 0; k < 510; k++) {
    acum[k + 1] += acum[k];
  }
  for (k = 0; k < 511; k++) {
    c_acum[k] = (acum[k] >= 1280.0);
  }
  g_findHelper(c_acum, &tmp_data);
  ua = (int)fmin(130.0, fmax(60.0, floor((255.0 - ((double)tmp_data - 1.0)) *
                                         6.0 / 10.0)));
  emxInit_boolean_T(&azul, 2);
  tmp_data = azul->size[0] * azul->size[1];
  azul->size[0] = 800;
  azul->size[1] = 800;
  emxEnsureCapacity_boolean_T(azul, tmp_data);
  azul_data = azul->data;
  for (k = 0; k < 640000; k++) {
    azul_data[k] = (pa_data[k] >= ua);
  }
  emxFree_int16_T(&pa);
  emxInit_real_T(&La, 2);
  n = bwlabel(azul, La);
  c_data = La->data;
  emxInit_boolean_T(&grande, 1);
  emxInit_int32_T(&ii, 1);
  emxInit_real_T(&xn, 1);
  emxInit_real_T(&b_La, 1);
  if (n > 0.0) {
    double b_dv[2];
    b_dv[0] = n;
    ua = 0;
    for (k = 0; k < 640000; k++) {
      if (c_data[k] > 0.0) {
        ua++;
      }
    }
    tmp_data = ii->size[0];
    ii->size[0] = ua;
    emxEnsureCapacity_int32_T(ii, tmp_data);
    ii_data = ii->data;
    tmp_data = 0;
    for (k = 0; k < 640000; k++) {
      if (c_data[k] > 0.0) {
        ii_data[tmp_data] = k;
        tmp_data++;
      }
    }
    ua = ii->size[0];
    tmp_data = b_La->size[0];
    b_La->size[0] = ii->size[0];
    emxEnsureCapacity_real_T(b_La, tmp_data);
    xn_data = b_La->data;
    for (k = 0; k < ua; k++) {
      xn_data[k] = c_data[ii_data[k]];
    }
    accumarray(b_La, b_dv, xn);
    xn_data = xn->data;
    tmp_data = grande->size[0];
    grande->size[0] = xn->size[0] + 1;
    emxEnsureCapacity_boolean_T(grande, tmp_data);
    grande_data = grande->data;
    grande_data[0] = false;
    tmp_data = xn->size[0];
    for (k = 0; k < tmp_data; k++) {
      grande_data[k + 1] = (xn_data[k] > 20000.0);
    }
    for (k = 0; k < 640000; k++) {
      if (grande_data[(int)(c_data[k] + 1.0) - 1]) {
        azul_data[k] = false;
      }
    }
  }
  emxFree_real_T(&La);
  tmp_data = dentro->size[0] * dentro->size[1];
  dentro->size[0] = 800;
  dentro->size[1] = 800;
  emxEnsureCapacity_boolean_T(dentro, tmp_data);
  dentro_data = dentro->data;
  for (k = 0; k < 640000; k++) {
    dentro_data[k] = (dentro_data[k] || azul_data[k]);
  }
  rellenar_huecos(dentro);
  dentro_data = dentro->data;
  emxInit_real_T(&L, 2);
  emxInit_real_T(&xs, 1);
  emxInit_real_T(&ys, 1);
  emxInit_boolean_T(&mp, 2);
  n = contornos_figuras(dentro, L, xs, ys, xn, mp);
  ys_data = ys->data;
  xs_data = xs->data;
  L_data = L->data;
  ua = (int)(n + 1.0);
  tmp_data = grande->size[0];
  grande->size[0] = (int)(n + 1.0);
  emxEnsureCapacity_boolean_T(grande, tmp_data);
  grande_data = grande->data;
  for (k = 0; k < ua; k++) {
    grande_data[k] = false;
  }
  ua = (int)n;
  emxInit_real_T(&P, 2);
  emxInit_real_T(&y, 2);
  y_data = y->data;
  emxInit_int32_T(&r, 2);
  for (b_k = 0; b_k < ua; b_k++) {
    trazar_contorno(mp, xs_data[b_k] + 1.0, ys_data[b_k] + 1.0, P);
    P_data = P->data;
    /*  cv2.contourArea: area del poligono (formula del cordon), sin signo. */
    if (P->size[0] < 3) {
      n = 0.0;
    } else {
      tmp_data = r->size[0] * r->size[1];
      r->size[0] = 1;
      loop_ub = P->size[0];
      r->size[1] = P->size[0];
      emxEnsureCapacity_int32_T(r, tmp_data);
      ii_data = r->data;
      for (k = 0; k <= loop_ub - 2; k++) {
        ii_data[k] = k + 1;
      }
      ii_data[P->size[0] - 1] = 0;
      tmp_data = y->size[0] * y->size[1];
      y->size[0] = 1;
      y->size[1] = P->size[0];
      emxEnsureCapacity_real_T(y, tmp_data);
      y_data = y->data;
      for (k = 0; k < loop_ub; k++) {
        y_data[k] = P_data[ii_data[k] + P->size[0]];
      }
      tmp_data = r->size[0] * r->size[1];
      r->size[0] = 1;
      r->size[1] = P->size[0];
      emxEnsureCapacity_int32_T(r, tmp_data);
      ii_data = r->data;
      for (k = 0; k <= loop_ub - 2; k++) {
        ii_data[k] = k + 1;
      }
      ii_data[P->size[0] - 1] = 0;
      tmp_data = xn->size[0];
      xn->size[0] = P->size[0];
      emxEnsureCapacity_real_T(xn, tmp_data);
      xn_data = xn->data;
      for (k = 0; k < loop_ub; k++) {
        xn_data[k] =
            P_data[k] * y_data[k] - P_data[ii_data[k]] * P_data[k + P->size[0]];
      }
      n = fabs(b_sum(xn)) / 2.0;
    }
    if (n < 200.0) {
      grande_data[b_k + 1] = true;
    }
  }
  for (k = 0; k < 640000; k++) {
    if (grande_data[(int)(L_data[k] + 1.0) - 1]) {
      dentro_data[k] = false;
    }
  }
  /*  MORPH_ELLIPSE 5x5 */
  c_morf(dentro);
  d_morf(dentro);
  separar_pegadas(dentro);
  nf = contornos_figuras(dentro, L, xs, ys, xn, mp);
  ys_data = ys->data;
  xs_data = xs->data;
  L_data = L->data;
  b_n = 0;
  memset(&datos[0], 0, 416U * sizeof(double));
  cont_xy->size[0] = 0;
  cont_xy->size[1] = 2;
  memset(&cont_ini[0], 0, 32U * sizeof(double));
  memset(&cont_n[0], 0, 32U * sizeof(double));
  c_k = 0;
  emxInit_real_T(&xx, 1);
  emxInit_int32_T(&jj, 1);
  emxInit_real_T(&b_yn, 1);
  emxInit_real_T(&c, 1);
  emxInit_real_T(&c2, 2);
  emxInit_boolean_T(&k1, 1);
  emxInit_real_T(&V, 2);
  emxInit_real_T(&b, 2);
  emxInit_int32_T(&r1, 1);
  emxInit_int32_T(&r2, 1);
  emxInit_int32_T(&r3, 1);
  emxInit_int32_T(&r4, 1);
  emxInit_uint8_T(&d_plano, 2);
  emxInit_int32_T(&b_y, 1);
  emxInit_real_T(&b_P, 2);
  while ((c_k <= (int)nf - 1) && (b_n < 32)) {
    double area;
    b_trazar_contorno(mp, xs_data[c_k] + 1.0, ys_data[c_k] + 1.0, P);
    P_data = P->data;
    /*  cv2.contourArea: area del poligono (formula del cordon), sin signo. */
    if (P->size[0] < 3) {
      area = 0.0;
    } else {
      tmp_data = r->size[0] * r->size[1];
      r->size[0] = 1;
      ua = P->size[0];
      r->size[1] = P->size[0];
      emxEnsureCapacity_int32_T(r, tmp_data);
      ii_data = r->data;
      for (k = 0; k <= ua - 2; k++) {
        ii_data[k] = k + 1;
      }
      ii_data[P->size[0] - 1] = 0;
      tmp_data = y->size[0] * y->size[1];
      y->size[0] = 1;
      y->size[1] = P->size[0];
      emxEnsureCapacity_real_T(y, tmp_data);
      y_data = y->data;
      for (k = 0; k < ua; k++) {
        y_data[k] = P_data[ii_data[k] + P->size[0]];
      }
      tmp_data = r->size[0] * r->size[1];
      r->size[0] = 1;
      r->size[1] = P->size[0];
      emxEnsureCapacity_int32_T(r, tmp_data);
      ii_data = r->data;
      for (k = 0; k <= ua - 2; k++) {
        ii_data[k] = k + 1;
      }
      ii_data[P->size[0] - 1] = 0;
      tmp_data = xn->size[0];
      xn->size[0] = P->size[0];
      emxEnsureCapacity_real_T(xn, tmp_data);
      xn_data = xn->data;
      for (k = 0; k < ua; k++) {
        xn_data[k] =
            P_data[k] * y_data[k] - P_data[ii_data[k]] * P_data[k + P->size[0]];
      }
      area = fabs(b_sum(xn)) / 2.0;
    }
    /*  cv2.arcLength(P, True): perimetro del poligono cerrado. */
    if (P->size[0] < 2) {
      n = 0.0;
    } else {
      ua = P->size[0];
      tmp_data = b_y->size[0];
      b_y->size[0] = P->size[0];
      emxEnsureCapacity_int32_T(b_y, tmp_data);
      ii_data = b_y->data;
      for (k = 0; k <= ua - 2; k++) {
        ii_data[k] = k + 1;
      }
      ii_data[P->size[0] - 1] = 0;
      tmp_data = c2->size[0] * c2->size[1];
      c2->size[0] = P->size[0];
      c2->size[1] = 2;
      emxEnsureCapacity_real_T(c2, tmp_data);
      c2_data = c2->data;
      for (k = 0; k < 2; k++) {
        for (b_k = 0; b_k < ua; b_k++) {
          c2_data[b_k + c2->size[0] * k] =
              P_data[ii_data[b_k] + P->size[0] * k];
        }
      }
      tmp_data = b_P->size[0] * b_P->size[1];
      b_P->size[0] = P->size[0];
      b_P->size[1] = 2;
      emxEnsureCapacity_real_T(b_P, tmp_data);
      c_data = b_P->data;
      tmp_data = c2->size[0] << 1;
      for (k = 0; k < tmp_data; k++) {
        n = c2_data[k] - P_data[k];
        c_data[k] = n * n;
      }
      sum(b_P, xn);
      b_sqrt(xn);
      n = b_sum(xn);
    }
    if (!(area == 0.0) && !(n == 0.0) && !(area > 8000.0)) {
      double med[3];
      double color;
      double x1;
      double x2;
      int b_loop_ub;
      int end;
      int forma;
      /*  Una pieza mide hasta ~6400 px2 (peones de 23 mm) y una casilla ~10000:
       * una mancha mas grande que 0.8 casillas */
      /*  no es pieza (p. ej. casillas negras que con la luz cambiante salen
       * azuladas). */
      tmp_data = azul->size[0] * azul->size[1];
      azul->size[0] = 800;
      azul->size[1] = 800;
      emxEnsureCapacity_boolean_T(azul, tmp_data);
      azul_data = azul->data;
      for (k = 0; k < 640000; k++) {
        azul_data[k] = (L_data[k] == (double)c_k + 1.0);
      }
      h_findHelper(azul, ii, jj);
      jj_data = jj->data;
      ii_data = ii->data;
      ua = ii->size[0];
      tmp_data = b_La->size[0];
      b_La->size[0] = ii->size[0];
      emxEnsureCapacity_real_T(b_La, tmp_data);
      xn_data = b_La->data;
      for (k = 0; k < ua; k++) {
        xn_data[k] = ii_data[k];
      }
      ua = jj->size[0];
      tmp_data = xx->size[0];
      xx->size[0] = jj->size[0];
      emxEnsureCapacity_real_T(xx, tmp_data);
      c_data = xx->data;
      for (k = 0; k < ua; k++) {
        c_data[k] = jj_data[k];
      }
      /*  recorte de la figura */
      n = c_minimum(b_La);
      area = d_maximum(b_La);
      x1 = c_minimum(xx);
      x2 = d_maximum(xx);
      if (n > area) {
        iindx = 0;
        tmp_data = 0;
      } else {
        iindx = (int)n - 1;
        tmp_data = (int)area;
      }
      if (x1 > x2) {
        b_loop_ub = 0;
        ua = 0;
      } else {
        b_loop_ub = (int)x1 - 1;
        ua = (int)x2;
      }
      loop_ub = tmp_data - iindx;
      tmp_data = dentro->size[0] * dentro->size[1];
      dentro->size[0] = loop_ub;
      ua -= b_loop_ub;
      dentro->size[1] = ua;
      emxEnsureCapacity_boolean_T(dentro, tmp_data);
      dentro_data = dentro->data;
      for (k = 0; k < ua; k++) {
        for (b_k = 0; b_k < loop_ub; b_k++) {
          dentro_data[b_k + dentro->size[0] * k] =
              (L_data[(iindx + b_k) + 800 * (b_loop_ub + k)] ==
               (double)c_k + 1.0);
        }
      }
      rellenar_huecos(dentro);
      dentro_data = dentro->data;
      /*  como drawContours relleno */
      if (n > area) {
        iindx = 0;
        ua = 0;
      } else {
        iindx = (int)n - 1;
        ua = (int)area;
      }
      if (x1 > x2) {
        forma = 0;
        tmp_data = 0;
      } else {
        forma = (int)x1 - 1;
        tmp_data = (int)x2;
      }
      end = dentro->size[0] * dentro->size[1];
      b_loop_ub = tmp_data - forma;
      loop_ub = ua - iindx;
      for (b_c = 0; b_c < 3; b_c++) {
        ua = 0;
        for (k = 0; k < end; k++) {
          if (dentro_data[k]) {
            ua++;
          }
        }
        tmp_data = r1->size[0];
        r1->size[0] = ua;
        emxEnsureCapacity_int32_T(r1, tmp_data);
        ii_data = r1->data;
        tmp_data = 0;
        for (k = 0; k < end; k++) {
          if (dentro_data[k]) {
            ii_data[tmp_data] = k;
            tmp_data++;
          }
        }
        tmp_data = d_plano->size[0] * d_plano->size[1];
        d_plano->size[0] = loop_ub;
        d_plano->size[1] = b_loop_ub;
        emxEnsureCapacity_uint8_T(d_plano, tmp_data);
        c_plano_data = d_plano->data;
        for (k = 0; k < b_loop_ub; k++) {
          for (b_k = 0; b_k < loop_ub; b_k++) {
            c_plano_data[b_k + d_plano->size[0] * k] =
                plano_data[((iindx + b_k) + 800 * (forma + k)) + 640000 * b_c];
          }
        }
        ua = r1->size[0];
        tmp_data = b_La->size[0];
        b_La->size[0] = r1->size[0];
        emxEnsureCapacity_real_T(b_La, tmp_data);
        xn_data = b_La->data;
        for (k = 0; k < ua; k++) {
          xn_data[k] = c_plano_data[ii_data[k]];
        }
        med[b_c] = floor(median(b_La));
        /*  np.uint8 trunca la mediana */
      }
      color = nombre_color(med);
      if (((color >= 4.0) && (color <= 6.0)) || !(color != 9.0)) {
        double cx;
        double cy;
        double r_area;
        /*  rojo, naranja, amarillo o azul */
        r_area = rasgos_forma(P, &r_relleno, &r_solidez, &r_circ, &r_vertices,
                              &r_entrantes);
        /*  Arbol de decision (igual que vision.clasificar_forma en Python),
         * como numero: */
        /*  1 cruz, 2 triangulo, 3 cuadrado, 4 circulo, 5 pentagono, 6 y. */
        if (r_entrantes >= 2.0) {
          /*  Y o cruz: decide el relleno */
          if (r_relleno < 0.66) {
            forma = 6;
          } else {
            forma = 1;
          }
        } else if (r_relleno < 0.675) {
          forma = 2;
        } else if (r_solidez < 0.955) {
          forma = 1;
        } else if (r_relleno >= 0.87) {
          forma = 3;
        } else if (r_vertices >= 8.0) {
          forma = 4;
        } else if (r_vertices <= 6.0) {
          forma = 5;
        } else if (r_relleno >= 0.775) {
          forma = 4;
        } else {
          forma = 5;
        }
        /*  Centroide con cv2.moments del contorno (momentos del poligono, no de
         * los pixeles). */
        if (P->size[0] < 2) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else {
          tmp_data = y->size[0] * y->size[1];
          y->size[0] = 1;
          y->size[1] = P->size[0] - 1;
          emxEnsureCapacity_real_T(y, tmp_data);
          y_data = y->data;
          tmp_data = P->size[0] - 2;
          for (k = 0; k <= tmp_data; k++) {
            y_data[k] = (double)k + 2.0;
          }
        }
        ua = y->size[1] + 1;
        tmp_data = b_y->size[0];
        b_y->size[0] = y->size[1] + 1;
        emxEnsureCapacity_int32_T(b_y, tmp_data);
        ii_data = b_y->data;
        tmp_data = y->size[1];
        for (k = 0; k < tmp_data; k++) {
          ii_data[k] = (int)y_data[k] - 1;
        }
        ii_data[y->size[1]] = 0;
        tmp_data = xn->size[0];
        xn->size[0] = y->size[1] + 1;
        emxEnsureCapacity_real_T(xn, tmp_data);
        xn_data = xn->data;
        for (k = 0; k < ua; k++) {
          xn_data[k] = P_data[ii_data[k]];
        }
        if (P->size[0] < 2) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else {
          tmp_data = y->size[0] * y->size[1];
          y->size[0] = 1;
          y->size[1] = P->size[0] - 1;
          emxEnsureCapacity_real_T(y, tmp_data);
          y_data = y->data;
          tmp_data = P->size[0] - 2;
          for (k = 0; k <= tmp_data; k++) {
            y_data[k] = (double)k + 2.0;
          }
        }
        ua = y->size[1] + 1;
        tmp_data = b_y->size[0];
        b_y->size[0] = y->size[1] + 1;
        emxEnsureCapacity_int32_T(b_y, tmp_data);
        ii_data = b_y->data;
        tmp_data = y->size[1];
        for (k = 0; k < tmp_data; k++) {
          ii_data[k] = (int)y_data[k] - 1;
        }
        ii_data[y->size[1]] = 0;
        tmp_data = b_yn->size[0];
        b_yn->size[0] = y->size[1] + 1;
        emxEnsureCapacity_real_T(b_yn, tmp_data);
        yn_data = b_yn->data;
        for (k = 0; k < ua; k++) {
          yn_data[k] = P_data[ii_data[k] + P->size[0]];
        }
        if (P->size[0] == 1) {
          tmp_data = b_yn->size[0];
        } else {
          tmp_data = P->size[0];
        }
        if (xn->size[0] == 1) {
          ua = P->size[0];
        } else {
          ua = xn->size[0];
        }
        if ((P->size[0] == b_yn->size[0]) && (xn->size[0] == P->size[0]) &&
            (tmp_data == ua)) {
          ua = P->size[0];
          tmp_data = c->size[0];
          c->size[0] = P->size[0];
          emxEnsureCapacity_real_T(c, tmp_data);
          c_data = c->data;
          for (k = 0; k < ua; k++) {
            c_data[k] =
                P_data[k] * yn_data[k] - xn_data[k] * P_data[k + P->size[0]];
          }
        } else {
          binary_expand_op_34(c, P, b_yn, xn);
          c_data = c->data;
        }
        n = b_sum(c) / 2.0;
        if (n == 0.0) {
          cx = rtNaN;
          cy = rtNaN;
        } else {
          if (P->size[0] == 1) {
            tmp_data = xn->size[0];
          } else {
            tmp_data = P->size[0];
          }
          if ((P->size[0] == xn->size[0]) && (tmp_data == c->size[0])) {
            ua = P->size[0];
            tmp_data = xn->size[0];
            xn->size[0] = P->size[0];
            emxEnsureCapacity_real_T(xn, tmp_data);
            xn_data = xn->data;
            for (k = 0; k < ua; k++) {
              xn_data[k] = (P_data[k] + xn_data[k]) * c_data[k];
            }
            cx = b_sum(xn) / (6.0 * n);
          } else {
            cx = binary_expand_op_33(P, xn, c, n);
          }
          if (P->size[0] == 1) {
            tmp_data = b_yn->size[0];
          } else {
            tmp_data = P->size[0];
          }
          if ((P->size[0] == b_yn->size[0]) && (tmp_data == c->size[0])) {
            ua = P->size[0];
            tmp_data = b_yn->size[0];
            b_yn->size[0] = P->size[0];
            emxEnsureCapacity_real_T(b_yn, tmp_data);
            yn_data = b_yn->data;
            for (k = 0; k < ua; k++) {
              yn_data[k] = (P_data[k + P->size[0]] + yn_data[k]) * c_data[k];
            }
            cy = b_sum(b_yn) / (6.0 * n);
          } else {
            cy = binary_expand_op_32(P, b_yn, c, n);
          }
        }
        if (!rtIsNaN(cx)) {
          double tol;
          /*  Vertices y esquinas agudas (< 120 grados), igual que
           * vision.contar_esquinas (solo para el log). */
          /*  Douglas-Peucker con pila en vez de recursion (mismo resultado). */
          tmp_data = b_P->size[0] * b_P->size[1];
          b_P->size[0] = P->size[0] + 1;
          b_P->size[1] = 2;
          emxEnsureCapacity_real_T(b_P, tmp_data);
          c_data = b_P->data;
          b_loop_ub = P->size[0];
          for (k = 0; k < 2; k++) {
            for (b_k = 0; b_k < b_loop_ub; b_k++) {
              c_data[b_k + b_P->size[0] * k] = P_data[b_k + P->size[0] * k];
            }
            c_data[b_loop_ub + b_P->size[0] * k] = P_data[P->size[0] * k];
          }
          b_diff(b_P, c2);
          c2_data = c2->data;
          tmp_data = b_P->size[0] * b_P->size[1];
          b_P->size[0] = c2->size[0];
          b_P->size[1] = 2;
          emxEnsureCapacity_real_T(b_P, tmp_data);
          c_data = b_P->data;
          tmp_data = c2->size[0] << 1;
          for (k = 0; k < tmp_data; k++) {
            n = c2_data[k];
            c_data[k] = n * n;
          }
          sum(b_P, xn);
          b_sqrt(xn);
          tol = 0.01 * b_sum(xn);
          n = P_data[0];
          area = P_data[P->size[0]];
          tmp_data = xn->size[0];
          xn->size[0] = P->size[0];
          emxEnsureCapacity_real_T(xn, tmp_data);
          xn_data = xn->data;
          for (k = 0; k < b_loop_ub; k++) {
            x1 = P_data[k] - n;
            x2 = P_data[k + P->size[0]] - area;
            xn_data[k] = x1 * x1 + x2 * x2;
          }
          b_sqrt(xn);
          e_maximum(xn, &iindx);
          if (iindx > P->size[0]) {
            ua = 0;
            tmp_data = 0;
          } else {
            ua = iindx - 1;
            tmp_data = P->size[0];
          }
          loop_ub = tmp_data - ua;
          tmp_data = c2->size[0] * c2->size[1];
          c2->size[0] = loop_ub + 1;
          c2->size[1] = 2;
          emxEnsureCapacity_real_T(c2, tmp_data);
          c2_data = c2->data;
          for (k = 0; k < 2; k++) {
            for (b_k = 0; b_k < loop_ub; b_k++) {
              c2_data[b_k + c2->size[0] * k] =
                  P_data[(ua + b_k) + P->size[0] * k];
            }
          }
          tmp_data = b_P->size[0] * b_P->size[1];
          b_P->size[0] = iindx;
          b_P->size[1] = 2;
          emxEnsureCapacity_real_T(b_P, tmp_data);
          c_data = b_P->data;
          for (k = 0; k < 2; k++) {
            c2_data[loop_ub + c2->size[0] * k] = P_data[P->size[0] * k];
            for (b_k = 0; b_k < iindx; b_k++) {
              c_data[b_k + b_P->size[0] * k] = P_data[b_k + P->size[0] * k];
            }
          }
          dp_pila(b_P, tol, k1);
          azul_data = k1->data;
          dp_pila(c2, tol, grande);
          grande_data = grande->data;
          loop_ub = k1->size[0];
          ua = 0;
          for (k = 0; k < loop_ub; k++) {
            if (azul_data[k]) {
              ua++;
            }
          }
          tmp_data = r2->size[0];
          r2->size[0] = ua;
          emxEnsureCapacity_int32_T(r2, tmp_data);
          ii_data = r2->data;
          tmp_data = 0;
          for (k = 0; k < loop_ub; k++) {
            if (azul_data[k]) {
              ii_data[tmp_data] = k;
              tmp_data++;
            }
          }
          loop_ub = grande->size[0];
          ua = 0;
          for (k = 0; k < loop_ub; k++) {
            if (grande_data[k]) {
              ua++;
            }
          }
          tmp_data = r3->size[0];
          r3->size[0] = ua;
          emxEnsureCapacity_int32_T(r3, tmp_data);
          jj_data = r3->data;
          tmp_data = 0;
          for (k = 0; k < loop_ub; k++) {
            if (grande_data[k]) {
              jj_data[tmp_data] = k;
              tmp_data++;
            }
          }
          loop_ub = r2->size[0] + r3->size[0];
          tmp_data = V->size[0] * V->size[1];
          V->size[0] = loop_ub;
          V->size[1] = 2;
          emxEnsureCapacity_real_T(V, tmp_data);
          xn_data = V->data;
          tmp_data = r2->size[0];
          for (k = 0; k < 2; k++) {
            for (b_k = 0; b_k < tmp_data; b_k++) {
              xn_data[b_k + V->size[0] * k] =
                  P_data[ii_data[b_k] + P->size[0] * k];
            }
          }
          tmp_data = r3->size[0];
          for (k = 0; k < 2; k++) {
            for (b_k = 0; b_k < tmp_data; b_k++) {
              xn_data[(b_k + r2->size[0]) + V->size[0] * k] =
                  c2_data[jj_data[b_k] + c2->size[0] * k];
            }
          }
          tmp_data = grande->size[0];
          grande->size[0] = loop_ub;
          emxEnsureCapacity_boolean_T(grande, tmp_data);
          grande_data = grande->data;
          for (k = 0; k < loop_ub; k++) {
            grande_data[k] = false;
          }
          grande_data[combineVectorElements(k1)] = true;
          grande_data[grande->size[0] - 1] = true;
          ua = 0;
          for (k = 0; k < loop_ub; k++) {
            if (!grande_data[k]) {
              ua++;
            }
          }
          tmp_data = r4->size[0];
          r4->size[0] = ua;
          emxEnsureCapacity_int32_T(r4, tmp_data);
          ii_data = r4->data;
          tmp_data = 0;
          for (k = 0; k < loop_ub; k++) {
            if (!grande_data[k]) {
              ii_data[tmp_data] = k;
              tmp_data++;
            }
          }
          loop_ub = r4->size[0];
          tmp_data = b_P->size[0] * b_P->size[1];
          b_P->size[0] = r4->size[0];
          b_P->size[1] = 2;
          emxEnsureCapacity_real_T(b_P, tmp_data);
          c_data = b_P->data;
          for (k = 0; k < 2; k++) {
            for (b_k = 0; b_k < loop_ub; b_k++) {
              c_data[b_k + b_P->size[0] * k] =
                  xn_data[ii_data[b_k] + V->size[0] * k];
            }
          }
          tmp_data = V->size[0] * V->size[1];
          V->size[0] = r4->size[0];
          V->size[1] = 2;
          emxEnsureCapacity_real_T(V, tmp_data);
          xn_data = V->data;
          ua = b_P->size[0] << 1;
          for (k = 0; k < ua; k++) {
            xn_data[k] = c_data[k];
          }
          tmp_data = 0;
          if (V->size[0] >= 3) {
            tmp_data = b_y->size[0];
            b_y->size[0] = r4->size[0];
            emxEnsureCapacity_int32_T(b_y, tmp_data);
            ii_data = b_y->data;
            for (k = 0; k <= loop_ub - 2; k++) {
              ii_data[k] = k + 1;
            }
            ii_data[V->size[0] - 1] = 0;
            tmp_data = c2->size[0] * c2->size[1];
            c2->size[0] = r4->size[0];
            c2->size[1] = 2;
            emxEnsureCapacity_real_T(c2, tmp_data);
            c2_data = c2->data;
            for (k = 0; k < 2; k++) {
              for (b_k = 0; b_k < loop_ub; b_k++) {
                c2_data[b_k + c2->size[0] * k] =
                    xn_data[ii_data[b_k] + V->size[0] * k];
              }
            }
            if (c2->size[0] == V->size[0]) {
              tmp_data = c2->size[0] * c2->size[1];
              c2->size[1] = 2;
              emxEnsureCapacity_real_T(c2, tmp_data);
              c2_data = c2->data;
              for (k = 0; k < ua; k++) {
                c2_data[k] -= xn_data[k];
              }
            } else {
              b_minus(c2, V);
              c2_data = c2->data;
            }
            ua = V->size[0];
            tmp_data = b_y->size[0];
            b_y->size[0] = V->size[0];
            emxEnsureCapacity_int32_T(b_y, tmp_data);
            ii_data = b_y->data;
            ii_data[0] = V->size[0] - 1;
            for (k = 0; k <= ua - 2; k++) {
              ii_data[k + 1] = k;
            }
            tmp_data = b->size[0] * b->size[1];
            b->size[0] = V->size[0];
            b->size[1] = 2;
            emxEnsureCapacity_real_T(b, tmp_data);
            b_data = b->data;
            for (k = 0; k < 2; k++) {
              for (b_k = 0; b_k < ua; b_k++) {
                b_data[b_k + b->size[0] * k] =
                    xn_data[ii_data[b_k] + V->size[0] * k];
              }
            }
            if (b->size[0] == V->size[0]) {
              ua = b->size[0] << 1;
              tmp_data = b->size[0] * b->size[1];
              b->size[1] = 2;
              emxEnsureCapacity_real_T(b, tmp_data);
              b_data = b->data;
              for (k = 0; k < ua; k++) {
                b_data[k] -= xn_data[k];
              }
            } else {
              b_minus(b, V);
              b_data = b->data;
            }
            tmp_data = b_P->size[0] * b_P->size[1];
            b_P->size[0] = c2->size[0];
            b_P->size[1] = 2;
            emxEnsureCapacity_real_T(b_P, tmp_data);
            c_data = b_P->data;
            ua = c2->size[0] << 1;
            for (k = 0; k < ua; k++) {
              n = c2_data[k];
              c_data[k] = n * n;
            }
            sum(b_P, b_yn);
            b_sqrt(b_yn);
            yn_data = b_yn->data;
            tmp_data = b_P->size[0] * b_P->size[1];
            b_P->size[0] = b->size[0];
            b_P->size[1] = 2;
            emxEnsureCapacity_real_T(b_P, tmp_data);
            c_data = b_P->data;
            tmp_data = b->size[0] << 1;
            for (k = 0; k < tmp_data; k++) {
              n = b_data[k];
              c_data[k] = n * n;
            }
            sum(b_P, xn);
            b_sqrt(xn);
            xn_data = xn->data;
            if (b_yn->size[0] == xn->size[0]) {
              tmp_data = b_yn->size[0];
              for (k = 0; k < tmp_data; k++) {
                yn_data[k] *= xn_data[k];
              }
            } else {
              times(b_yn, xn);
              yn_data = b_yn->data;
            }
            tmp_data = b_yn->size[0];
            for (k = 0; k < tmp_data; k++) {
              if (yn_data[k] == 0.0) {
                yn_data[k] = 1.0E-10;
              }
            }
            if (c2->size[0] == b->size[0]) {
              tmp_data = b_P->size[0] * b_P->size[1];
              b_P->size[0] = c2->size[0];
              b_P->size[1] = 2;
              emxEnsureCapacity_real_T(b_P, tmp_data);
              c_data = b_P->data;
              for (k = 0; k < ua; k++) {
                c_data[k] = c2_data[k] * b_data[k];
              }
              sum(b_P, xn);
              xn_data = xn->data;
            } else {
              binary_expand_op_31(xn, c2, b);
              xn_data = xn->data;
            }
            if (xn->size[0] == b_yn->size[0]) {
              tmp_data = xn->size[0];
              for (k = 0; k < tmp_data; k++) {
                n = xn_data[k] / yn_data[k];
                xn_data[k] = fmin(fmax(n, -1.0), 1.0);
              }
            } else {
              binary_expand_op_30(xn, b_yn);
            }
            b_acos(xn);
            xn_data = xn->data;
            ua = xn->size[0];
            tmp_data = grande->size[0];
            grande->size[0] = xn->size[0];
            emxEnsureCapacity_boolean_T(grande, tmp_data);
            grande_data = grande->data;
            for (k = 0; k < ua; k++) {
              grande_data[k] = (xn_data[k] * 180.0 / 3.141592653589793 < 120.0);
            }
            tmp_data = combineVectorElements(grande);
          }
          b_n++;
          datos[b_n - 1] = fmin(fmax(floor(trunc(cy) / 100.0), 0.0), 7.0);
          datos[b_n + 31] = fmin(fmax(floor(trunc(cx) / 100.0), 0.0), 7.0);
          datos[b_n + 63] = forma;
          datos[b_n + 95] = cx;
          datos[b_n + 127] = cy;
          datos[b_n + 159] = r_area;
          datos[b_n + 191] = r_vertices;
          datos[b_n + 223] = tmp_data;
          datos[b_n + 255] = r_circ;
          datos[b_n + 287] = r_relleno;
          datos[b_n + 319] = r_solidez;
          datos[b_n + 351] = r_entrantes;
          datos[b_n + 383] = color;
          cont_ini[b_n - 1] = (double)cont_xy->size[0] + 1.0;
          cont_n[b_n - 1] = P->size[0];
          ua = cont_xy->size[0] + P->size[0];
          tmp_data = b_P->size[0] * b_P->size[1];
          b_P->size[0] = ua;
          b_P->size[1] = 2;
          emxEnsureCapacity_real_T(b_P, tmp_data);
          c_data = b_P->data;
          tmp_data = cont_xy->size[0];
          for (k = 0; k < 2; k++) {
            for (b_k = 0; b_k < tmp_data; b_k++) {
              c_data[b_k + b_P->size[0] * k] =
                  cont_xy_data[b_k + cont_xy->size[0] * k];
            }
          }
          for (k = 0; k < 2; k++) {
            for (b_k = 0; b_k < b_loop_ub; b_k++) {
              c_data[(b_k + cont_xy->size[0]) + b_P->size[0] * k] =
                  P_data[b_k + P->size[0] * k];
            }
          }
          tmp_data = cont_xy->size[0] * cont_xy->size[1];
          cont_xy->size[0] = ua;
          cont_xy->size[1] = 2;
          emxEnsureCapacity_real_T(cont_xy, tmp_data);
          cont_xy_data = cont_xy->data;
          tmp_data = b_P->size[0] << 1;
          for (k = 0; k < tmp_data; k++) {
            cont_xy_data[k] = c_data[k];
          }
        }
      }
    }
    c_k++;
  }
  emxFree_real_T(&b_P);
  emxFree_int32_T(&b_y);
  emxFree_uint8_T(&d_plano);
  emxFree_int32_T(&r);
  emxFree_real_T(&b_La);
  emxFree_int32_T(&r4);
  emxFree_int32_T(&r3);
  emxFree_int32_T(&r2);
  emxFree_int32_T(&r1);
  emxFree_real_T(&b);
  emxFree_real_T(&V);
  emxFree_boolean_T(&k1);
  emxFree_real_T(&c2);
  emxFree_real_T(&y);
  emxFree_real_T(&c);
  emxFree_real_T(&b_yn);
  emxFree_real_T(&xn);
  emxFree_int32_T(&jj);
  emxFree_int32_T(&ii);
  emxFree_real_T(&xx);
  emxFree_boolean_T(&mp);
  emxFree_real_T(&ys);
  emxFree_real_T(&xs);
  emxFree_real_T(&L);
  emxFree_boolean_T(&dentro);
  emxFree_real_T(&P);
  emxFree_boolean_T(&grande);
  emxFree_boolean_T(&azul);
  return b_n;
}

/* End of code generation (analizar_piezas.c) */
