/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv_centroide.h
 *
 * Code generation for function 'ocv_centroide'
 *
 */

#ifndef OCV_CENTROIDE_H
#define OCV_CENTROIDE_H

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
double binary_expand_op_32(const emxArray_real_T *in1,
                           const emxArray_real_T *in2,
                           const emxArray_real_T *in3, double in4);

double binary_expand_op_33(const emxArray_real_T *in1,
                           const emxArray_real_T *in2,
                           const emxArray_real_T *in3, double in4);

void binary_expand_op_34(emxArray_real_T *in1, const emxArray_real_T *in2,
                         const emxArray_real_T *in3,
                         const emxArray_real_T *in4);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (ocv_centroide.h) */
