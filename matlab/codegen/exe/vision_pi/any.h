/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * any.h
 *
 * Code generation for function 'any'
 *
 */

#ifndef ANY_H
#define ANY_H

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
int any(const emxArray_boolean_T *x, bool y_data[]);

void b_any(const bool x[2742336], bool y[1242]);

bool c_any(const bool x[6]);

void d_any(const emxArray_boolean_T *x, bool y_data[], int y_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (any.h) */
