/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * hsv_mascara.h
 *
 * Code generation for function 'hsv_mascara'
 *
 */

#ifndef HSV_MASCARA_H
#define HSV_MASCARA_H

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
void b_hsv_mascara(const unsigned char rgb[8227008], bool m[2742336]);

void c_hsv_mascara(const emxArray_uint8_T *rgb, emxArray_boolean_T *m);

void hsv_mascara(const emxArray_uint8_T *rgb, emxArray_boolean_T *m);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (hsv_mascara.h) */
