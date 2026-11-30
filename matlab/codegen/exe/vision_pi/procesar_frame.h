/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * procesar_frame.h
 *
 * Code generation for function 'procesar_frame'
 *
 */

#ifndef PROCESAR_FRAME_H
#define PROCESAR_FRAME_H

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
void procesar_frame(const unsigned char rgb[8227008], bool cfg_reiniciar,
                    struct_T *out);

void procesar_frame_emx_free(void);

void procesar_frame_emx_init(void);

void procesar_frame_init(void);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (procesar_frame.h) */
