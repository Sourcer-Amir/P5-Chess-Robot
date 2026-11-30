/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * esquinas_desde_homografia.h
 *
 * Code generation for function 'esquinas_desde_homografia'
 *
 */

#ifndef ESQUINAS_DESDE_HOMOGRAFIA_H
#define ESQUINAS_DESDE_HOMOGRAFIA_H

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
void esquinas_desde_homografia(const double M[9], double esq[8]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (esquinas_desde_homografia.h) */
