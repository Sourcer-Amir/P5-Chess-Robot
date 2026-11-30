/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * vision_pi_internal_types.h
 *
 * Code generation for function 'vision_pi'
 *
 */

#ifndef VISION_PI_INTERNAL_TYPES_H
#define VISION_PI_INTERNAL_TYPES_H

/* Include files */
#include "rtwtypes.h"
#include "vision_pi_types.h"

/* Custom Header Code */
#include "MW_raspi_init.h"
#include "linuxTimeLogger.h"
#include "MW_Pyserver_control.h"
/* Type Definitions */
#ifndef c_typedef_raspi_internal_codege
#define c_typedef_raspi_internal_codege
typedef struct {
  bool matlabCodegenIsDeleted;
  int isInitialized;
  bool isSetupComplete;
  bool Initialized;
  unsigned char DeviceNumber;
  double searchMode;
  char DeviceName[11];
  char MethodName[8];
  unsigned char Count;
} raspi_internal_codegen_webcam;
#endif /* c_typedef_raspi_internal_codege */

#ifndef c_typedef_c_raspi_internal_code
#define c_typedef_c_raspi_internal_code
typedef struct {
  int isInitialized;
  int PixelFormatEnum;
} c_raspi_internal_codegen_SDLVid;
#endif /* c_typedef_c_raspi_internal_code */

#ifndef typedef_raspi
#define typedef_raspi
typedef struct {
  c_raspi_internal_codegen_SDLVid RaspiDisplay;
} raspi;
#endif /* typedef_raspi */

#endif
/* End of code generation (vision_pi_internal_types.h) */
