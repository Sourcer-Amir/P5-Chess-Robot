/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * pose_camara.h
 *
 * Code generation for function 'pose_camara'
 *
 */

#ifndef POSE_CAMARA_H
#define POSE_CAMARA_H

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
bool pose_camara(const double esq[8], const double K[9], double R[9],
                 double t[3]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (pose_camara.h) */
