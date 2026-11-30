/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * contar_esquinas.h
 *
 * Code generation for function 'contar_esquinas'
 *
 */

#ifndef CONTAR_ESQUINAS_H
#define CONTAR_ESQUINAS_H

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
void b_minus(emxArray_real_T *in1, const emxArray_real_T *in2);

void binary_expand_op_31(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3);

void dp_pila(const emxArray_real_T *P, double tol, emxArray_boolean_T *keep);

void times(emxArray_real_T *in1, const emxArray_real_T *in2);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (contar_esquinas.h) */
