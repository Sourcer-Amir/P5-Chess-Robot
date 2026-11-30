/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv.h
 *
 * Code generation for function 'ocv'
 *
 */

#ifndef OCV_H
#define OCV_H

/* Include files */
#include "rtwtypes.h"
#include "vision_pi_types.h"
#include <stddef.h>
#include <stdlib.h>

/* Custom Header Code */
#include "MW_raspi_init.h"
#include "linuxTimeLogger.h"
#include "MW_Pyserver_control.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void b_ocv_en_rango(const unsigned char rgb[8227008], bool m[2742336]);

void b_ocv_morf(emxArray_boolean_T *m);

void b_ocv_trazar_contorno(const emxArray_boolean_T *m, double x0, double b_y0,
                           emxArray_real_T *P);

double binary_expand_op_32(const emxArray_real_T *in1,
                           const emxArray_real_T *in2,
                           const emxArray_real_T *in3, double in4);

double binary_expand_op_33(const emxArray_real_T *in1,
                           const emxArray_real_T *in2,
                           const emxArray_real_T *in3, double in4);

void binary_expand_op_34(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3,
                         const emxArray_real_T *in4);

void c_ocv_caja_filas(const bool m[2742336], bool erosionar, bool out[2742336]);

void c_ocv_en_rango(const emxArray_uint8_T *rgb, emxArray_boolean_T *m);

void c_ocv_morf(emxArray_boolean_T *m);

void d_ocv_morf(emxArray_boolean_T *m);

void e_ocv_morf(bool m[2742336]);

void ocv_aprox_poligono(const emxArray_real_T *P, double eps,
                        emxArray_real_T *Q);

void ocv_caja_columnas(const bool m[2742336], bool erosionar,
                       bool out[2742336]);

double ocv_contornos(const emxArray_boolean_T *m, emxArray_real_T *L,
                     emxArray_real_T *xs, emxArray_real_T *ys,
                     emxArray_real_T *cuenta, emxArray_boolean_T *mp);

void ocv_en_rango(const emxArray_uint8_T *rgb, emxArray_boolean_T *m);

void ocv_morf(emxArray_boolean_T *m);

void ocv_sin_distorsion(const emxArray_real_T *p, emxArray_real_T *q);

void ocv_transformacion_perspectiva(const double src[8], double M[9]);

void ocv_trazar_contorno(const emxArray_boolean_T *m, double x0, double b_y0,
                         emxArray_real_T *P);

void ocv_warp_perspectiva(const unsigned char img[8227008], const double M[9],
                          emxArray_uint8_T *out);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (ocv.h) */
