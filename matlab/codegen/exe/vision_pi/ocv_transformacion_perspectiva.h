/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv_transformacion_perspectiva.h
 *
 * Code generation for function 'ocv_transformacion_perspectiva'
 *
 */

#ifndef OCV_TRANSFORMACION_PERSPECTIVA_H
#define OCV_TRANSFORMACION_PERSPECTIVA_H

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
void ocv_transformacion_perspectiva(const double src[8], double M[9]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (ocv_transformacion_perspectiva.h) */
