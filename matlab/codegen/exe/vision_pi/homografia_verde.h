/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * homografia_verde.h
 *
 * Code generation for function 'homografia_verde'
 *
 */

#ifndef HOMOGRAFIA_VERDE_H
#define HOMOGRAFIA_VERDE_H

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
bool b_homografia_verde(const unsigned char rgb[8227008], double M[9],
                        bool mask[2742336]);

bool homografia_verde(const emxArray_uint8_T *rgb, const double desp[2],
                      emxArray_boolean_T *mask, double M[9]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (homografia_verde.h) */
