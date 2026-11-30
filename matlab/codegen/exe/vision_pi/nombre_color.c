/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * nombre_color.c
 *
 * Code generation for function 'nombre_color'
 *
 */

/* Include files */
#include "nombre_color.h"
#include "cat.h"
#include "rt_nonfinite.h"
#include "vision_pi_data.h"
#include <math.h>

/* Function Definitions */
double nombre_color(const double rgb[3])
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

/* End of code generation (nombre_color.c) */
