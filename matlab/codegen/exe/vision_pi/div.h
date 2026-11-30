/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * div.h
 *
 * Code generation for function 'div'
 *
 */

#ifndef DIV_H
#define DIV_H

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
void binary_expand_op_10(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3, const emxArray_real_T *in4,
                         const emxArray_real_T *in5,
                         const emxArray_real_T *in6);

void binary_expand_op_11(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3, const emxArray_real_T *in4,
                         const emxArray_real_T *in5,
                         const emxArray_real_T *in6);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (div.h) */
