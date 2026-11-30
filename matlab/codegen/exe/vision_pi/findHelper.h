/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * findHelper.h
 *
 * Code generation for function 'findHelper'
 *
 */

#ifndef FINDHELPER_H
#define FINDHELPER_H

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
int b_findHelper(const bool x_data[], int x_size, int i_data[]);

void c_findHelper(const bool x_data[], const int x_size[2], int i_data[],
                  int i_size[2]);

void d_findHelper(const bool x[2742336], emxArray_int32_T *i);

int e_findHelper(const bool x[1242], int i_data[]);

void f_findHelper(const bool x[2208], int i_data[], int i_size[2]);

void findHelper(const emxArray_boolean_T *x, emxArray_int32_T *i);

int g_findHelper(const bool x[511], int i_data[]);

void h_findHelper(const emxArray_boolean_T *x, emxArray_int32_T *i,
                  emxArray_int32_T *j);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (findHelper.h) */
