/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * dibujar_vista.h
 *
 * Code generation for function 'dibujar_vista'
 *
 */

#ifndef DIBUJAR_VISTA_H
#define DIBUJAR_VISTA_H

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
void dibujar_vista(const unsigned char izq[8227008], double out_estado,
                   bool out_marco, const double out_M[9],
                   const emxArray_uint8_T *out_plano, double out_altura_mm,
                   double out_n, const double out_datos[416],
                   const emxArray_real_T *out_cont_xy,
                   const double out_cont_ini[32], const double out_cont_n[32],
                   const char s[64], double fps, unsigned char img[1080000]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (dibujar_vista.h) */
