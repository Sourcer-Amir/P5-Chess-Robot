/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * piezas.c
 *
 * Code generation for function 'piezas'
 *
 */

/* Include files */
#include "piezas.h"
#include "abs.h"
#include "accumarray.h"
#include "acos.h"
#include "bwlabel.h"
#include "cat.h"
#include "colon.h"
#include "combineVectorElements.h"
#include "diff.h"
#include "findHelper.h"
#include "median.h"
#include "minOrMax.h"
#include "mod.h"
#include "norm.h"
#include "ocv.h"
#include "rt_nonfinite.h"
#include "sort.h"
#include "sortrows.h"
#include "sqrt.h"
#include "sum.h"
#include "vision_pi_data.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Declarations */
static void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2);

static void binary_expand_op_30(emxArray_real_T *in1,
                                const emxArray_real_T *in3);

static void binary_expand_op_31(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3);

static void binary_expand_op_37(emxArray_boolean_T *in1,
                                const emxArray_boolean_T *in2,
                                const emxArray_real_T *in3);

static double piezas_color(const double rgb[3]);

static double piezas_cuello(const double cuenta_data[], int cuenta_size,
                            double x0, double linea);

static void piezas_dp_pila(const emxArray_real_T *P, double tol,
                           emxArray_boolean_T *keep);

static double piezas_rasgos(const emxArray_real_T *P, double *r_relleno,
                            double *r_solidez, double *r_circ,
                            double *r_vertices, double *r_entrantes);

static void piezas_rellenar_huecos(emxArray_boolean_T *m);

static void piezas_separar_pegadas(emxArray_boolean_T *mask);

static void times(emxArray_real_T *in1, const emxArray_real_T *in2);

/* Function Definitions */
static void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  const double *in2_data;
  double *in1_data;
  int i;
  int i1;
  int stride_0_0;
  in2_data = in2->data;
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[1] = 2;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  stride_0_0 = (in2->size[0] != 1);
  for (i = 0; i < 2; i++) {
    int loop_ub;
    loop_ub = in1->size[0];
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] -=
          in2_data[i1 * stride_0_0 + in2->size[0] * i];
    }
  }
}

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

static void binary_expand_op_31(emxArray_real_T *in1,
                                const emxArray_real_T *in2,
                                const emxArray_real_T *in3)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  const double *in3_data;
  double *b_in2_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in3_data = in3->data;
  in2_data = in2->data;
  emxInit_real_T(&b_in2, 2);
  if (in3->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  b_in2->size[1] = 2;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < 2; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] =
          in2_data[i1 * stride_0_0 + in2->size[0] * i] *
          in3_data[i1 * stride_1_0 + in3->size[0] * i];
    }
  }
  sum(b_in2, in1);
  emxFree_real_T(&b_in2);
}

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

static double piezas_color(const double rgb[3])
{
  double hsv[3];
  double b_v;
  double c;
  int iv[256];
  int d;
  int h;
  int k;
  int v;
  short unnamed_idx_0;
  unsigned char rgb_idx_0;
  unsigned char rgb_idx_1;
  unsigned char rgb_idx_2;
  /*  Color de una mediana RGB (0-255), igual que vision.nombre_color, como
   * numero: */
  /*  1 negro, 2 blanco, 3 gris, 4 rojo, 5 naranja, 6 amarillo, 7 verde, 8 cian,
   * 9 azul, */
  /*  10 morado, 11 rosa. */
  if (rgb[0] < 256.0) {
    if (rgb[0] >= 0.0) {
      rgb_idx_0 = (unsigned char)rgb[0];
    } else {
      rgb_idx_0 = 0U;
    }
  } else if (rgb[0] >= 256.0) {
    rgb_idx_0 = MAX_uint8_T;
  } else {
    rgb_idx_0 = 0U;
  }
  if (rgb[1] < 256.0) {
    if (rgb[1] >= 0.0) {
      rgb_idx_1 = (unsigned char)rgb[1];
    } else {
      rgb_idx_1 = 0U;
    }
  } else if (rgb[1] >= 256.0) {
    rgb_idx_1 = MAX_uint8_T;
  } else {
    rgb_idx_1 = 0U;
  }
  if (rgb[2] < 256.0) {
    if (rgb[2] >= 0.0) {
      rgb_idx_2 = (unsigned char)rgb[2];
    } else {
      rgb_idx_2 = 0U;
    }
  } else if (rgb[2] >= 256.0) {
    rgb_idx_2 = MAX_uint8_T;
  } else {
    rgb_idx_2 = 0U;
  }
  /*  Igual que cv2.cvtColor(img, cv2.COLOR_RGB2HSV) para uint8 (H 0-179, S y V
   * 0-255). */
  /*  Traduccion de las tablas enteras de OpenCV
   * (imgproc/src/color_hsv.simd.hpp), para que */
  /*  los umbrales HSV de config.py sirvan sin cambios. */
  if (rgb_idx_0 >= rgb_idx_1) {
    h = rgb_idx_0;
  } else {
    h = rgb_idx_1;
  }
  v = rgb_idx_2;
  if (h >= v) {
    v = h;
  }
  if (rgb_idx_0 <= rgb_idx_1) {
    h = rgb_idx_0;
  } else {
    h = rgb_idx_1;
  }
  d = rgb_idx_2;
  if (h <= d) {
    d = h;
  }
  d = v - d;
  /*  sdiv_table */
  /*  hdiv_table180 */
  unnamed_idx_0 = (short)((rgb_idx_0 - rgb_idx_1) + (d << 2));
  /*  caso: maximo en azul */
  if (v == rgb_idx_1) {
    unnamed_idx_0 = (short)((rgb_idx_2 - rgb_idx_0) + (d << 1));
  }
  if (v == rgb_idx_0) {
    unnamed_idx_0 = (short)(rgb_idx_1 - rgb_idx_2);
  }
  iv[0] = 0;
  for (k = 0; k < 255; k++) {
    iv[k + 1] = (int)floor(dv1[k] + 0.5);
  }
  h = (int)floor(((double)(unnamed_idx_0 * iv[d]) + 2048.0) / 4096.0);
  if (h < 0) {
    h += 180;
  }
  iv[0] = 0;
  for (k = 0; k < 255; k++) {
    iv[k + 1] = (int)floor(dv[k] + 0.5);
  }
  cat(h, floor(((double)(d * iv[v]) + 2048.0) / 4096.0), v, hsv);
  if (hsv[0] < 256.0) {
    if (hsv[0] >= 0.0) {
      rgb_idx_0 = (unsigned char)hsv[0];
    } else {
      rgb_idx_0 = 0U;
    }
  } else {
    rgb_idx_0 = MAX_uint8_T;
  }
  if (hsv[1] < 256.0) {
    if (hsv[1] >= 0.0) {
      rgb_idx_1 = (unsigned char)hsv[1];
    } else {
      rgb_idx_1 = 0U;
    }
  } else {
    rgb_idx_1 = MAX_uint8_T;
  }
  h = rgb_idx_0 << 1;
  c = (double)rgb_idx_1 / 255.0;
  b_v = (double)(unsigned char)hsv[2] / 255.0;
  if (b_v < 0.2) {
    c = 1.0;
  } else if ((c < 0.15) && (b_v > 0.8)) {
    c = 2.0;
  } else if (c < 0.15) {
    c = 3.0;
  } else if ((h < 15) || (h >= 345)) {
    c = 4.0;
  } else if (h < 33) {
    c = 5.0;
  } else if (h < 70) {
    c = 6.0;
  } else if (h < 170) {
    c = 7.0;
  } else if (h < 190) {
    c = 8.0;
  } else if (h < 260) {
    c = 9.0;
  } else if (h < 300) {
    c = 10.0;
  } else {
    c = 11.0;
  }
  return c;
}

static double piezas_cuello(const double cuenta_data[], int cuenta_size,
                            double x0, double linea)
{
  double d;
  double mejor_d;
  double mejor_s;
  double pos;
  int i;
  int p;
  /*  Igual que vision._cuello: posicion 0-based del corte de 2 px con menos
   * pixeles en linea +- 30; */
  /*  empate -> el mas cercano a la linea. cuenta(1) corresponde a x0. */
  pos = -1.0;
  mejor_s = rtInf;
  mejor_d = rtInf;
  d = fmax(x0 + 1.0, linea - 30.0);
  i = (int)(fmin((x0 + (double)cuenta_size) - 2.0, linea + 30.0) + (1.0 - d));
  for (p = 0; p < i; p++) {
    double b_d;
    double b_p;
    double s;
    b_p = d + (double)p;
    s = b_p - x0;
    s = cuenta_data[(int)(s + 1.0) - 1] + cuenta_data[(int)(s + 2.0) - 1];
    b_d = fabs(b_p - linea);
    if ((s < mejor_s) || ((s == mejor_s) && (b_d < mejor_d))) {
      mejor_s = s;
      mejor_d = b_d;
      pos = b_p;
    }
  }
  return pos;
}

static void piezas_dp_pila(const emxArray_real_T *P, double tol,
                           emxArray_boolean_T *keep)
{
  emxArray_real_T *ab;
  emxArray_real_T *b_pila;
  emxArray_real_T *d;
  emxArray_real_T *pila;
  const double *P_data;
  double *d_data;
  double *pila_data;
  int b_loop_ub;
  int i;
  int i2;
  int loop_ub;
  bool *keep_data;
  P_data = P->data;
  loop_ub = P->size[0];
  b_loop_ub = keep->size[0];
  keep->size[0] = P->size[0];
  emxEnsureCapacity_boolean_T(keep, b_loop_ub);
  keep_data = keep->data;
  for (i = 0; i < loop_ub; i++) {
    keep_data[i] = false;
  }
  keep_data[0] = true;
  keep_data[P->size[0] - 1] = true;
  if (P->size[0] >= 3) {
    unsigned int tope;
    emxInit_real_T(&pila, 2);
    b_loop_ub = pila->size[0] * pila->size[1];
    pila->size[0] = P->size[0];
    pila->size[1] = 2;
    emxEnsureCapacity_real_T(pila, b_loop_ub);
    pila_data = pila->data;
    b_loop_ub = P->size[0] << 1;
    for (i = 0; i < b_loop_ub; i++) {
      pila_data[i] = 0.0;
    }
    tope = 1U;
    pila_data[0] = 1.0;
    pila_data[pila->size[0]] = P->size[0];
    emxInit_real_T(&d, 1);
    emxInit_real_T(&ab, 1);
    emxInit_real_T(&b_pila, 2);
    while (tope > 0U) {
      double i0;
      double i1;
      i0 = pila_data[(int)tope - 1];
      i1 = pila_data[((int)tope + pila->size[0]) - 1];
      tope = (unsigned int)((int)tope - 1);
      keep_data[(int)i0 - 1] = true;
      keep_data[(int)i1 - 1] = true;
      if (!(i1 - i0 < 2.0)) {
        double L;
        double ab_idx_0;
        double ab_idx_1;
        int b_i1;
        int c_loop_ub;
        if (i0 > i1) {
          b_i1 = 0;
          b_loop_ub = -1;
        } else {
          b_i1 = (int)i0 - 1;
          b_loop_ub = (int)i1 - 1;
        }
        c_loop_ub = b_loop_ub - b_i1;
        b_loop_ub = b_i1 + c_loop_ub;
        ab_idx_0 = P_data[b_loop_ub] - P_data[b_i1];
        ab_idx_1 = P_data[b_loop_ub + P->size[0]] - P_data[b_i1 + P->size[0]];
        L = sqrt(ab_idx_0 * ab_idx_0 + ab_idx_1 * ab_idx_1);
        if (L == 0.0) {
          ab_idx_0 = P_data[b_i1];
          ab_idx_1 = P_data[b_i1 + P->size[0]];
          b_loop_ub = d->size[0];
          d->size[0] = c_loop_ub + 1;
          emxEnsureCapacity_real_T(d, b_loop_ub);
          d_data = d->data;
          for (i = 0; i <= c_loop_ub; i++) {
            double varargin_1;
            b_loop_ub = b_i1 + i;
            L = P_data[b_loop_ub] - ab_idx_0;
            varargin_1 = P_data[b_loop_ub + P->size[0]] - ab_idx_1;
            d_data[i] = L * L + varargin_1 * varargin_1;
          }
          b_sqrt(d);
        } else {
          double b_P;
          double varargin_1;
          varargin_1 = P_data[b_i1 + P->size[0]];
          b_P = P_data[b_i1];
          b_loop_ub = ab->size[0];
          ab->size[0] = c_loop_ub + 1;
          emxEnsureCapacity_real_T(ab, b_loop_ub);
          d_data = ab->data;
          for (i = 0; i <= c_loop_ub; i++) {
            b_loop_ub = b_i1 + i;
            d_data[i] =
                ab_idx_0 * (P_data[b_loop_ub + P->size[0]] - varargin_1) -
                ab_idx_1 * (P_data[b_loop_ub] - b_P);
          }
          c_abs(ab, d);
          d_data = d->data;
          b_loop_ub = d->size[0];
          for (i = 0; i < b_loop_ub; i++) {
            d_data[i] /= L;
          }
        }
        ab_idx_0 = e_maximum(d, &b_loop_ub);
        if (ab_idx_0 > tol) {
          ab_idx_0 = (i0 + (double)b_loop_ub) - 1.0;
          if (tope + 2U > (unsigned int)pila->size[0]) {
            c_loop_ub = pila->size[0] + P->size[0];
            b_loop_ub = b_pila->size[0] * b_pila->size[1];
            b_pila->size[0] = c_loop_ub;
            b_pila->size[1] = 2;
            emxEnsureCapacity_real_T(b_pila, b_loop_ub);
            d_data = b_pila->data;
            b_loop_ub = pila->size[0];
            for (i = 0; i < 2; i++) {
              for (i2 = 0; i2 < b_loop_ub; i2++) {
                d_data[i2 + b_pila->size[0] * i] =
                    pila_data[i2 + pila->size[0] * i];
              }
            }
            for (i = 0; i < 2; i++) {
              for (i2 = 0; i2 < loop_ub; i2++) {
                d_data[(i2 + pila->size[0]) + b_pila->size[0] * i] = 0.0;
              }
            }
            b_loop_ub = pila->size[0] * pila->size[1];
            pila->size[0] = c_loop_ub;
            pila->size[1] = 2;
            emxEnsureCapacity_real_T(pila, b_loop_ub);
            pila_data = pila->data;
            b_loop_ub = b_pila->size[0] << 1;
            for (i = 0; i < b_loop_ub; i++) {
              pila_data[i] = d_data[i];
            }
          }
          pila_data[(int)tope] = i0;
          pila_data[(int)tope + pila->size[0]] = ab_idx_0;
          pila_data[(int)tope + 1] = ab_idx_0;
          pila_data[((int)tope + pila->size[0]) + 1] = i1;
          tope += 2U;
        }
      }
    }
    emxFree_real_T(&b_pila);
    emxFree_real_T(&ab);
    emxFree_real_T(&d);
    emxFree_real_T(&pila);
  }
}

static double piezas_rasgos(const emxArray_real_T *P, double *r_relleno,
                            double *r_solidez, double *r_circ,
                            double *r_vertices, double *r_entrantes)
{
  emxArray_boolean_T *b_b;
  emxArray_int32_T *r;
  emxArray_int32_T *r3;
  emxArray_real_T *Q;
  emxArray_real_T *a__1;
  emxArray_real_T *b;
  emxArray_real_T *b_e;
  emxArray_real_T *b_y;
  emxArray_real_T *idx;
  emxArray_real_T *pila;
  emxArray_real_T *r1;
  emxArray_real_T *y;
  emxArray_uint32_T *r4;
  double e[2];
  const double *P_data;
  double L;
  double b_e_tmp;
  double c_b;
  double dmax;
  double h;
  double hh;
  double hull;
  double per;
  double r_area;
  double w;
  double *Q_data;
  double *b_data;
  double *b_y_data;
  double *e_data;
  double *idx_data;
  double *pila_data;
  double *y_data;
  int e_tmp;
  int i;
  int k;
  int loop_ub;
  int n;
  int pasada;
  int sizes_idx_1;
  int *r2;
  unsigned int *r5;
  bool *b_b_data;
  P_data = P->data;
  /*  Medidas de forma de un contorno (igual que vision.rasgos_forma en Python).
   */
  /*    relleno   = area / rectangulo minimo      solidez = area / envolvente
   * convexa */
  /*    circ      = 4*pi*area / perimetro^2       vertices = lados de
   * approxPolyDP (eps_vertices) */
  /*    entrantes = defectos de convexidad mas profundos que
   * profundidad_entrante * lado mayor */
  /*  cv2.contourArea: area del poligono (formula del cordon), sin signo. */
  emxInit_real_T(&pila, 1);
  emxInit_real_T(&y, 2);
  y_data = y->data;
  emxInit_real_T(&b_y, 2);
  b_y_data = b_y->data;
  emxInit_int32_T(&r, 2);
  if (P->size[0] < 3) {
    r_area = 0.0;
  } else {
    loop_ub = r->size[0] * r->size[1];
    r->size[0] = 1;
    e_tmp = P->size[0];
    r->size[1] = P->size[0];
    emxEnsureCapacity_int32_T(r, loop_ub);
    r2 = r->data;
    for (pasada = 0; pasada <= e_tmp - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[P->size[0] - 1] = 0;
    loop_ub = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = P->size[0];
    emxEnsureCapacity_real_T(y, loop_ub);
    y_data = y->data;
    for (pasada = 0; pasada < e_tmp; pasada++) {
      y_data[pasada] = P_data[r2[pasada] + P->size[0]];
    }
    loop_ub = r->size[0] * r->size[1];
    r->size[0] = 1;
    r->size[1] = P->size[0];
    emxEnsureCapacity_int32_T(r, loop_ub);
    r2 = r->data;
    for (pasada = 0; pasada <= e_tmp - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[P->size[0] - 1] = 0;
    loop_ub = pila->size[0];
    pila->size[0] = P->size[0];
    emxEnsureCapacity_real_T(pila, loop_ub);
    pila_data = pila->data;
    for (pasada = 0; pasada < e_tmp; pasada++) {
      pila_data[pasada] = P_data[pasada] * y_data[pasada] -
                          P_data[r2[pasada]] * P_data[pasada + P->size[0]];
    }
    r_area = fabs(b_sum(pila)) / 2.0;
  }
  /*  cv2.arcLength(P, True): perimetro del poligono cerrado. */
  emxInit_real_T(&Q, 2);
  emxInit_real_T(&r1, 2);
  if (P->size[0] < 2) {
    per = 0.0;
  } else {
    emxInit_int32_T(&r3, 1);
    loop_ub = P->size[0];
    e_tmp = r3->size[0];
    r3->size[0] = P->size[0];
    emxEnsureCapacity_int32_T(r3, e_tmp);
    r2 = r3->data;
    for (pasada = 0; pasada <= loop_ub - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[P->size[0] - 1] = 0;
    e_tmp = Q->size[0] * Q->size[1];
    Q->size[0] = P->size[0];
    Q->size[1] = 2;
    emxEnsureCapacity_real_T(Q, e_tmp);
    Q_data = Q->data;
    for (pasada = 0; pasada < 2; pasada++) {
      for (k = 0; k < loop_ub; k++) {
        Q_data[k + Q->size[0] * pasada] = P_data[r2[k] + P->size[0] * pasada];
      }
    }
    emxFree_int32_T(&r3);
    e_tmp = r1->size[0] * r1->size[1];
    r1->size[0] = P->size[0];
    r1->size[1] = 2;
    emxEnsureCapacity_real_T(r1, e_tmp);
    e_data = r1->data;
    e_tmp = Q->size[0] << 1;
    for (pasada = 0; pasada < e_tmp; pasada++) {
      dmax = Q_data[pasada] - P_data[pasada];
      e_data[pasada] = dmax * dmax;
    }
    sum(r1, pila);
    b_sqrt(pila);
    per = b_sum(pila);
  }
  /*  Indices (en P, desde 1) de los vertices de la envolvente convexa, en el
   * orden del */
  /*  contorno. Equivale a cv2.convexHull(P, returnPoints=False) sin puntos
   * colineales. */
  /*  (Cadena monotona de Andrew.) */
  n = P->size[0];
  emxInit_real_T(&idx, 1);
  emxInit_real_T(&b, 1);
  b_data = b->data;
  emxInit_boolean_T(&b_b, 1);
  if (P->size[0] < 3) {
    if (P->size[0] < 1) {
      sizes_idx_1 = 0;
      y->size[0] = 1;
      y->size[1] = 0;
    } else {
      sizes_idx_1 = P->size[0];
      e_tmp = y->size[0] * y->size[1];
      y->size[0] = 1;
      y->size[1] = P->size[0];
      emxEnsureCapacity_real_T(y, e_tmp);
      y_data = y->data;
      loop_ub = P->size[0] - 1;
      for (pasada = 0; pasada <= loop_ub; pasada++) {
        y_data[pasada] = (double)pasada + 1.0;
      }
    }
    loop_ub = idx->size[0];
    idx->size[0] = sizes_idx_1;
    emxEnsureCapacity_real_T(idx, loop_ub);
    idx_data = idx->data;
    for (pasada = 0; pasada < sizes_idx_1; pasada++) {
      idx_data[pasada] = y_data[pasada];
    }
  } else {
    loop_ub = P->size[0];
    emxInit_uint32_T(&r4);
    e_tmp = r4->size[0];
    r4->size[0] = P->size[0];
    emxEnsureCapacity_uint32_T(r4, e_tmp);
    r5 = r4->data;
    for (pasada = 0; pasada < n; pasada++) {
      r5[pasada] = (unsigned int)pasada + 1U;
    }
    emxInit_real_T(&a__1, 2);
    e_tmp = a__1->size[0] * a__1->size[1];
    a__1->size[0] = P->size[0];
    a__1->size[1] = 3;
    emxEnsureCapacity_real_T(a__1, e_tmp);
    e_data = a__1->data;
    for (pasada = 0; pasada < 2; pasada++) {
      for (k = 0; k < n; k++) {
        e_data[k + a__1->size[0] * pasada] = P_data[k + loop_ub * pasada];
      }
    }
    for (pasada = 0; pasada < n; pasada++) {
      e_data[pasada + a__1->size[0] * 2] = r5[pasada];
    }
    emxFree_uint32_T(&r4);
    sortrows(a__1, b);
    b_data = b->data;
    emxFree_real_T(&a__1);
    loop_ub = 2 * P->size[0];
    e_tmp = pila->size[0];
    pila->size[0] = loop_ub;
    emxEnsureCapacity_real_T(pila, e_tmp);
    pila_data = pila->data;
    for (pasada = 0; pasada < loop_ub; pasada++) {
      pila_data[pasada] = 0.0;
    }
    dmax = 0.0;
    for (pasada = 0; pasada < 2; pasada++) {
      /*  1: mitad inferior, 2: mitad superior */
      hh = dmax;
      for (k = 0; k < n; k++) {
        bool exitg1;
        if (pasada == 0) {
          c_b = b_data[k];
        } else {
          c_b = b_data[(n - k) - 1];
        }
        exitg1 = false;
        while (!exitg1 && (dmax >= hh + 2.0)) {
          /*  giro (o, a, i) en linea: sin llamadas */
          loop_ub = (int)pila_data[(int)dmax - 2] - 1;
          e_tmp = (int)pila_data[(int)dmax - 1] - 1;
          L = P_data[loop_ub + P->size[0]];
          b_e_tmp = P_data[loop_ub];
          if ((P_data[e_tmp] - b_e_tmp) *
                      (P_data[((int)c_b + P->size[0]) - 1] - L) -
                  (P_data[e_tmp + P->size[0]] - L) *
                      (P_data[(int)c_b - 1] - b_e_tmp) >
              0.0) {
            exitg1 = true;
          } else {
            dmax--;
          }
        }
        dmax++;
        pila_data[(int)dmax - 1] = c_b;
      }
      dmax--;
      /*  el ultimo se repite como primero de la otra mitad */
    }
    if (dmax < 1.0) {
      loop_ub = 0;
    } else {
      loop_ub = (int)dmax;
    }
    e_tmp = idx->size[0];
    idx->size[0] = loop_ub;
    emxEnsureCapacity_real_T(idx, e_tmp);
    idx_data = idx->data;
    for (pasada = 0; pasada < loop_ub; pasada++) {
      idx_data[pasada] = pila_data[pasada];
    }
    sort(idx);
    idx_data = idx->data;
    if (idx->size[0] > 1) {
      int end;
      /*  sin repetidos (contornos con puntos duplicados) */
      diff(idx, pila);
      pila_data = pila->data;
      end = pila->size[0] + 1;
      e_tmp = b_b->size[0];
      b_b->size[0] = pila->size[0] + 1;
      emxEnsureCapacity_boolean_T(b_b, e_tmp);
      b_b_data = b_b->data;
      b_b_data[0] = true;
      loop_ub = pila->size[0];
      for (pasada = 0; pasada < loop_ub; pasada++) {
        b_b_data[pasada + 1] = (pila_data[pasada] != 0.0);
      }
      sizes_idx_1 = 0;
      loop_ub = 0;
      for (pasada = 0; pasada < end; pasada++) {
        if (b_b_data[pasada]) {
          sizes_idx_1++;
          idx_data[loop_ub] = idx_data[pasada];
          loop_ub++;
        }
      }
      e_tmp = idx->size[0];
      idx->size[0] = sizes_idx_1;
      emxEnsureCapacity_real_T(idx, e_tmp);
      idx_data = idx->data;
    }
  }
  /*  una sola vez: la usan el rectangulo y la solidez */
  /*  Lados (w, h) del rectangulo de area minima, como cv2.minAreaRect(P)[1]. */
  /*  El rectangulo minimo siempre tiene un lado sobre una arista de la
   * envolvente */
  /*  (rotating calipers, imgproc/src/rotcalipers.cpp): se prueba cada arista.
   */
  /*  idx: vertices de la envolvente (ocv.envolvente(P)); rasgos_forma ya los
   * tiene. */
  sizes_idx_1 = idx->size[0];
  e_tmp = Q->size[0] * Q->size[1];
  Q->size[0] = idx->size[0];
  Q->size[1] = 2;
  emxEnsureCapacity_real_T(Q, e_tmp);
  Q_data = Q->data;
  for (pasada = 0; pasada < 2; pasada++) {
    for (k = 0; k < sizes_idx_1; k++) {
      Q_data[k + Q->size[0] * pasada] =
          P_data[((int)idx_data[k] + P->size[0] * pasada) - 1];
    }
  }
  if (idx->size[0] == 1) {
    w = 0.0;
    h = 0.0;
  } else {
    L = rtInf;
    w = 0.0;
    h = 0.0;
    for (i = 0; i < sizes_idx_1; i++) {
      loop_ub = (int)(c_mod((double)i + 1.0, idx->size[0]) + 1.0);
      e[0] = Q_data[loop_ub - 1] - Q_data[i];
      e[1] = Q_data[(loop_ub + Q->size[0]) - 1] - Q_data[i + Q->size[0]];
      dmax = d_norm(e);
      if (!(dmax == 0.0)) {
        double c_e[2];
        e[0] /= dmax;
        e[1] /= dmax;
        loop_ub = pila->size[0];
        pila->size[0] = sizes_idx_1;
        emxEnsureCapacity_real_T(pila, loop_ub);
        pila_data = pila->data;
        for (pasada = 0; pasada < sizes_idx_1; pasada++) {
          pila_data[pasada] = 0.0;
        }
        for (pasada = 0; pasada < 2; pasada++) {
          for (k = 0; k < sizes_idx_1; k++) {
            pila_data[k] += Q_data[k + Q->size[0] * pasada] * e[pasada];
          }
        }
        c_e[0] = -e[1];
        c_e[1] = e[0];
        loop_ub = b->size[0];
        b->size[0] = sizes_idx_1;
        emxEnsureCapacity_real_T(b, loop_ub);
        b_data = b->data;
        for (pasada = 0; pasada < sizes_idx_1; pasada++) {
          b_data[pasada] = 0.0;
        }
        for (pasada = 0; pasada < 2; pasada++) {
          for (k = 0; k < sizes_idx_1; k++) {
            b_data[k] += Q_data[k + Q->size[0] * pasada] * c_e[pasada];
          }
        }
        dmax = d_maximum(pila) - c_minimum(pila);
        hh = d_maximum(b) - c_minimum(b);
        c_b = dmax * hh;
        if (c_b < L) {
          L = c_b;
          w = dmax;
          h = hh;
        }
      }
    }
  }
  e_tmp = Q->size[0] * Q->size[1];
  Q->size[0] = idx->size[0];
  Q->size[1] = 2;
  emxEnsureCapacity_real_T(Q, e_tmp);
  Q_data = Q->data;
  for (pasada = 0; pasada < 2; pasada++) {
    for (k = 0; k < sizes_idx_1; k++) {
      Q_data[k + Q->size[0] * pasada] =
          P_data[((int)idx_data[k] + P->size[0] * pasada) - 1];
    }
  }
  /*  cv2.contourArea: area del poligono (formula del cordon), sin signo. */
  if (idx->size[0] < 3) {
    hull = 0.0;
  } else {
    e_tmp = r->size[0] * r->size[1];
    r->size[0] = 1;
    r->size[1] = idx->size[0];
    emxEnsureCapacity_int32_T(r, e_tmp);
    r2 = r->data;
    for (pasada = 0; pasada <= sizes_idx_1 - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[idx->size[0] - 1] = 0;
    e_tmp = y->size[0] * y->size[1];
    y->size[0] = 1;
    y->size[1] = idx->size[0];
    emxEnsureCapacity_real_T(y, e_tmp);
    y_data = y->data;
    for (pasada = 0; pasada < sizes_idx_1; pasada++) {
      y_data[pasada] = Q_data[r2[pasada] + Q->size[0]];
    }
    e_tmp = r->size[0] * r->size[1];
    r->size[0] = 1;
    r->size[1] = idx->size[0];
    emxEnsureCapacity_int32_T(r, e_tmp);
    r2 = r->data;
    for (pasada = 0; pasada <= sizes_idx_1 - 2; pasada++) {
      r2[pasada] = pasada + 1;
    }
    r2[idx->size[0] - 1] = 0;
    e_tmp = pila->size[0];
    pila->size[0] = idx->size[0];
    emxEnsureCapacity_real_T(pila, e_tmp);
    pila_data = pila->data;
    for (pasada = 0; pasada < sizes_idx_1; pasada++) {
      pila_data[pasada] = Q_data[pasada] * y_data[pasada] -
                          Q_data[r2[pasada]] * Q_data[pasada + Q->size[0]];
    }
    hull = fabs(b_sum(pila)) / 2.0;
  }
  emxFree_int32_T(&r);
  emxFree_real_T(&Q);
  /*  Profundidad (px) de cada defecto de convexidad, como cv2.convexityDefects
   * (columna 3 / 256). */
  /*  Para cada arista de la envolvente, el punto del contorno mas alejado de
   * ella entre sus */
  /*  dos vertices (imgproc/src/convhull.cpp). Solo se devuelven los defectos
   * con profundidad > 0. */
  b->size[0] = 0;
  emxInit_real_T(&b_e, 1);
  if ((P->size[0] > 3) && (idx->size[0] >= 3)) {
    unsigned int nd;
    e_tmp = b->size[0];
    b->size[0] = idx->size[0];
    emxEnsureCapacity_real_T(b, e_tmp);
    b_data = b->data;
    for (pasada = 0; pasada < sizes_idx_1; pasada++) {
      b_data[pasada] = 0.0;
    }
    nd = 0U;
    for (k = 0; k < sizes_idx_1; k++) {
      c_b = idx_data[(int)(c_mod((double)k + 1.0, idx->size[0]) + 1.0) - 1];
      e_tmp = (int)idx_data[k] - 1;
      b_e_tmp = P_data[e_tmp];
      e[0] = P_data[(int)c_b - 1] - b_e_tmp;
      hh = P_data[e_tmp + P->size[0]];
      e[1] = P_data[((int)c_b + P->size[0]) - 1] - hh;
      L = d_norm(e);
      if (c_b > idx_data[k]) {
        dmax = idx_data[k] + 1.0;
        if (c_b - 1.0 < dmax) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else if (dmax == dmax) {
          loop_ub = y->size[0] * y->size[1];
          y->size[0] = 1;
          e_tmp = (int)((c_b - 1.0) - dmax);
          y->size[1] = e_tmp + 1;
          emxEnsureCapacity_real_T(y, loop_ub);
          y_data = y->data;
          for (pasada = 0; pasada <= e_tmp; pasada++) {
            y_data[pasada] = dmax + (double)pasada;
          }
        } else {
          eml_float_colon(dmax, c_b - 1.0, y);
          y_data = y->data;
        }
        e_tmp = y->size[1];
        loop_ub = pila->size[0];
        pila->size[0] = y->size[1];
        emxEnsureCapacity_real_T(pila, loop_ub);
        pila_data = pila->data;
        for (pasada = 0; pasada < e_tmp; pasada++) {
          pila_data[pasada] = y_data[pasada];
        }
      } else {
        dmax = idx_data[k] + 1.0;
        if (n < dmax) {
          y->size[0] = 1;
          y->size[1] = 0;
        } else if (dmax == dmax) {
          loop_ub = y->size[0] * y->size[1];
          y->size[0] = 1;
          e_tmp = (int)((double)n - dmax);
          y->size[1] = e_tmp + 1;
          emxEnsureCapacity_real_T(y, loop_ub);
          y_data = y->data;
          for (pasada = 0; pasada <= e_tmp; pasada++) {
            y_data[pasada] = dmax + (double)pasada;
          }
        } else {
          eml_float_colon(dmax, n, y);
          y_data = y->data;
        }
        if (c_b - 1.0 < 1.0) {
          b_y->size[0] = 1;
          b_y->size[1] = 0;
        } else {
          loop_ub = b_y->size[0] * b_y->size[1];
          b_y->size[0] = 1;
          b_y->size[1] = (int)((c_b - 1.0) - 1.0) + 1;
          emxEnsureCapacity_real_T(b_y, loop_ub);
          b_y_data = b_y->data;
          loop_ub = (int)((c_b - 1.0) - 1.0);
          for (pasada = 0; pasada <= loop_ub; pasada++) {
            b_y_data[pasada] = (double)pasada + 1.0;
          }
        }
        loop_ub = pila->size[0];
        pila->size[0] = y->size[1] + b_y->size[1];
        emxEnsureCapacity_real_T(pila, loop_ub);
        pila_data = pila->data;
        loop_ub = y->size[1];
        for (pasada = 0; pasada < loop_ub; pasada++) {
          pila_data[pasada] = y_data[pasada];
        }
        loop_ub = b_y->size[1];
        for (pasada = 0; pasada < loop_ub; pasada++) {
          pila_data[pasada + y->size[1]] = b_y_data[pasada];
        }
      }
      if ((pila->size[0] != 0) && !(L == 0.0)) {
        e_tmp = pila->size[0];
        loop_ub = b_e->size[0];
        b_e->size[0] = pila->size[0];
        emxEnsureCapacity_real_T(b_e, loop_ub);
        e_data = b_e->data;
        for (pasada = 0; pasada < e_tmp; pasada++) {
          loop_ub = (int)pila_data[pasada] - 1;
          e_data[pasada] = -e[1] * (P_data[loop_ub] - b_e_tmp) +
                           e[0] * (P_data[loop_ub + P->size[0]] - hh);
        }
        c_abs(b_e, pila);
        pila_data = pila->data;
        loop_ub = pila->size[0];
        for (pasada = 0; pasada < loop_ub; pasada++) {
          pila_data[pasada] /= L;
        }
        dmax = d_maximum(pila);
        if (dmax > 0.0) {
          nd++;
          dmax *= 256.0;
          if (dmax < 4.503599627370496E+15) {
            if (dmax >= 0.5) {
              dmax = floor(dmax + 0.5);
            } else {
              dmax *= 0.0;
            }
          }
          b_data[(int)nd - 1] = dmax / 256.0;
        }
      }
    }
    if ((int)nd < 1) {
      e_tmp = 0;
    } else {
      e_tmp = (int)nd;
    }
    loop_ub = b->size[0];
    b->size[0] = e_tmp;
    emxEnsureCapacity_real_T(b, loop_ub);
    b_data = b->data;
  }
  emxFree_real_T(&b_e);
  emxFree_real_T(&b_y);
  emxFree_real_T(&y);
  emxFree_real_T(&pila);
  emxFree_real_T(&idx);
  *r_relleno = 0.0;
  dmax = w * h;
  if (dmax > 0.0) {
    *r_relleno = r_area / dmax;
  }
  *r_solidez = 0.0;
  if (hull > 0.0) {
    *r_solidez = r_area / hull;
  }
  *r_circ = 0.0;
  *r_vertices = 0.0;
  if (per > 0.0) {
    *r_circ = 12.566370614359172 * r_area / (per * per);
    ocv_aprox_poligono(P, 0.025 * per, r1);
    *r_vertices = r1->size[0];
  }
  emxFree_real_T(&r1);
  dmax = 0.06 * fmax(w, h);
  loop_ub = b->size[0];
  e_tmp = b_b->size[0];
  b_b->size[0] = b->size[0];
  emxEnsureCapacity_boolean_T(b_b, e_tmp);
  b_b_data = b_b->data;
  for (pasada = 0; pasada < loop_ub; pasada++) {
    b_b_data[pasada] = (b_data[pasada] > dmax);
  }
  emxFree_real_T(&b);
  *r_entrantes = combineVectorElements(b_b);
  emxFree_boolean_T(&b_b);
  return r_area;
}

static void piezas_rellenar_huecos(emxArray_boolean_T *m)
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

static void piezas_separar_pegadas(emxArray_boolean_T *mask)
{
  emxArray_int32_T *ii;
  emxArray_int32_T *jj;
  emxArray_int32_T *x2;
  emxArray_int32_T *y2;
  emxArray_real_T *L;
  emxArray_real_T *b_y1;
  emxArray_real_T *x1;
  double cols_data[800];
  double nl;
  double *L_data;
  double *x1_data;
  double *y1_data;
  int b_r;
  int i;
  int k;
  int r;
  int *ii_data;
  int *jj_data;
  int *x2_data;
  int *y2_data;
  bool *b_L_data;
  bool *mask_data;
  mask_data = mask->data;
  /*  Igual que vision.separar_pegadas. Dos piezas vecinas que se tocan salen
   * como una sola mancha */
  /*  (p. ej. Rey y Dama azules: se leia una "y"). Ninguna pieza sola pasa de
   * ~85 px y una casilla */
  /*  mide 100, asi que una mancha de mas de 1.15 casillas de ancho (o alto) son
   * dos piezas. Solo esa */
  /*  se corta (2 px) en su parte mas angosta a +-30 px de la linea de casilla
   * que la atraviesa: ahi */
  /*  se tocan. Cortar justo en la linea dejaba pegado al vecino el pedazo que
   * se sale de su casilla. */
  /*  Coordenadas: en Python x0 (0-based); aqui x = x0 + 1. */
  emxInit_real_T(&L, 2);
  nl = bwlabel(mask, L);
  L_data = L->data;
  if (!(nl == 0.0)) {
    int b_loop_ub;
    int c_loop_ub;
    int loop_ub;
    emxInit_real_T(&x1, 1);
    loop_ub = (int)nl;
    b_loop_ub = x1->size[0];
    x1->size[0] = (int)nl;
    emxEnsureCapacity_real_T(x1, b_loop_ub);
    x1_data = x1->data;
    for (i = 0; i < loop_ub; i++) {
      x1_data[i] = rtInf;
    }
    emxInit_int32_T(&x2, 1);
    b_loop_ub = x2->size[0];
    x2->size[0] = loop_ub;
    emxEnsureCapacity_int32_T(x2, b_loop_ub);
    x2_data = x2->data;
    for (i = 0; i < loop_ub; i++) {
      x2_data[i] = 0;
    }
    emxInit_real_T(&b_y1, 1);
    b_loop_ub = b_y1->size[0];
    b_y1->size[0] = loop_ub;
    emxEnsureCapacity_real_T(b_y1, b_loop_ub);
    y1_data = b_y1->data;
    for (i = 0; i < loop_ub; i++) {
      y1_data[i] = rtInf;
    }
    emxInit_int32_T(&y2, 1);
    b_loop_ub = y2->size[0];
    y2->size[0] = loop_ub;
    emxEnsureCapacity_int32_T(y2, b_loop_ub);
    y2_data = y2->data;
    for (i = 0; i < loop_ub; i++) {
      y2_data[i] = 0;
    }
    /*  caja (1-based) */
    emxInit_boolean_T(&mask, 2);
    b_loop_ub = mask->size[0] * mask->size[1];
    mask->size[0] = 800;
    mask->size[1] = 800;
    emxEnsureCapacity_boolean_T(mask, b_loop_ub);
    b_L_data = mask->data;
    for (i = 0; i < 640000; i++) {
      b_L_data[i] = (L_data[i] > 0.0);
    }
    emxInit_int32_T(&ii, 1);
    emxInit_int32_T(&jj, 1);
    h_findHelper(mask, ii, jj);
    jj_data = jj->data;
    ii_data = ii->data;
    emxFree_boolean_T(&mask);
    /*  solo los pixeles de piezas */
    b_loop_ub = ii->size[0];
    for (i = 0; i < b_loop_ub; i++) {
      c_loop_ub =
          (int)L_data[(ii_data[i] + L->size[0] * (jj_data[i] - 1)) - 1] - 1;
      if (jj_data[i] < x1_data[c_loop_ub]) {
        x1_data[c_loop_ub] = jj_data[i];
      }
      if (jj_data[i] > x2_data[c_loop_ub]) {
        x2_data[c_loop_ub] = jj_data[i];
      }
      if (ii_data[i] < y1_data[c_loop_ub]) {
        y1_data[c_loop_ub] = ii_data[i];
      }
      if (ii_data[i] > y2_data[c_loop_ub]) {
        y2_data[c_loop_ub] = ii_data[i];
      }
    }
    emxFree_int32_T(&jj);
    emxFree_int32_T(&ii);
    for (k = 0; k < loop_ub; k++) {
      double alto;
      double ancho;
      double c;
      double cc;
      double p;
      double y;
      int alto_tmp;
      int ancho_tmp;
      int cols_tmp;
      ancho_tmp = x2_data[k];
      ancho = ((double)ancho_tmp - x1_data[k]) + 1.0;
      alto_tmp = y2_data[k];
      alto = ((double)alto_tmp - y1_data[k]) + 1.0;
      if (ancho > 114.99999999999999) {
        b_loop_ub = (int)ancho;
        memset(&cols_data[0], 0, (unsigned int)b_loop_ub * sizeof(double));
        /*  pixeles de la mancha por columna */
        b_loop_ub = (int)((double)ancho_tmp + (1.0 - x1_data[k]));
        for (i = 0; i < b_loop_ub; i++) {
          c = x1_data[k] + (double)i;
          c_loop_ub = (int)((double)alto_tmp + (1.0 - y1_data[k]));
          for (r = 0; r < c_loop_ub; r++) {
            if (L_data[((int)(y1_data[k] + (double)r) +
                        L->size[0] * ((int)c - 1)) -
                       1] == (double)k + 1.0) {
              cols_tmp = (int)((c - x1_data[k]) + 1.0) - 1;
              cols_data[cols_tmp]++;
            }
          }
        }
        nl = x1_data[k] - 1.0;
        y = floor(nl / 100.0);
        b_loop_ub =
            (int)(floor(((double)ancho_tmp - 1.0) / 100.0) + (1.0 - (y + 1.0)));
        for (i = 0; i < b_loop_ub; i++) {
          p = piezas_cuello(cols_data, (int)ancho, nl,
                            100.0 * ((y + 1.0) + (double)i));
          /*  0-based, como Python */
          if (p >= 0.0) {
            c_loop_ub = (int)((p + 2.0) + (1.0 - (p + 1.0)));
            for (r = 0; r < c_loop_ub; r++) {
              cc = (p + 1.0) + (double)r;
              cols_tmp = (int)((double)alto_tmp + (1.0 - y1_data[k]));
              for (b_r = 0; b_r < cols_tmp; b_r++) {
                c = y1_data[k] + (double)b_r;
                if (L_data[((int)c + L->size[0] * ((int)cc - 1)) - 1] ==
                    (double)k + 1.0) {
                  mask_data[((int)c + 800 * ((int)cc - 1)) - 1] = false;
                }
              }
            }
          }
        }
      }
      if (alto > 114.99999999999999) {
        c_loop_ub = (int)alto;
        if (c_loop_ub - 1 >= 0) {
          memset(&cols_data[0], 0, (unsigned int)c_loop_ub * sizeof(double));
        }
        b_loop_ub = (int)((double)alto_tmp + (1.0 - y1_data[k]));
        for (i = 0; i < b_loop_ub; i++) {
          c = y1_data[k] + (double)i;
          c_loop_ub = (int)((double)ancho_tmp + (1.0 - x1_data[k]));
          for (r = 0; r < c_loop_ub; r++) {
            if (L_data[((int)c +
                        L->size[0] * ((int)(x1_data[k] + (double)r) - 1)) -
                       1] == (double)k + 1.0) {
              cols_tmp = (int)((c - y1_data[k]) + 1.0) - 1;
              cols_data[cols_tmp]++;
            }
          }
        }
        nl = y1_data[k] - 1.0;
        y = floor(nl / 100.0);
        b_loop_ub =
            (int)(floor(((double)alto_tmp - 1.0) / 100.0) + (1.0 - (y + 1.0)));
        for (i = 0; i < b_loop_ub; i++) {
          p = piezas_cuello(cols_data, (int)alto, nl,
                            100.0 * ((y + 1.0) + (double)i));
          if (p >= 0.0) {
            c_loop_ub = (int)((p + 2.0) + (1.0 - (p + 1.0)));
            for (r = 0; r < c_loop_ub; r++) {
              cc = (p + 1.0) + (double)r;
              cols_tmp = (int)((double)ancho_tmp + (1.0 - x1_data[k]));
              for (b_r = 0; b_r < cols_tmp; b_r++) {
                c = x1_data[k] + (double)b_r;
                if (L_data[((int)cc + L->size[0] * ((int)c - 1)) - 1] ==
                    (double)k + 1.0) {
                  mask_data[((int)cc + 800 * ((int)c - 1)) - 1] = false;
                }
              }
            }
          }
        }
      }
    }
    emxFree_int32_T(&y2);
    emxFree_real_T(&b_y1);
    emxFree_int32_T(&x2);
    emxFree_real_T(&x1);
  }
  emxFree_real_T(&L);
}

static void times(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 1);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0];
  b_in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_1_0 = (in2->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in1_data[i] = in1_data[i * stride_0_0] * in2_data[i * stride_1_0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in1_data[i];
  }
  emxFree_real_T(&b_in1);
}

double piezas_analizar(const emxArray_uint8_T *plano, double datos[416],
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
  c_ocv_en_rango(plano, dentro);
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
  piezas_rellenar_huecos(dentro);
  dentro_data = dentro->data;
  emxInit_real_T(&L, 2);
  emxInit_real_T(&xs, 1);
  emxInit_real_T(&ys, 1);
  emxInit_boolean_T(&mp, 2);
  n = ocv_contornos(dentro, L, xs, ys, xn, mp);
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
    ocv_trazar_contorno(mp, xs_data[b_k] + 1.0, ys_data[b_k] + 1.0, P);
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
  c_ocv_morf(dentro);
  d_ocv_morf(dentro);
  piezas_separar_pegadas(dentro);
  nf = ocv_contornos(dentro, L, xs, ys, xn, mp);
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
    b_ocv_trazar_contorno(mp, xs_data[c_k] + 1.0, ys_data[c_k] + 1.0, P);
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
      piezas_rellenar_huecos(dentro);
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
      color = piezas_color(med);
      if (((color >= 4.0) && (color <= 6.0)) || !(color != 9.0)) {
        double cx;
        double cy;
        double r_area;
        /*  rojo, naranja, amarillo o azul */
        r_area = piezas_rasgos(P, &r_relleno, &r_solidez, &r_circ, &r_vertices,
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
          piezas_dp_pila(b_P, tol, k1);
          azul_data = k1->data;
          piezas_dp_pila(c2, tol, grande);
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

/* End of code generation (piezas.c) */
