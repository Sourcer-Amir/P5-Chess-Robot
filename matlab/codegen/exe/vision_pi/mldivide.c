/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mldivide.c
 *
 * Code generation for function 'mldivide'
 *
 */

/* Include files */
#include "mldivide.h"
#include "rt_nonfinite.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
void b_mldivide(const double A[64], double B[8])
{
  double b_A[64];
  double smax;
  int b_k;
  int j;
  int jA;
  int k;
  signed char ipiv[8];
  memcpy(&b_A[0], &A[0], 64U * sizeof(double));
  for (k = 0; k < 8; k++) {
    ipiv[k] = (signed char)(k + 1);
  }
  for (j = 0; j < 7; j++) {
    int a;
    int b;
    int jj;
    int mmj;
    signed char i;
    mmj = 6 - j;
    b = j * 9;
    jj = j * 9;
    jA = 9 - j;
    a = 0;
    smax = fabs(b_A[jj]);
    for (b_k = 2; b_k < jA; b_k++) {
      double s;
      s = fabs(b_A[(b + b_k) - 1]);
      if (s > smax) {
        a = b_k - 1;
        smax = s;
      }
    }
    if (b_A[jj + a] != 0.0) {
      if (a != 0) {
        a += j;
        ipiv[j] = (signed char)(a + 1);
        for (k = 0; k < 8; k++) {
          int temp_tmp;
          jA = k << 3;
          temp_tmp = j + jA;
          smax = b_A[temp_tmp];
          jA += a;
          b_A[temp_tmp] = b_A[jA];
          b_A[jA] = smax;
        }
      }
      jA = (jj - j) + 8;
      for (k = b + 2; k <= jA; k++) {
        b_A[k - 1] /= b_A[jj];
      }
    }
    jA = jj;
    for (k = 0; k <= mmj; k++) {
      smax = b_A[(b + (k << 3)) + 8];
      if (smax != 0.0) {
        a = (jA - j) + 16;
        for (b_k = jA + 10; b_k <= a; b_k++) {
          b_A[b_k - 1] += b_A[((jj + b_k) - jA) - 9] * -smax;
        }
      }
      jA += 8;
    }
    i = ipiv[j];
    if (i != j + 1) {
      smax = B[j];
      B[j] = B[i - 1];
      B[i - 1] = smax;
    }
  }
  for (k = 0; k < 8; k++) {
    jA = k << 3;
    if (B[k] != 0.0) {
      for (b_k = k + 2; b_k < 9; b_k++) {
        B[b_k - 1] -= B[k] * b_A[(b_k + jA) - 1];
      }
    }
  }
  for (k = 7; k >= 0; k--) {
    jA = k << 3;
    smax = B[k];
    if (smax != 0.0) {
      smax /= b_A[k + jA];
      B[k] = smax;
      for (b_k = 0; b_k < k; b_k++) {
        B[b_k] -= B[k] * b_A[b_k + jA];
      }
    }
  }
}

void c_mldivide(const double A[36], double B[6])
{
  double b_A[36];
  double smax;
  int b_k;
  int j;
  int jA;
  int k;
  signed char ipiv[6];
  memcpy(&b_A[0], &A[0], 36U * sizeof(double));
  for (k = 0; k < 6; k++) {
    ipiv[k] = (signed char)(k + 1);
  }
  for (j = 0; j < 5; j++) {
    int a;
    int b;
    int jj;
    int mmj;
    signed char i;
    mmj = 4 - j;
    b = j * 7;
    jj = j * 7;
    jA = 7 - j;
    a = 0;
    smax = fabs(b_A[jj]);
    for (b_k = 2; b_k < jA; b_k++) {
      double s;
      s = fabs(b_A[(b + b_k) - 1]);
      if (s > smax) {
        a = b_k - 1;
        smax = s;
      }
    }
    if (b_A[jj + a] != 0.0) {
      if (a != 0) {
        jA = j + a;
        ipiv[j] = (signed char)(jA + 1);
        for (k = 0; k < 6; k++) {
          int A_tmp;
          a = j + k * 6;
          smax = b_A[a];
          A_tmp = jA + k * 6;
          b_A[a] = b_A[A_tmp];
          b_A[A_tmp] = smax;
        }
      }
      jA = (jj - j) + 6;
      for (k = b + 2; k <= jA; k++) {
        b_A[k - 1] /= b_A[jj];
      }
    }
    jA = jj;
    for (b_k = 0; b_k <= mmj; b_k++) {
      smax = b_A[(b + b_k * 6) + 6];
      if (smax != 0.0) {
        a = (jA - j) + 12;
        for (k = jA + 8; k <= a; k++) {
          b_A[k - 1] += b_A[((jj + k) - jA) - 7] * -smax;
        }
      }
      jA += 6;
    }
    i = ipiv[j];
    if (i != j + 1) {
      smax = B[j];
      B[j] = B[i - 1];
      B[i - 1] = smax;
    }
  }
  for (k = 0; k < 6; k++) {
    jA = 6 * k;
    if (B[k] != 0.0) {
      for (b_k = k + 2; b_k < 7; b_k++) {
        B[b_k - 1] -= B[k] * b_A[(b_k + jA) - 1];
      }
    }
  }
  for (k = 5; k >= 0; k--) {
    jA = 6 * k;
    smax = B[k];
    if (smax != 0.0) {
      smax /= b_A[k + jA];
      B[k] = smax;
      for (b_k = 0; b_k < k; b_k++) {
        B[b_k] -= B[k] * b_A[b_k + jA];
      }
    }
  }
}

void mldivide(const double A[9], const double B[12], double Y[12])
{
  double b_A[9];
  double a21;
  double d;
  double d1;
  double d2;
  double d3;
  double d4;
  double d5;
  double d6;
  double maxval;
  int r1;
  int r2;
  int r3;
  memcpy(&b_A[0], &A[0], 9U * sizeof(double));
  r1 = 0;
  r2 = 1;
  r3 = 2;
  maxval = fabs(A[0]);
  a21 = fabs(A[1]);
  if (a21 > maxval) {
    maxval = a21;
    r1 = 1;
    r2 = 0;
  }
  if (fabs(A[2]) > maxval) {
    r1 = 2;
    r2 = 1;
    r3 = 0;
  }
  b_A[r2] = A[r2] / A[r1];
  b_A[r3] /= b_A[r1];
  b_A[r2 + 3] -= b_A[r2] * b_A[r1 + 3];
  b_A[r3 + 3] -= b_A[r3] * b_A[r1 + 3];
  b_A[r2 + 6] -= b_A[r2] * b_A[r1 + 6];
  b_A[r3 + 6] -= b_A[r3] * b_A[r1 + 6];
  if (fabs(b_A[r3 + 3]) > fabs(b_A[r2 + 3])) {
    int rtemp;
    rtemp = r2;
    r2 = r3;
    r3 = rtemp;
  }
  b_A[r3 + 3] /= b_A[r2 + 3];
  b_A[r3 + 6] -= b_A[r3 + 3] * b_A[r2 + 6];
  maxval = B[r1];
  a21 = B[r2] - maxval * b_A[r2];
  d = b_A[r3 + 3];
  d1 = b_A[r3 + 6];
  d2 = ((B[r3] - maxval * b_A[r3]) - a21 * d) / d1;
  Y[2] = d2;
  d3 = b_A[r1 + 6];
  maxval -= d2 * d3;
  d4 = b_A[r2 + 6];
  a21 -= d2 * d4;
  d5 = b_A[r2 + 3];
  a21 /= d5;
  Y[1] = a21;
  d6 = b_A[r1 + 3];
  maxval -= a21 * d6;
  maxval /= b_A[r1];
  Y[0] = maxval;
  maxval = B[r1 + 3];
  a21 = B[r2 + 3] - maxval * b_A[r2];
  d2 = ((B[r3 + 3] - maxval * b_A[r3]) - a21 * d) / d1;
  Y[5] = d2;
  maxval -= d2 * d3;
  a21 -= d2 * d4;
  a21 /= d5;
  Y[4] = a21;
  maxval -= a21 * d6;
  maxval /= b_A[r1];
  Y[3] = maxval;
  maxval = B[r1 + 6];
  a21 = B[r2 + 6] - maxval * b_A[r2];
  d2 = ((B[r3 + 6] - maxval * b_A[r3]) - a21 * d) / d1;
  Y[8] = d2;
  maxval -= d2 * d3;
  a21 -= d2 * d4;
  a21 /= d5;
  Y[7] = a21;
  maxval -= a21 * d6;
  maxval /= b_A[r1];
  Y[6] = maxval;
  maxval = B[r1 + 9];
  a21 = B[r2 + 9] - maxval * b_A[r2];
  d2 = ((B[r3 + 9] - maxval * b_A[r3]) - a21 * d) / d1;
  Y[11] = d2;
  maxval -= d2 * d3;
  a21 -= d2 * d4;
  a21 /= d5;
  Y[10] = a21;
  maxval -= a21 * d6;
  maxval /= b_A[r1];
  Y[9] = maxval;
}

/* End of code generation (mldivide.c) */
