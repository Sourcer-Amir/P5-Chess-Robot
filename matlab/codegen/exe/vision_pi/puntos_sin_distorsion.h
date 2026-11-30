/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * puntos_sin_distorsion.h
 *
 * Code generation for function 'puntos_sin_distorsion'
 *
 */

#ifndef PUNTOS_SIN_DISTORSION_H
#define PUNTOS_SIN_DISTORSION_H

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
void puntos_sin_distorsion(const emxArray_real_T *p, emxArray_real_T *q);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (puntos_sin_distorsion.h) */
