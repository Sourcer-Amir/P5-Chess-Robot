/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * analizar_piezas.h
 *
 * Code generation for function 'analizar_piezas'
 *
 */

#ifndef ANALIZAR_PIEZAS_H
#define ANALIZAR_PIEZAS_H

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
double analizar_piezas(const emxArray_uint8_T *plano, double datos[416],
                       emxArray_real_T *cont_xy, double cont_ini[32],
                       double cont_n[32]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (analizar_piezas.h) */
