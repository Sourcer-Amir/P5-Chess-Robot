/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * find.h
 *
 * Code generation for function 'find'
 *
 */

#ifndef FIND_H
#define FIND_H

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
void binary_expand_op_7(emxArray_int32_T *in1, const short in2[2],
                        const emxArray_uint8_T *in3,
                        const emxArray_uint8_T *in4,
                        const emxArray_uint8_T *in5);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (find.h) */
