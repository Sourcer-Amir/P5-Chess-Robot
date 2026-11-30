/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sortrows.h
 *
 * Code generation for function 'sortrows'
 *
 */

#ifndef SORTROWS_H
#define SORTROWS_H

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
void sortrows(emxArray_real_T *y, emxArray_real_T *ndx);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (sortrows.h) */
