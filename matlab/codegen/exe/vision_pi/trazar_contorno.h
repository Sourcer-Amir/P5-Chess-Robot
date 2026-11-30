/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * trazar_contorno.h
 *
 * Code generation for function 'trazar_contorno'
 *
 */

#ifndef TRAZAR_CONTORNO_H
#define TRAZAR_CONTORNO_H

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
void b_trazar_contorno(const emxArray_boolean_T *m, double x0, double b_y0,
                       emxArray_real_T *P);

void trazar_contorno(const emxArray_boolean_T *m, double x0, double b_y0,
                     emxArray_real_T *P);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (trazar_contorno.h) */
