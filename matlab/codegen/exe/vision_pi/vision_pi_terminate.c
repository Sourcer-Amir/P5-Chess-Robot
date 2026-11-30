/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * vision_pi_terminate.c
 *
 * Code generation for function 'vision_pi_terminate'
 *
 */

/* Include files */
#include "vision_pi_terminate.h"
#include "procesar_frame.h"
#include "rt_nonfinite.h"
#include "vision_pi_data.h"
#include "omp.h"

/* Function Definitions */
void vision_pi_terminate(void)
{
  procesar_frame_emx_free();
  /* user code (Terminate function Body) */
  {
    MW_killPyserver();
    mwRaspiTerminate();
  }

  omp_destroy_nest_lock(&vision_pi_nestLockGlobal);
  isInitialized_vision_pi = false;
}

/* End of code generation (vision_pi_terminate.c) */
