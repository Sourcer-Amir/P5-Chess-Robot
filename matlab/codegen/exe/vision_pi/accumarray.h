/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * accumarray.h
 *
 * Code generation for function 'accumarray'
 *
 */

#ifndef ACCUMARRAY_H
#define ACCUMARRAY_H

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
void accumarray(const emxArray_real_T *subs, const double sz[2],
                emxArray_real_T *A);

void b_accumarray(const emxArray_real_T *subs, double A[511]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (accumarray.h) */
