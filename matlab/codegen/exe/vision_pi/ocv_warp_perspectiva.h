/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * ocv_warp_perspectiva.h
 *
 * Code generation for function 'ocv_warp_perspectiva'
 *
 */

#ifndef OCV_WARP_PERSPECTIVA_H
#define OCV_WARP_PERSPECTIVA_H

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
void ocv_warp_perspectiva(const unsigned char img[8227008], const double M[9],
                          emxArray_uint8_T *out);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (ocv_warp_perspectiva.h) */
