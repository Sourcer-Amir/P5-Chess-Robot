/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * morf.h
 *
 * Code generation for function 'morf'
 *
 */

#ifndef MORF_H
#define MORF_H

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
void b_morf(emxArray_boolean_T *m);

void c_caja_filas(const bool m[2742336], bool erosionar, bool out[2742336]);

void c_morf(emxArray_boolean_T *m);

void caja_columnas(const bool m[2742336], bool erosionar, bool out[2742336]);

void d_morf(emxArray_boolean_T *m);

void e_morf(bool m[2742336]);

void morf(emxArray_boolean_T *m);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (morf.h) */
