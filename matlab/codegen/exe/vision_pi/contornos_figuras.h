/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * contornos_figuras.h
 *
 * Code generation for function 'contornos_figuras'
 *
 */

#ifndef CONTORNOS_FIGURAS_H
#define CONTORNOS_FIGURAS_H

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
double contornos_figuras(const emxArray_boolean_T *m, emxArray_real_T *L,
                         emxArray_real_T *xs, emxArray_real_T *ys,
                         emxArray_real_T *cuenta, emxArray_boolean_T *mp);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (contornos_figuras.h) */
