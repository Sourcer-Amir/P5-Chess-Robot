/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * vision_pi_data.h
 *
 * Code generation for function 'vision_pi_data'
 *
 */

#ifndef VISION_PI_DATA_H
#define VISION_PI_DATA_H

/* Include files */
#include "rtwtypes.h"
#include "omp.h"
#include <stddef.h>
#include <stdlib.h>

/* Custom Header Code */
#include "MW_raspi_init.h"
#include "linuxTimeLogger.h"
#include "MW_Pyserver_control.h"
/* Variable Declarations */
extern double freq;
extern bool freq_not_empty;
extern omp_nest_lock_t vision_pi_nestLockGlobal;
extern const double dv[255];
extern const double dv1[255];
extern const double dv2[12];
extern bool isInitialized_vision_pi;

#endif
/* End of code generation (vision_pi_data.h) */
