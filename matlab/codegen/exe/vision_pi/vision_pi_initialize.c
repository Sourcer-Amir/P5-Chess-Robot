/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * vision_pi_initialize.c
 *
 * Code generation for function 'vision_pi_initialize'
 *
 */

/* Include files */
#include "vision_pi_initialize.h"
#include "CoderTimeAPI.h"
#include "procesar_frame.h"
#include "rt_nonfinite.h"
#include "vision_pi_data.h"
#include "omp.h"

/* Function Definitions */
void vision_pi_initialize(void)
{
  omp_init_nest_lock(&vision_pi_nestLockGlobal);
  procesar_frame_emx_init();
  c_CoderTimeAPI_callCoderClockGe();
  procesar_frame_init();
  /* user code (Initialize function Body) */
  {
    mwRaspiInit();
    MW_launchPyserver();
  }

  isInitialized_vision_pi = true;
}

/* End of code generation (vision_pi_initialize.c) */
