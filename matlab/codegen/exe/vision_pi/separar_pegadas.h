/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * separar_pegadas.h
 *
 * Code generation for function 'separar_pegadas'
 *
 */

#ifndef SEPARAR_PEGADAS_H
#define SEPARAR_PEGADAS_H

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
void separar_pegadas(emxArray_boolean_T *mask);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (separar_pegadas.h) */
