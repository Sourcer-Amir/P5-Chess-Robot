/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ixfun.h
 *
 * Code generation for function 'ixfun'
 *
 */

#ifndef IXFUN_H
#define IXFUN_H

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
void expand_max(const emxArray_uint8_T *a, const emxArray_uint8_T *b,
                emxArray_uint8_T *c);

void expand_min(const emxArray_uint8_T *a, const emxArray_uint8_T *b,
                emxArray_uint8_T *c);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (ixfun.h) */
