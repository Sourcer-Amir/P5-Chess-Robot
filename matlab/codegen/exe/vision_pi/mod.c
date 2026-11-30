/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mod.c
 *
 * Code generation for function 'mod'
 *
 */

/* Include files */
#include "mod.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
double b_mod(double x)
{
  double r;
  if (rtIsNaN(x) || rtIsInf(x)) {
    r = rtNaN;
  } else {
    r = fmod(x, 8.0);
    if (r == 0.0) {
      r = 0.0;
    } else if (r < 0.0) {
      r += 8.0;
    }
  }
  return r;
}

double c_mod(double x, double y)
{
  double r;
  if (y == 0.0) {
    r = x;
    if (x == 0.0) {
      r = 0.0;
    }
  } else if (rtIsNaN(x) || rtIsInf(x)) {
    r = rtNaN;
  } else {
    r = fmod(x, y);
  }
  return r;
}

/* End of code generation (mod.c) */
