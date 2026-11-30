/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xdotc.h
 *
 * Code generation for function 'xdotc'
 *
 */

#ifndef XDOTC_H
#define XDOTC_H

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
double xdotc(int n, const double x[9], int ix0, const double y[9], int iy0);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (xdotc.h) */
