/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * centro_camara.h
 *
 * Code generation for function 'centro_camara'
 *
 */

#ifndef CENTRO_CAMARA_H
#define CENTRO_CAMARA_H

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
double centro_camara(const double R[9], const double t[3], double nadir[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (centro_camara.h) */
