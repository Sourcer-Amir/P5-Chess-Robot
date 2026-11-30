/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv_aprox_poligono.h
 *
 * Code generation for function 'ocv_aprox_poligono'
 *
 */

#ifndef OCV_APROX_POLIGONO_H
#define OCV_APROX_POLIGONO_H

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
void ocv_aprox_poligono(const emxArray_real_T *P, double eps,
                        emxArray_real_T *Q);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (ocv_aprox_poligono.h) */
