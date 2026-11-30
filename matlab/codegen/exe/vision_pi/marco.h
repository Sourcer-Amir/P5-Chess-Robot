/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * marco.h
 *
 * Code generation for function 'marco'
 *
 */

#ifndef MARCO_H
#define MARCO_H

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
bool b_marco_homografia(const unsigned char rgb[8227008], double M[9],
                        bool mask[2742336]);

double marco_centro_camara(const double R[9], const double t[3],
                           double nadir[2]);

void marco_esquinas(const double M[9], double esq[8]);

bool marco_homografia(const emxArray_uint8_T *rgb, const double desp[2],
                      emxArray_boolean_T *mask, double M[9]);

bool marco_pose(const double esq[8], const double K[9], double R[9],
                double t[3]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (marco.h) */
