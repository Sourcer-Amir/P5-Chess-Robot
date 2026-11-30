/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * webcam.c
 *
 * Code generation for function 'webcam'
 *
 */

/* Include files */
#include "webcam.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_internal_types.h"
#include "vision_pi_types.h"
#include "MW_availableWebcam.h"
#include "MW_v4l2_cam.h"
#include <stdio.h>
#include <string.h>

/* Function Declarations */
static void webcam_stepImpl(const raspi_internal_codegen_webcam *obj,
                            emxArray_uint8_T *image, double ts_data[],
                            int ts_size[2]);

/* Function Definitions */
static void webcam_stepImpl(const raspi_internal_codegen_webcam *obj,
                            emxArray_uint8_T *image, double ts_data[],
                            int ts_size[2])
{
  static const char cv[128] = {
      '\x00', '\x01', '\x02', '\x03', '\x04', '\x05', '\x06', '\a',   '\b',
      '\t',   '\n',   '\v',   '\f',   '\r',   '\x0e', '\x0f', '\x10', '\x11',
      '\x12', '\x13', '\x14', '\x15', '\x16', '\x17', '\x18', '\x19', '\x1a',
      '\x1b', '\x1c', '\x1d', '\x1e', '\x1f', ' ',    '!',    '\"',   '#',
      '$',    '%',    '&',    '\'',   '(',    ')',    '*',    '+',    ',',
      '-',    '.',    '/',    '0',    '1',    '2',    '3',    '4',    '5',
      '6',    '7',    '8',    '9',    ':',    ';',    '<',    '=',    '>',
      '?',    '@',    'a',    'b',    'c',    'd',    'e',    'f',    'g',
      'h',    'i',    'j',    'k',    'l',    'm',    'n',    'o',    'p',
      'q',    'r',    's',    't',    'u',    'v',    'w',    'x',    'y',
      'z',    '[',    '\\',   ']',    '^',    '_',    '`',    'a',    'b',
      'c',    'd',    'e',    'f',    'g',    'h',    'i',    'j',    'k',
      'l',    'm',    'n',    'o',    'p',    'q',    'r',    's',    't',
      'u',    'v',    'w',    'x',    'y',    'z',    '{',    '|',    '}',
      '~',    '\x7f'};
  static const char cv1[8] = {'s', 'n', 'a', 'p', 's', 'h', 'o', 't'};
  static unsigned char pln0[5484672];
  static unsigned char pln1[5484672];
  static unsigned char pln2[5484672];
  int i;
  int i1;
  int i2;
  int idx;
  int loop_ub;
  unsigned char *image_data;
  loop_ub = image->size[0] * image->size[1] * image->size[2] * image->size[3];
  image->size[0] = 1242;
  image->size[1] = 4416;
  image->size[2] = 3;
  image->size[3] = obj->Count;
  emxEnsureCapacity_uint8_T(image, loop_ub);
  image_data = image->data;
  ts_size[0] = 1;
  ts_size[1] = obj->Count;
  loop_ub = obj->Count;
  if (loop_ub - 1 >= 0) {
    memset(&ts_data[0], 0, (unsigned int)loop_ub * sizeof(double));
  }
  i = obj->Count;
  for (idx = 0; idx < i; idx++) {
    if (obj->Initialized) {
      bool b_bool;
      b_bool = false;
      loop_ub = 0;
      int exitg1;
      do {
        exitg1 = 0;
        if (loop_ub < 8) {
          if (cv[(int)((unsigned char)obj->MethodName[loop_ub] & 127U)] !=
              cv[(int)cv1[loop_ub]]) {
            exitg1 = 1;
          } else {
            loop_ub++;
          }
        } else {
          b_bool = true;
          exitg1 = 1;
        }
      } while (exitg1 == 0);
      if (b_bool) {
        EXT_webcamCapture(1, obj->DeviceNumber, &ts_data[idx], &pln0[0],
                          &pln1[0], &pln2[0]);
      }
      for (i1 = 0; i1 < 4416; i1++) {
        for (i2 = 0; i2 < 1242; i2++) {
          int i3;
          loop_ub = i1 + 4416 * i2;
          i3 = (i2 + 1242 * i1) + 16454016 * idx;
          image_data[i3] = pln0[loop_ub];
          image_data[i3 + 5484672] = pln1[loop_ub];
          image_data[i3 + 10969344] = pln2[loop_ub];
        }
      }
    }
  }
}

void webcam_snapshot(raspi_internal_codegen_webcam *obj,
                     unsigned char image[16454016])
{
  static const char b_errorMessage[100] = {
      'W', 'e', 'b', 'c', 'a', 'm', ' ', 'c', 'a', 'n', 'n', 'o', 't', ' ', 'b',
      'e', ' ', 'i', 'n', 'i', 't', 'i', 'a', 'l', 'i', 'z', 'e', 'd', ' ', 'p',
      'r', 'o', 'p', 'e', 'r', 'l', 'y', '.', ' ', 'P', 'l', 'e', 'a', 's', 'e',
      ' ', 'c', 'h', 'e', 'c', 'k', ' ', 'i', 'f', ' ', 't', 'h', 'e', ' ', 'd',
      'e', 'v', 'i', 'c', 'e', ' ', 's', 'u', 'p', 'p', 'o', 'r', 't', 's', ' ',
      't', 'h', 'e', ' ', 's', 'p', 'e', 'c', 'i', 'f', 'i', 'e', 'd', ' ', 'r',
      'e', 's', 'o', 'l', 'u', 't', 'i', 'o', 'n', '.'};
  static const char cv3[22] = "Error opening camera.";
  static const char cv[8] = {'s', 'n', 'a', 'p', 's', 'h', 'o', 't'};
  emxArray_uint8_T *varargout_1;
  double varargout_2_data[255];
  int varargout_2_size[2];
  int i;
  char errorMessage[100];
  unsigned char *varargout_1_data;
  obj->Count = 1U;
  for (i = 0; i < 8; i++) {
    obj->MethodName[i] = cv[i];
  }
  if (obj->isInitialized != 1) {
    int camIndex;
    obj->isInitialized = 1;
    getCameraList();
    if (obj->searchMode != 0.0) {
      int i1;
      char cv1[11];
      for (i = 0; i < 11; i++) {
        cv1[i] = obj->DeviceName[i];
      }
      camIndex = getCameraAddrIndex(&cv1[0], 11U);
      i1 = camIndex;
      if (camIndex < 0) {
        i1 = 0;
      } else if (camIndex > 255) {
        i1 = 255;
      }
      obj->DeviceNumber = getCameraDeviceNumFromIndex((unsigned char)i1);
    } else {
      camIndex = obj->DeviceNumber;
      obj->DeviceNumber = getCameraDeviceNumFromIndex(obj->DeviceNumber);
    }
    camIndex = validateResolution(camIndex, 4416, 1242);
    if (camIndex >= 0) {
      camIndex = EXT_webcamInit(1, obj->DeviceNumber, 0, 0, 0, 0, 4416U, 1242U,
                                2U, 2U, 1U, 0.03333333333333333);
      if (camIndex == 0) {
        obj->Initialized = true;
      } else {
        char cv2[22];
        for (i = 0; i < 22; i++) {
          cv2[i] = cv3[i];
        }
        printf(&cv2[0]);
      }
    } else {
      memcpy(&errorMessage[0], &b_errorMessage[0], 100U * sizeof(char));
      perror(&errorMessage[0]);
      exit(0);
    }
    obj->isSetupComplete = true;
  }
  emxInit_uint8_T(&varargout_1, 4);
  webcam_stepImpl(obj, varargout_1, varargout_2_data, varargout_2_size);
  varargout_1_data = varargout_1->data;
  for (i = 0; i < 16454016; i++) {
    image[i] = varargout_1_data[i];
  }
  emxFree_uint8_T(&varargout_1);
}

/* End of code generation (webcam.c) */
