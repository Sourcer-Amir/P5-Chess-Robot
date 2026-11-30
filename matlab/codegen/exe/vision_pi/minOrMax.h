/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * minOrMax.h
 *
 * Code generation for function 'minOrMax'
 *
 */

#ifndef MINORMAX_H
#define MINORMAX_H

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
double b_maximum(const double x[4]);

void b_maximum2(const emxArray_int16_T *x, const emxArray_int16_T *y,
                emxArray_int16_T *ex);

double b_minimum(const double x[4]);

double c_maximum(const double x[8]);

double c_minimum(const emxArray_real_T *x);

double d_maximum(const emxArray_real_T *x);

double e_maximum(const emxArray_real_T *x, int *idx);

double maximum(const double x[4], int *idx);

void maximum2(const emxArray_uint8_T *x, const emxArray_uint8_T *y,
              emxArray_uint8_T *ex);

double minimum(const double x[4], int *idx);

void minimum2(const emxArray_uint8_T *x, const emxArray_uint8_T *y,
              emxArray_uint8_T *ex);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (minOrMax.h) */
