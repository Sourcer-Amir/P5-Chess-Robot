/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * bwlabel.h
 *
 * Code generation for function 'bwlabel'
 *
 */

#ifndef BWLABEL_H
#define BWLABEL_H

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
double b_bwlabel(const emxArray_boolean_T *varargin_1, emxArray_real_T *L);

double bwlabel(const emxArray_boolean_T *varargin_1, emxArray_real_T *L);

double c_labelingWu_parallel(const bool im[2742336], double L[2742336]);

double d_labelingWu_parallel(const bool im[2742336], double L[2742336]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (bwlabel.h) */
