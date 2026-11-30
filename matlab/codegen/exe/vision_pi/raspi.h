/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * raspi.h
 *
 * Code generation for function 'raspi'
 *
 */

#ifndef RASPI_H
#define RASPI_H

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
void raspi_displayImage(raspi *obj, const unsigned char img[1080000]);

void raspi_raspi(raspi *obj);

void raspi_webcam(raspi_internal_codegen_webcam **iobj_0);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (raspi.h) */
