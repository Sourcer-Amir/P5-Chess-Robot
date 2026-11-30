/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * rasgos_forma.h
 *
 * Code generation for function 'rasgos_forma'
 *
 */

#ifndef RASGOS_FORMA_H
#define RASGOS_FORMA_H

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
double rasgos_forma(const emxArray_real_T *P, double *r_relleno,
                    double *r_solidez, double *r_circ, double *r_vertices,
                    double *r_entrantes);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (rasgos_forma.h) */
