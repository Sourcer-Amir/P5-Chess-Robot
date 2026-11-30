/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * raspi.c
 *
 * Code generation for function 'raspi'
 *
 */

/* Include files */
#include "raspi.h"
#include "rt_nonfinite.h"
#include "vision_pi_internal_types.h"
#include "MW_SDL_video_display.h"

/* Function Definitions */
void raspi_displayImage(raspi *obj, const unsigned char img[1080000])
{
  static unsigned char varargin_1[360000];
  static unsigned char varargin_2[360000];
  static unsigned char varargin_3[360000];
  int i;
  int i1;
  for (i = 0; i < 360; i++) {
    for (i1 = 0; i1 < 1000; i1++) {
      int b_varargin_1_tmp;
      int varargin_1_tmp;
      varargin_1_tmp = i + 360 * i1;
      b_varargin_1_tmp = i1 + 1000 * i;
      varargin_1[b_varargin_1_tmp] = img[varargin_1_tmp];
      varargin_2[b_varargin_1_tmp] = img[varargin_1_tmp + 360000];
      varargin_3[b_varargin_1_tmp] = img[varargin_1_tmp + 720000];
    }
  }
  if (obj->RaspiDisplay.isInitialized != 1) {
    obj->RaspiDisplay.isInitialized = 1;
    obj->RaspiDisplay.PixelFormatEnum = 1;
    MW_SDL_videoDisplayInit(obj->RaspiDisplay.PixelFormatEnum, 1, 1, 1000.0,
                            360.0);
  }
  MW_SDL_videoDisplayOutput(&varargin_1[0], &varargin_2[0], &varargin_3[0]);
}

void raspi_raspi(raspi *obj)
{
  obj->RaspiDisplay.isInitialized = 0;
}

void raspi_webcam(raspi_internal_codegen_webcam **iobj_0)
{
  static const char cv[11] = {'/', 'd', 'e', 'v', '/', 'v',
                              'i', 'd', 'e', 'o', '0'};
  int i;
  (*iobj_0)->Initialized = false;
  for (i = 0; i < 11; i++) {
    (*iobj_0)->DeviceName[i] = cv[i];
  }
  (*iobj_0)->isInitialized = 0;
  (*iobj_0)->DeviceNumber = 0U;
  (*iobj_0)->searchMode = 0.0;
  (*iobj_0)->matlabCodegenIsDeleted = false;
}

/* End of code generation (raspi.c) */
