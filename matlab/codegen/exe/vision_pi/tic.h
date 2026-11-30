/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * tic.h
 *
 * Code generation for function 'tic'
 *
 */

#ifndef TIC_H
#define TIC_H

/* Include files */
#include "rtwtypes.h"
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
double tic(double *tstart_tv_nsec);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (tic.h) */
