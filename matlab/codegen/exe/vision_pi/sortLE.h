/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * sortLE.h
 *
 * Code generation for function 'sortLE'
 *
 */

#ifndef SORTLE_H
#define SORTLE_H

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
bool sortLE(const emxArray_real_T *v, const int dir_data[],
            const int dir_size[2], int idx1, int idx2);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (sortLE.h) */
