/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * useConstantDim.h
 *
 * Code generation for function 'useConstantDim'
 *
 */

#ifndef USECONSTANTDIM_H
#define USECONSTANTDIM_H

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
void b_useConstantDim(float varargin_2[2768832]);

void c_useConstantDim(float varargin_2[2757240]);

void useConstantDim(emxArray_real32_T *varargin_2, int varargin_3);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (useConstantDim.h) */
