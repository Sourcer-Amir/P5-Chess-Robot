/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * _coder_vision_pi_api.h
 *
 * Code generation for function 'vision_pi'
 *
 */

#ifndef _CODER_VISION_PI_API_H
#define _CODER_VISION_PI_API_H

/* Include files */
#include "emlrt.h"
#include "mex.h"
#include "tmwtypes.h"
#include <string.h>

/* Variable Declarations */
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void vision_pi(void);

void vision_pi_api(void);

void vision_pi_atexit(void);

void vision_pi_initialize(void);

void vision_pi_terminate(void);

void vision_pi_xil_shutdown(void);

void vision_pi_xil_terminate(void);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (_coder_vision_pi_api.h) */
