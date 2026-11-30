/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * primer_pixel.h
 *
 * Code generation for function 'primer_pixel'
 *
 */

#ifndef PRIMER_PIXEL_H
#define PRIMER_PIXEL_H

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
void primer_pixel(const emxArray_real_T *L, double n, emxArray_real_T *xs,
                  emxArray_real_T *ys, emxArray_real_T *cuenta);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (primer_pixel.h) */
