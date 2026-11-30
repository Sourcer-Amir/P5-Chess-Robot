/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * webcam.h
 *
 * Code generation for function 'webcam'
 *
 */

#ifndef WEBCAM_H
#define WEBCAM_H

/* Include files */
#include "rtwtypes.h"
#include "vision_pi_internal_types.h"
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
void webcam_snapshot(raspi_internal_codegen_webcam *obj,
                     unsigned char image[16454016]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (webcam.h) */
