/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * procesar_frame.c
 *
 * Code generation for function 'procesar_frame'
 *
 */

/* Include files */
#include "procesar_frame.h"
#include "abs.h"
#include "analizar_piezas.h"
#include "any.h"
#include "centro_camara.h"
#include "combineVectorElements.h"
#include "esquinas_desde_homografia.h"
#include "eye.h"
#include "homografia_verde.h"
#include "isequal.h"
#include "minOrMax.h"
#include "mrdivide_helper.h"
#include "ocv_transformacion_perspectiva.h"
#include "ocv_warp_perspectiva.h"
#include "pose_camara.h"
#include "rt_nonfinite.h"
#include "sum.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include <math.h>
#include <string.h>

/* Variable Definitions */
static bool hay_prev_not_empty;

static emxArray_real32_T *ref;

static emxArray_real_T *xy_p;

/* Function Declarations */
static void binary_expand_op(emxArray_real32_T *in1,
                             const emxArray_real32_T *in2);

static void bloques8(const emxArray_uint8_T *im, emxArray_real32_T *q);

/* Function Definitions */
static void binary_expand_op(emxArray_real32_T *in1,
                             const emxArray_real32_T *in2)
{
  emxArray_real32_T *b_in1;
  const float *in2_data;
  float *b_in1_data;
  float *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real32_T(&b_in1, 3);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0] * b_in1->size[1] * b_in1->size[2];
  b_in1->size[0] = loop_ub;
  if (in2->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  b_in1->size[2] = 3;
  emxEnsureCapacity_real32_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  for (i = 0; i < 3; i++) {
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        b_in1_data[(i2 + b_in1->size[0] * i1) +
                   b_in1->size[0] * b_in1->size[1] * i] =
            in1_data[(i2 * stride_0_0 + in1->size[0] * (i1 * stride_0_1)) +
                     in1->size[0] * in1->size[1] * i] -
            in2_data[(i2 * stride_1_0 + in2->size[0] * (i1 * stride_1_1)) +
                     in2->size[0] * in2->size[1] * i];
      }
    }
  }
  b_abs(b_in1, in1);
  emxFree_real32_T(&b_in1);
}

static void bloques8(const emxArray_uint8_T *im, emxArray_real32_T *q)
{
  emxArray_real32_T *c_im;
  emxArray_real32_T *r;
  emxArray_real32_T *r1;
  emxArray_uint8_T *b_im;
  float *c_im_data;
  float *q_data;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int i1;
  int i2;
  int loop_ub;
  int nc;
  int nf;
  const unsigned char *im_data;
  unsigned char *b_im_data;
  im_data = im->data;
  /*  Promedio de cada bloque de 8x8 px por canal (single): una version chica de
   * la imagen. */
  nf = (int)floor((double)im->size[0] / 8.0);
  nc = (int)floor((double)im->size[1] / 8.0);
  loop_ub = nf << 3;
  b_loop_ub = nc << 3;
  emxInit_uint8_T(&b_im, 3);
  c_loop_ub = b_im->size[0] * b_im->size[1] * b_im->size[2];
  b_im->size[0] = loop_ub;
  b_im->size[1] = b_loop_ub;
  b_im->size[2] = 3;
  emxEnsureCapacity_uint8_T(b_im, c_loop_ub);
  b_im_data = b_im->data;
  for (i = 0; i < 3; i++) {
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        b_im_data[(i2 + b_im->size[0] * i1) +
                  b_im->size[0] * b_im->size[1] * i] =
            im_data[(i2 + im->size[0] * i1) + im->size[0] * im->size[1] * i];
      }
    }
  }
  emxInit_real32_T(&c_im, 5);
  c_loop_ub = c_im->size[0] * c_im->size[1] * c_im->size[2] * c_im->size[3] *
              c_im->size[4];
  c_im->size[0] = 8;
  c_im->size[1] = nf;
  c_im->size[2] = 8;
  c_im->size[3] = nc;
  c_im->size[4] = 3;
  emxEnsureCapacity_real32_T(c_im, c_loop_ub);
  c_im_data = c_im->data;
  c_loop_ub = (nf << 6) * nc * 3;
  for (i = 0; i < c_loop_ub; i++) {
    c_im_data[i] = b_im_data[i];
  }
  emxFree_uint8_T(&b_im);
  emxInit_real32_T(&r, 5);
  c_sum(c_im, r);
  emxFree_real32_T(&c_im);
  emxInit_real32_T(&r1, 5);
  d_sum(r, r1);
  c_im_data = r1->data;
  emxFree_real32_T(&r);
  c_loop_ub = q->size[0] * q->size[1] * q->size[2];
  q->size[0] = nf;
  q->size[1] = nc;
  q->size[2] = 3;
  emxEnsureCapacity_real32_T(q, c_loop_ub);
  q_data = q->data;
  c_loop_ub = nf * nc * 3;
  for (i = 0; i < c_loop_ub; i++) {
    q_data[i] = c_im_data[i] / 64.0F;
  }
  emxFree_real32_T(&r1);
}

void procesar_frame(const unsigned char rgb[8227008], bool cfg_reiniciar,
                    struct_T *out)
{
  static const double K[9] = {1070.28, 0.0,     0.0,     0.0, 1070.5,
                              0.0,     1081.32, 624.312, 1.0};
  static double datos_p[416];
  static double ini_p[32];
  static double num_p[32];
  static double esq_prev[8];
  static double caja[4];
  static double caja_ref[4];
  static double n_p;
  static double reusos;
  static bool mask[2742336];
  static bool hay_caja;
  static bool hay_prev;
  static bool hay_ref;
  emxArray_boolean_T b_dif_data;
  emxArray_boolean_T *c_peq;
  emxArray_boolean_T *mv;
  emxArray_real32_T *b_peq;
  emxArray_real32_T *peq;
  emxArray_uint8_T *b_rgb;
  double M[9];
  double b_K[9];
  double e[8];
  double m;
  double s_tmp;
  double *xy_p_data;
  float *b_peq_data;
  float *peq_data;
  float *ref_data;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int k;
  int loop_ub;
  unsigned char *rgb_data;
  bool dif_data[42780];
  bool encontrado;
  bool *mv_data;
  xy_p_data = xy_p->data;
  ref_data = ref->data;
  /*  Toda la vision de un frame (lo que hacia Juego._procesar con OpenCV): */
  /*    0. la distorsion del lente (cfg.dist) se toma en cuenta sin corregir la
   * imagen completa */
  /*    1. marco verde -> homografia M (suavizada si cfg.suavizar) */
  /*    2. pose de la camara y plano rectificado a la altura de las caras (si
   * hay K) */
  /*    3. piezas: forma y casilla */
  /*  Entradas */
  /*    rgb : frame RGB uint8 del ojo izquierdo, tal cual sale de la camara. */
  /*    K   : 3x3; ceros(3) si no hay calibracion. */
  /*    cfg : struct con lado, lado_marco_mm, altura_cara_mm, verde_bajo (1x3),
   * verde_alto (1x3), */
  /*          azul_dif (piezas azules: 0 = umbral segun la luz, > 0 = umbral
   * fijo de B - max(R,G)), */
  /*          dist (1x5: k1 k2 p1 p2 k3; ceros = no corregir), suavizar, alfa,
   * reiniciar */
  /*          (true = olvidar el suavizado), solo_marco (true = parar despues
   * del paso 1), */
  /*          reusar (true = si el tablero no cambio, repetir las piezas del
   * frame anterior), */
  /*          umbrales (struct de vision.UMBRALES). */
  /*  Salida (struct de tamano fijo, compatible con MATLAB Coder) */
  /*    estado : 0 ok, 1 sin marco (o solo_marco), 2 fallo la pose */
  /*    mask   : mascara verde; si se busco en la ventana, SOLO la ventana (ver
   * ventana) */
  /*    ventana: [x1 y1 x2 y2] (1-based) donde se busco el marco; ceros = imagen
   * completa */
  /*    reusado: true si las piezas se repitieron del ultimo frame analizado
   * (tablero sin cambios) */
  /*    marco  : true si se encontro el marco verde */
  /*    M, mask, plano, altura_mm, nadir_px, y las piezas: n, datos, cont_xy,
   * cont_ini, cont_n */
  /*    (ver analizar_piezas). */
  if (!hay_prev_not_empty || cfg_reiniciar) {
    memset(&esq_prev[0], 0, 8U * sizeof(double));
    hay_prev = false;
    hay_prev_not_empty = true;
    caja[0] = 1.0;
    caja[1] = 1.0;
    caja[2] = 1.0;
    caja[3] = 1.0;
    hay_caja = false;
    loop_ub = ref->size[0] * ref->size[1] * ref->size[2];
    ref->size[0] = 1;
    ref->size[1] = 1;
    ref->size[2] = 3;
    emxEnsureCapacity_real32_T(ref, loop_ub);
    ref_data = ref->data;
    ref_data[0] = 0.0F;
    ref_data[1] = 0.0F;
    ref_data[2] = 0.0F;
    caja_ref[0] = 1.0;
    caja_ref[1] = 1.0;
    caja_ref[2] = 1.0;
    caja_ref[3] = 1.0;
    hay_ref = false;
    reusos = 0.0;
    n_p = 0.0;
    memset(&datos_p[0], 0, 416U * sizeof(double));
    memset(&ini_p[0], 0, 32U * sizeof(double));
    memset(&num_p[0], 0, 32U * sizeof(double));
    xy_p->size[0] = 0;
    xy_p->size[1] = 2;
  }
  /*  La imagen NO se corrige completa: el marco se busca en la cruda y solo sus
   * esquinas se */
  /*  corrigen; el plano rectificado se muestrea directo de la cruda
   * (ocv_warp_perspectiva). */
  /*  Ventana: el marco se busca primero solo alrededor de donde estaba en el
   * frame anterior */
  /*  (VENTANA = fraccion de la imagen; el marco ocupa ~13 %). Si ahi no
   * aparece, en toda la imagen. */
  eye(M);
  encontrado = false;
  loop_ub = out->mask->size[0] * out->mask->size[1];
  out->mask->size[0] = 1242;
  out->mask->size[1] = 2208;
  emxEnsureCapacity_boolean_T(out->mask, loop_ub);
  for (k = 0; k < 2742336; k++) {
    out->mask->data[k] = false;
  }
  emxInit_uint8_T(&b_rgb, 3);
  if (hay_caja) {
    if (caja[1] > caja[3]) {
      i = 0;
      loop_ub = 0;
    } else {
      i = (int)caja[1] - 1;
      loop_ub = (int)caja[3];
    }
    if (caja[0] > caja[2]) {
      i1 = 0;
      b_loop_ub = 0;
    } else {
      i1 = (int)caja[0] - 1;
      b_loop_ub = (int)caja[2];
    }
    c_loop_ub = loop_ub - i;
    loop_ub = b_rgb->size[0] * b_rgb->size[1] * b_rgb->size[2];
    b_rgb->size[0] = c_loop_ub;
    b_loop_ub -= i1;
    b_rgb->size[1] = b_loop_ub;
    b_rgb->size[2] = 3;
    emxEnsureCapacity_uint8_T(b_rgb, loop_ub);
    rgb_data = b_rgb->data;
    for (k = 0; k < 3; k++) {
      for (i2 = 0; i2 < b_loop_ub; i2++) {
        for (i3 = 0; i3 < c_loop_ub; i3++) {
          rgb_data[(i3 + b_rgb->size[0] * i2) +
                   b_rgb->size[0] * b_rgb->size[1] * k] =
              rgb[((i + i3) + 1242 * (i1 + i2)) + 2742336 * k];
        }
      }
    }
    double b_dv[2];
    b_dv[0] = caja[0] - 1.0;
    b_dv[1] = caja[1] - 1.0;
    emxInit_boolean_T(&mv, 2);
    encontrado = homografia_verde(b_rgb, b_dv, mv, M);
    mv_data = mv->data;
    if (encontrado) {
      loop_ub = out->mask->size[0] * out->mask->size[1];
      out->mask->size[0] = mv->size[0];
      out->mask->size[1] = mv->size[1];
      emxEnsureCapacity_boolean_T(out->mask, loop_ub);
      loop_ub = mv->size[0] * mv->size[1];
      for (k = 0; k < loop_ub; k++) {
        out->mask->data[k] = mv_data[k];
      }
      /*  solo la ventana (menos datos de regreso) */
    }
    emxFree_boolean_T(&mv);
  }
  if (!encontrado) {
    encontrado = b_homografia_verde(rgb, M, mask);
    loop_ub = out->mask->size[0] * out->mask->size[1];
    out->mask->size[0] = 1242;
    out->mask->size[1] = 2208;
    emxEnsureCapacity_boolean_T(out->mask, loop_ub);
    for (k = 0; k < 2742336; k++) {
      out->mask->data[k] = mask[k];
    }
  }
  if (encontrado) {
    double bx1;
    double bx2;
    double by1;
    double by2;
    double s;
    /*  caja del borde interno del marco (esquinas de M) agrandada hasta VENTANA
     * de la imagen, */
    /*  con al menos 60 px de margen (ancho de la cinta verde + el cierre 13x13)
     */
    esquinas_desde_homografia(M, e);
    bx1 = b_minimum(&e[0]);
    bx2 = b_maximum(&e[0]);
    by1 = b_minimum(&e[4]);
    by2 = b_maximum(&e[4]);
    s_tmp = bx2 - bx1;
    m = by2 - by1;
    s = s_tmp + m;
    m = fmax((-s + sqrt(s * s - 4.0 * (s_tmp * m - 630737.28))) / 4.0, 60.0);
    caja[0] = fmax(1.0, floor(bx1 - m));
    caja[1] = fmax(1.0, floor(by1 - m));
    caja[2] = fmin(2208.0, ceil(bx2 + m));
    caja[3] = fmin(1242.0, ceil(by2 + m));
    hay_caja = true;
  } else {
    hay_caja = false;
  }
  out->estado = 1.0;
  out->marco = encontrado;
  memcpy(&out->M[0], &M[0], 9U * sizeof(double));
  loop_ub = out->plano->size[0] * out->plano->size[1] * out->plano->size[2];
  out->plano->size[0] = 800;
  out->plano->size[1] = 800;
  out->plano->size[2] = 3;
  emxEnsureCapacity_uint8_T(out->plano, loop_ub);
  for (k = 0; k < 1920000; k++) {
    out->plano->data[k] = 0U;
  }
  out->altura_mm = 0.0;
  out->nadir_px[0] = 0.0;
  out->nadir_px[1] = 0.0;
  out->n = 0.0;
  memset(&out->datos[0], 0, 416U * sizeof(double));
  out->cont_xy->size[0] = 0;
  out->cont_xy->size[1] = 2;
  memset(&out->cont_ini[0], 0, 32U * sizeof(double));
  memset(&out->cont_n[0], 0, 32U * sizeof(double));
  emxInit_real32_T(&peq, 3);
  emxInit_real32_T(&b_peq, 3);
  emxInit_boolean_T(&c_peq, 3);
  if (encontrado) {
    double t[3];
    esquinas_desde_homografia(M, e);
    if (hay_prev) {
      double varargin_1[8];
      for (k = 0; k < 8; k++) {
        varargin_1[k] = fabs(e[k] - esq_prev[k]);
      }
      if (c_maximum(varargin_1) < 40.0) {
        for (k = 0; k < 8; k++) {
          e[k] = 0.7 * esq_prev[k] + 0.3 * e[k];
        }
      }
    }
    memcpy(&esq_prev[0], &e[0], 8U * sizeof(double));
    hay_prev = true;
    ocv_transformacion_perspectiva(e, M);
    memcpy(&out->M[0], &M[0], 9U * sizeof(double));
    esquinas_desde_homografia(M, e);
    encontrado = pose_camara(e, K, M, t);
    if (!encontrado) {
      out->estado = 2.0;
    } else {
      double b_M[9];
      /*  Homografia imagen -> plano rectificado del plano que esta a altura_mm
       * sobre el tablero. */
      b_M[0] = M[0];
      b_M[3] = M[3];
      b_M[6] = M[6] * -5.0 + t[0];
      b_M[1] = M[1];
      b_M[4] = M[4];
      b_M[7] = M[7] * -5.0 + t[1];
      b_M[2] = M[2];
      b_M[5] = M[5];
      b_M[8] = M[8] * -5.0 + t[2];
      memset(&b_K[0], 0, 9U * sizeof(double));
      for (k = 0; k < 3; k++) {
        m = b_K[3 * k];
        loop_ub = 3 * k + 1;
        b_loop_ub = 3 * k + 2;
        for (i2 = 0; i2 < 3; i2++) {
          s_tmp = b_M[i2 + 3 * k];
          m += K[3 * i2] * s_tmp;
          b_K[loop_ub] += K[3 * i2 + 1] * s_tmp;
          b_K[b_loop_ub] += K[3 * i2 + 2] * s_tmp;
        }
        b_K[3 * k] = m;
      }
      mrdiv(b_K, b_M);
      ocv_warp_perspectiva(rgb, b_M, out->plano);
      out->altura_mm = centro_camara(M, t, out->nadir_px);
      /*  Reusar: se compara la imagen CRUDA solo dentro del tablero (caja del
       * borde interno del marco */
      /*  del ultimo frame analizado, 10 px hacia adentro), en bloques de 8x8
       * px, contra la de ese frame */
      /*  (no la del anterior: un cambio lento tambien se acumula). La camara
       * esta fija, asi que el temblor */
      /*  de la homografia no cuenta, ni las manchas de luz fuera del tablero.
       * Sin cambio = menos de 3 */
      /*  bloques con diferencia > 40 en algun canal (una pieza tapa ~16
       * bloques; el ruido de la camara */
      /*  mueve un bloque < 5). Maximo 10 repeticiones seguidas. */
      encontrado = false;
      if (hay_ref && (reusos < 10.0)) {
        double b_dv1[3];
        if (caja_ref[1] > caja_ref[3]) {
          i = 0;
          loop_ub = 0;
        } else {
          i = (int)caja_ref[1] - 1;
          loop_ub = (int)caja_ref[3];
        }
        if (caja_ref[0] > caja_ref[2]) {
          i1 = 0;
          b_loop_ub = 0;
        } else {
          i1 = (int)caja_ref[0] - 1;
          b_loop_ub = (int)caja_ref[2];
        }
        c_loop_ub = loop_ub - i;
        loop_ub = b_rgb->size[0] * b_rgb->size[1] * b_rgb->size[2];
        b_rgb->size[0] = c_loop_ub;
        b_loop_ub -= i1;
        b_rgb->size[1] = b_loop_ub;
        b_rgb->size[2] = 3;
        emxEnsureCapacity_uint8_T(b_rgb, loop_ub);
        rgb_data = b_rgb->data;
        for (k = 0; k < 3; k++) {
          for (i2 = 0; i2 < b_loop_ub; i2++) {
            for (i3 = 0; i3 < c_loop_ub; i3++) {
              rgb_data[(i3 + b_rgb->size[0] * i2) +
                       b_rgb->size[0] * b_rgb->size[1] * k] =
                  rgb[((i + i3) + 1242 * (i1 + i2)) + 2742336 * k];
            }
          }
        }
        bloques8(b_rgb, peq);
        peq_data = peq->data;
        t[0] = peq->size[0];
        b_dv1[0] = ref->size[0];
        t[1] = peq->size[1];
        b_dv1[1] = ref->size[1];
        t[2] = 3.0;
        b_dv1[2] = 3.0;
        if (isequal(t, b_dv1)) {
          if ((peq->size[0] == ref->size[0]) &&
              (peq->size[1] == ref->size[1])) {
            loop_ub = b_peq->size[0] * b_peq->size[1] * b_peq->size[2];
            b_peq->size[0] = peq->size[0];
            b_peq->size[1] = peq->size[1];
            b_peq->size[2] = 3;
            emxEnsureCapacity_real32_T(b_peq, loop_ub);
            b_peq_data = b_peq->data;
            loop_ub = peq->size[0] * peq->size[1] * 3;
            for (k = 0; k < loop_ub; k++) {
              b_peq_data[k] = peq_data[k] - ref_data[k];
            }
            b_abs(b_peq, peq);
            peq_data = peq->data;
          } else {
            binary_expand_op(peq, ref);
            peq_data = peq->data;
          }
          loop_ub = c_peq->size[0] * c_peq->size[1] * c_peq->size[2];
          c_peq->size[0] = peq->size[0];
          c_peq->size[1] = peq->size[1];
          c_peq->size[2] = 3;
          emxEnsureCapacity_boolean_T(c_peq, loop_ub);
          mv_data = c_peq->data;
          loop_ub = peq->size[0] * peq->size[1] * 3;
          for (k = 0; k < loop_ub; k++) {
            mv_data[k] = (peq_data[k] > 40.0F);
          }
          int dif_size[2];
          d_any(c_peq, dif_data, dif_size);
          i4 = dif_size[0] * dif_size[1];
          b_dif_data.data = &dif_data[0];
          b_dif_data.size = &i4;
          b_dif_data.allocatedSize = 42780;
          b_dif_data.numDimensions = 1;
          b_dif_data.canFreeData = false;
          encontrado = (combineVectorElements(&b_dif_data) < 3);
        }
      }
      if (encontrado) {
        reusos++;
        out->n = n_p;
        memcpy(&out->datos[0], &datos_p[0], 416U * sizeof(double));
        loop_ub = out->cont_xy->size[0] * out->cont_xy->size[1];
        out->cont_xy->size[0] = xy_p->size[0];
        out->cont_xy->size[1] = 2;
        emxEnsureCapacity_real_T(out->cont_xy, loop_ub);
        loop_ub = xy_p->size[0] << 1;
        for (k = 0; k < loop_ub; k++) {
          out->cont_xy->data[k] = xy_p_data[k];
        }
        memcpy(&out->cont_ini[0], &ini_p[0], 32U * sizeof(double));
        memcpy(&out->cont_n[0], &num_p[0], 32U * sizeof(double));
      } else {
        out->n = analizar_piezas(out->plano, out->datos, out->cont_xy,
                                 out->cont_ini, out->cont_n);
        n_p = out->n;
        memcpy(&datos_p[0], &out->datos[0], 416U * sizeof(double));
        loop_ub = xy_p->size[0] * xy_p->size[1];
        xy_p->size[0] = out->cont_xy->size[0];
        xy_p->size[1] = 2;
        emxEnsureCapacity_real_T(xy_p, loop_ub);
        xy_p_data = xy_p->data;
        loop_ub = out->cont_xy->size[0] << 1;
        for (k = 0; k < loop_ub; k++) {
          xy_p_data[k] = out->cont_xy->data[k];
        }
        memcpy(&ini_p[0], &out->cont_ini[0], 32U * sizeof(double));
        memcpy(&num_p[0], &out->cont_n[0], 32U * sizeof(double));
        caja_ref[0] = fmax(1.0, ceil(b_minimum(&e[0]) + 10.0));
        caja_ref[1] = fmax(1.0, ceil(b_minimum(&e[4]) + 10.0));
        caja_ref[2] = fmin(2208.0, floor(b_maximum(&e[0]) - 10.0));
        caja_ref[3] = fmin(1242.0, floor(b_maximum(&e[4]) - 10.0));
        if ((caja_ref[2] - caja_ref[0] >= 16.0) &&
            (caja_ref[3] - caja_ref[1] >= 16.0)) {
          hay_ref = true;
          if (caja_ref[1] > caja_ref[3]) {
            i = 0;
            loop_ub = 0;
          } else {
            i = (int)caja_ref[1] - 1;
            loop_ub = (int)caja_ref[3];
          }
          if (caja_ref[0] > caja_ref[2]) {
            i1 = 0;
            b_loop_ub = 0;
          } else {
            i1 = (int)caja_ref[0] - 1;
            b_loop_ub = (int)caja_ref[2];
          }
          c_loop_ub = loop_ub - i;
          loop_ub = b_rgb->size[0] * b_rgb->size[1] * b_rgb->size[2];
          b_rgb->size[0] = c_loop_ub;
          b_loop_ub -= i1;
          b_rgb->size[1] = b_loop_ub;
          b_rgb->size[2] = 3;
          emxEnsureCapacity_uint8_T(b_rgb, loop_ub);
          rgb_data = b_rgb->data;
          for (k = 0; k < 3; k++) {
            for (i2 = 0; i2 < b_loop_ub; i2++) {
              for (i3 = 0; i3 < c_loop_ub; i3++) {
                rgb_data[(i3 + b_rgb->size[0] * i2) +
                         b_rgb->size[0] * b_rgb->size[1] * k] =
                    rgb[((i + i3) + 1242 * (i1 + i2)) + 2742336 * k];
              }
            }
          }
          bloques8(b_rgb, ref);
        } else {
          hay_ref = false;
        }
        reusos = 0.0;
      }
      out->estado = 0.0;
    }
  }
  emxFree_boolean_T(&c_peq);
  emxFree_real32_T(&b_peq);
  emxFree_uint8_T(&b_rgb);
  emxFree_real32_T(&peq);
}

void procesar_frame_emx_free(void)
{
  emxFree_real32_T(&ref);
  emxFree_real_T(&xy_p);
}

void procesar_frame_emx_init(void)
{
  emxInit_real32_T(&ref, 3);
  emxInit_real_T(&xy_p, 2);
}

void procesar_frame_init(void)
{
  hay_prev_not_empty = false;
}

/* End of code generation (procesar_frame.c) */
