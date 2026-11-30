/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * bwlabel.c
 *
 * Code generation for function 'bwlabel'
 *
 */

/* Include files */
#include "bwlabel.h"
#include "rt_nonfinite.h"
#include "vision_pi_emxutil.h"
#include "vision_pi_types.h"
#include "omp.h"
#include <math.h>

/* Function Declarations */
static double b_labelingWu_parallel(const emxArray_boolean_T *im, double M,
                                    double N, emxArray_real_T *L);

static double labelingWu_parallel(const emxArray_boolean_T *im, double M,
                                  double N, emxArray_real_T *L);

static double rt_roundd_snf(double u);

/* Function Definitions */
static double b_labelingWu_parallel(const emxArray_boolean_T *im, double M,
                                    double N, emxArray_real_T *L)
{
  emxArray_real_T *P;
  double c_c;
  double j;
  double k;
  double label;
  double startC;
  double stripeWidth;
  double y;
  double *L_data;
  double *P_data;
  int chunksSizeAndLabels_data[2242];
  int b_c;
  int b_r;
  int c;
  int c_r;
  int d_c;
  int i;
  int i1;
  int i2;
  int i3;
  int nParallelStripes;
  int qY;
  int r;
  int thread;
  int ub_loop;
  const bool *im_data;
  im_data = im->data;
  i = (int)M;
  qY = L->size[0] * L->size[1];
  L->size[0] = (int)M;
  ub_loop = (int)N;
  L->size[1] = (int)N;
  emxEnsureCapacity_real_T(L, qY);
  L_data = L->data;
  nParallelStripes = (int)fmax(1.0, fmin(floor(N / 4.0), 8.0));
  stripeWidth = ceil(N / (double)nParallelStripes);
  emxInit_real_T(&P, 1);
  qY = P->size[0];
  P->size[0] = (int)(ceil(M * N / 2.0) + 1.0);
  emxEnsureCapacity_real_T(P, qY);
  P_data = P->data;
  P_data[0] = 0.0;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        j, c_c, startC, label, y, i2, d_c, i3, c_r)

  for (thread = 0; thread < nParallelStripes; thread++) {
    c_c = (double)thread * stripeWidth + 1.0;
    j = ((double)thread + 1.0) * stripeWidth;
    chunksSizeAndLabels_data[(int)c_c - 1] = (int)fmin(j + 1.0, N + 1.0);
    y = ceil((c_c - 1.0) * M / 2.0);
    label = y + 1.0;
    startC = c_c;
    i2 = (int)(fmin(j, N) + (1.0 - c_c));
    for (d_c = 0; d_c < i2; d_c++) {
      c_c = startC + (double)d_c;
      i3 = (int)M;
      for (c_r = 0; c_r < i3; c_r++) {
        if (im_data[c_r + im->size[0] * ((int)c_c - 1)]) {
          if ((c_r > 0) && im_data[(c_r + im->size[0] * ((int)c_c - 1)) - 1]) {
            if ((c_c > startC) && im_data[c_r + im->size[0] * ((int)c_c - 2)]) {
              L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                  L_data[c_r + L->size[0] * ((int)c_c - 2)];
              while (P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 1)] +
                                  1.0) -
                            1] < L_data[c_r + L->size[0] * ((int)c_c - 1)]) {
                L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                    P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 1)] +
                                 1.0) -
                           1];
              }
              if (L_data[c_r + L->size[0] * ((int)c_c - 2)] !=
                  L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1]) {
                j = L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1];
                while (P_data[(int)(j + 1.0) - 1] < j) {
                  j = P_data[(int)(j + 1.0) - 1];
                }
                if (L_data[c_r + L->size[0] * ((int)c_c - 1)] > j) {
                  L_data[c_r + L->size[0] * ((int)c_c - 1)] = j;
                }
                while (P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 1)) -
                                           1] +
                                    1.0) -
                              1] <
                       L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1]) {
                  j = P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 1)) -
                                          1] +
                                   1.0) -
                             1];
                  P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1] +
                               1.0) -
                         1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
                  L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1] = j;
                }
                P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1] +
                             1.0) -
                       1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
              }
              while (P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 2)] +
                                  1.0) -
                            1] < L_data[c_r + L->size[0] * ((int)c_c - 2)]) {
                j = P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 2)] +
                                 1.0) -
                           1];
                P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 2)] + 1.0) -
                       1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
                L_data[c_r + L->size[0] * ((int)c_c - 2)] = j;
              }
              P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 2)] + 1.0) -
                     1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
            } else {
              L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                  L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1];
            }
          } else if ((c_c > startC) &&
                     im_data[c_r + im->size[0] * ((int)c_c - 2)]) {
            L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                L_data[c_r + L->size[0] * ((int)c_c - 2)];
          } else {
            L_data[c_r + L->size[0] * ((int)c_c - 1)] = label;
            P_data[(int)(label + 1.0) - 1] = label;
            label++;
          }
        } else {
          L_data[c_r + L->size[0] * ((int)c_c - 1)] = 0.0;
        }
      }
    }
    j = label - (y + 1.0);
    if (j < 2.147483648E+9) {
      i2 = (int)j;
    } else {
      i2 = MAX_int32_T;
    }
    chunksSizeAndLabels_data[(int)(startC + 1.0) - 1] = i2;
  }
  for (c = chunksSizeAndLabels_data[0] - 1; c + 1 <= N;
       c = chunksSizeAndLabels_data[c] - 1) {
    for (r = 0; r < i; r++) {
      if (L_data[r + L->size[0] * c] != 0.0) {
        double b_i;
        b_i = L_data[r + L->size[0] * (c - 1)];
        if (b_i != 0.0) {
          double root;
          k = L_data[r + L->size[0] * c];
          root = b_i;
          while (P_data[(int)(root + 1.0) - 1] < root) {
            root = P_data[(int)(root + 1.0) - 1];
          }
          if (b_i != k) {
            stripeWidth = k;
            while (P_data[(int)(stripeWidth + 1.0) - 1] < stripeWidth) {
              stripeWidth = P_data[(int)(stripeWidth + 1.0) - 1];
            }
            if (root > stripeWidth) {
              root = stripeWidth;
            }
            while (P_data[(int)(k + 1.0) - 1] < k) {
              stripeWidth = P_data[(int)(k + 1.0) - 1];
              P_data[(int)(k + 1.0) - 1] = root;
              k = stripeWidth;
            }
            P_data[(int)(k + 1.0) - 1] = root;
          }
          while (P_data[(int)(b_i + 1.0) - 1] < b_i) {
            stripeWidth = P_data[(int)(b_i + 1.0) - 1];
            P_data[(int)(b_i + 1.0) - 1] = root;
            b_i = stripeWidth;
          }
          P_data[(int)(b_i + 1.0) - 1] = root;
          L_data[r + L->size[0] * c] = root;
        }
      }
    }
  }
  k = 1.0;
  c = 1;
  while (c <= N) {
    if (c < -2147483647) {
      qY = MIN_int32_T;
    } else {
      qY = c - 1;
    }
    stripeWidth = (double)qY * M;
    if (stripeWidth < 2.147483648E+9) {
      if (stripeWidth >= -2.147483648E+9) {
        qY = (int)stripeWidth;
      } else {
        qY = MIN_int32_T;
      }
    } else {
      qY = MAX_int32_T;
    }
    nParallelStripes = (int)rt_roundd_snf((double)qY / 2.0) + 1;
    qY = chunksSizeAndLabels_data[c];
    if ((nParallelStripes < 0) && (qY < MIN_int32_T - nParallelStripes)) {
      qY = MIN_int32_T;
    } else if ((nParallelStripes > 0) &&
               (qY > MAX_int32_T - nParallelStripes)) {
      qY = MAX_int32_T;
    } else {
      qY += nParallelStripes;
    }
    for (r = nParallelStripes + 1; r <= qY; r++) {
      stripeWidth = P_data[r - 1];
      if (stripeWidth < (double)r - 1.0) {
        P_data[r - 1] = P_data[(int)(stripeWidth + 1.0) - 1];
      } else {
        P_data[r - 1] = k;
        k++;
      }
    }
    c = chunksSizeAndLabels_data[c - 1];
  }
  k--;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(i1, b_r)

  for (b_c = 0; b_c < ub_loop; b_c++) {
    i1 = (int)M;
    for (b_r = 0; b_r < i1; b_r++) {
      L_data[b_r + L->size[0] * b_c] =
          P_data[(int)(L_data[b_r + L->size[0] * b_c] + 1.0) - 1];
    }
  }
  emxFree_real_T(&P);
  return k;
}

static double labelingWu_parallel(const emxArray_boolean_T *im, double M,
                                  double N, emxArray_real_T *L)
{
  emxArray_real_T *P;
  double c_c;
  double firstLabel;
  double j;
  double k;
  double label;
  double startC;
  double stripeWidth;
  double *L_data;
  double *P_data;
  int chunksSizeAndLabels_data[2242];
  int b_c;
  int b_i;
  int b_qY;
  int b_r;
  int c;
  int c_r;
  int d_c;
  int i1;
  int i2;
  int nParallelStripes;
  int qY;
  int r;
  int thread;
  int ub_loop;
  const bool *im_data;
  im_data = im->data;
  qY = (int)M;
  b_qY = L->size[0] * L->size[1];
  L->size[0] = (int)M;
  ub_loop = (int)N;
  L->size[1] = (int)N;
  emxEnsureCapacity_real_T(L, b_qY);
  L_data = L->data;
  nParallelStripes = (int)fmax(1.0, fmin(floor(N / 4.0), 8.0));
  stripeWidth = ceil(N / (double)nParallelStripes);
  emxInit_real_T(&P, 1);
  b_qY = P->size[0];
  P->size[0] = (int)(ceil(M * N / 2.0) + 1.0);
  emxEnsureCapacity_real_T(P, b_qY);
  P_data = P->data;
  P_data[0] = 0.0;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        j, c_c, startC, firstLabel, label, i1, d_c, i2, c_r)

  for (thread = 0; thread < nParallelStripes; thread++) {
    c_c = (double)thread * stripeWidth + 1.0;
    j = ((double)thread + 1.0) * stripeWidth;
    chunksSizeAndLabels_data[(int)c_c - 1] = (int)fmin(j + 1.0, N + 1.0);
    label = floor(c_c / 2.0) * floor((M + 1.0) / 2.0) + 1.0;
    firstLabel = label;
    startC = c_c;
    i1 = (int)(fmin(j, N) + (1.0 - c_c));
    for (d_c = 0; d_c < i1; d_c++) {
      c_c = startC + (double)d_c;
      i2 = (int)M;
      for (c_r = 0; c_r < i2; c_r++) {
        if (im_data[c_r + im->size[0] * ((int)c_c - 1)]) {
          if ((c_c > startC) && im_data[c_r + im->size[0] * ((int)c_c - 2)]) {
            L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                L_data[c_r + L->size[0] * ((int)c_c - 2)];
          } else if (((double)c_r + 1.0 < M) && (c_c > startC) &&
                     im_data[(c_r + im->size[0] * ((int)c_c - 2)) + 1]) {
            if ((c_c > startC) && (c_r > 0) &&
                im_data[(c_r + im->size[0] * ((int)c_c - 2)) - 1]) {
              L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                  L_data[(c_r + L->size[0] * ((int)c_c - 2)) - 1];
              while (P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 1)] +
                                  1.0) -
                            1] < L_data[c_r + L->size[0] * ((int)c_c - 1)]) {
                L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                    P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 1)] +
                                 1.0) -
                           1];
              }
              if (L_data[(c_r + L->size[0] * ((int)c_c - 2)) - 1] !=
                  L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1]) {
                j = L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1];
                while (P_data[(int)(j + 1.0) - 1] < j) {
                  j = P_data[(int)(j + 1.0) - 1];
                }
                if (L_data[c_r + L->size[0] * ((int)c_c - 1)] > j) {
                  L_data[c_r + L->size[0] * ((int)c_c - 1)] = j;
                }
                while (P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) +
                                           1] +
                                    1.0) -
                              1] <
                       L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1]) {
                  j = P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) +
                                          1] +
                                   1.0) -
                             1];
                  P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1] +
                               1.0) -
                         1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
                  L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1] = j;
                }
                P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1] +
                             1.0) -
                       1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
              }
              while (
                  P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) - 1] +
                               1.0) -
                         1] < L_data[(c_r + L->size[0] * ((int)c_c - 2)) - 1]) {
                j = P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) -
                                        1] +
                                 1.0) -
                           1];
                P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) - 1] +
                             1.0) -
                       1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
                L_data[(c_r + L->size[0] * ((int)c_c - 2)) - 1] = j;
              }
              P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) - 1] +
                           1.0) -
                     1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
            } else if ((c_r > 0) &&
                       im_data[(c_r + im->size[0] * ((int)c_c - 1)) - 1]) {
              L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                  L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1];
              while (P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 1)] +
                                  1.0) -
                            1] < L_data[c_r + L->size[0] * ((int)c_c - 1)]) {
                L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                    P_data[(int)(L_data[c_r + L->size[0] * ((int)c_c - 1)] +
                                 1.0) -
                           1];
              }
              if (L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1] !=
                  L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1]) {
                j = L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1];
                while (P_data[(int)(j + 1.0) - 1] < j) {
                  j = P_data[(int)(j + 1.0) - 1];
                }
                if (L_data[c_r + L->size[0] * ((int)c_c - 1)] > j) {
                  L_data[c_r + L->size[0] * ((int)c_c - 1)] = j;
                }
                while (P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) +
                                           1] +
                                    1.0) -
                              1] <
                       L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1]) {
                  j = P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) +
                                          1] +
                                   1.0) -
                             1];
                  P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1] +
                               1.0) -
                         1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
                  L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1] = j;
                }
                P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1] +
                             1.0) -
                       1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
              }
              while (
                  P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1] +
                               1.0) -
                         1] < L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1]) {
                j = P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 1)) -
                                        1] +
                                 1.0) -
                           1];
                P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1] +
                             1.0) -
                       1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
                L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1] = j;
              }
              P_data[(int)(L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1] +
                           1.0) -
                     1] = L_data[c_r + L->size[0] * ((int)c_c - 1)];
            } else {
              L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                  L_data[(c_r + L->size[0] * ((int)c_c - 2)) + 1];
            }
          } else if ((c_c > startC) && (c_r > 0) &&
                     im_data[(c_r + im->size[0] * ((int)c_c - 2)) - 1]) {
            L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                L_data[(c_r + L->size[0] * ((int)c_c - 2)) - 1];
          } else if ((c_r > 0) &&
                     im_data[(c_r + im->size[0] * ((int)c_c - 1)) - 1]) {
            L_data[c_r + L->size[0] * ((int)c_c - 1)] =
                L_data[(c_r + L->size[0] * ((int)c_c - 1)) - 1];
          } else {
            L_data[c_r + L->size[0] * ((int)c_c - 1)] = label;
            P_data[(int)(label + 1.0) - 1] = label;
            label++;
          }
        } else {
          L_data[c_r + L->size[0] * ((int)c_c - 1)] = 0.0;
        }
      }
    }
    j = label - firstLabel;
    if (j < 2.147483648E+9) {
      i1 = (int)j;
    } else {
      i1 = MAX_int32_T;
    }
    chunksSizeAndLabels_data[(int)(startC + 1.0) - 1] = i1;
  }
  for (c = chunksSizeAndLabels_data[0] - 1; c + 1 <= N;
       c = chunksSizeAndLabels_data[c] - 1) {
    for (r = 0; r < qY; r++) {
      if (L_data[r + L->size[0] * c] != 0.0) {
        double i;
        double root;
        if (r > 0) {
          i = L_data[(r + L->size[0] * (c - 1)) - 1];
          if (i != 0.0) {
            k = L_data[r + L->size[0] * c];
            root = i;
            while (P_data[(int)(root + 1.0) - 1] < root) {
              root = P_data[(int)(root + 1.0) - 1];
            }
            if (i != k) {
              stripeWidth = k;
              while (P_data[(int)(stripeWidth + 1.0) - 1] < stripeWidth) {
                stripeWidth = P_data[(int)(stripeWidth + 1.0) - 1];
              }
              if (root > stripeWidth) {
                root = stripeWidth;
              }
              while (P_data[(int)(k + 1.0) - 1] < k) {
                stripeWidth = P_data[(int)(k + 1.0) - 1];
                P_data[(int)(k + 1.0) - 1] = root;
                k = stripeWidth;
              }
              P_data[(int)(k + 1.0) - 1] = root;
            }
            while (P_data[(int)(i + 1.0) - 1] < i) {
              stripeWidth = P_data[(int)(i + 1.0) - 1];
              P_data[(int)(i + 1.0) - 1] = root;
              i = stripeWidth;
            }
            P_data[(int)(i + 1.0) - 1] = root;
            L_data[r + L->size[0] * c] = root;
          }
        }
        if ((double)r + 1.0 < M) {
          i = L_data[(r + L->size[0] * (c - 1)) + 1];
          if (i != 0.0) {
            k = L_data[r + L->size[0] * c];
            root = i;
            while (P_data[(int)(root + 1.0) - 1] < root) {
              root = P_data[(int)(root + 1.0) - 1];
            }
            if (i != k) {
              stripeWidth = k;
              while (P_data[(int)(stripeWidth + 1.0) - 1] < stripeWidth) {
                stripeWidth = P_data[(int)(stripeWidth + 1.0) - 1];
              }
              if (root > stripeWidth) {
                root = stripeWidth;
              }
              while (P_data[(int)(k + 1.0) - 1] < k) {
                stripeWidth = P_data[(int)(k + 1.0) - 1];
                P_data[(int)(k + 1.0) - 1] = root;
                k = stripeWidth;
              }
              P_data[(int)(k + 1.0) - 1] = root;
            }
            while (P_data[(int)(i + 1.0) - 1] < i) {
              stripeWidth = P_data[(int)(i + 1.0) - 1];
              P_data[(int)(i + 1.0) - 1] = root;
              i = stripeWidth;
            }
            P_data[(int)(i + 1.0) - 1] = root;
            L_data[r + L->size[0] * c] = root;
          }
        }
        i = L_data[r + L->size[0] * (c - 1)];
        if (i != 0.0) {
          k = L_data[r + L->size[0] * c];
          root = i;
          while (P_data[(int)(root + 1.0) - 1] < root) {
            root = P_data[(int)(root + 1.0) - 1];
          }
          if (i != k) {
            stripeWidth = k;
            while (P_data[(int)(stripeWidth + 1.0) - 1] < stripeWidth) {
              stripeWidth = P_data[(int)(stripeWidth + 1.0) - 1];
            }
            if (root > stripeWidth) {
              root = stripeWidth;
            }
            while (P_data[(int)(k + 1.0) - 1] < k) {
              stripeWidth = P_data[(int)(k + 1.0) - 1];
              P_data[(int)(k + 1.0) - 1] = root;
              k = stripeWidth;
            }
            P_data[(int)(k + 1.0) - 1] = root;
          }
          while (P_data[(int)(i + 1.0) - 1] < i) {
            stripeWidth = P_data[(int)(i + 1.0) - 1];
            P_data[(int)(i + 1.0) - 1] = root;
            i = stripeWidth;
          }
          P_data[(int)(i + 1.0) - 1] = root;
          L_data[r + L->size[0] * c] = root;
        }
      }
    }
  }
  k = 1.0;
  c = 1;
  while (c <= N) {
    if (c < -2147483647) {
      b_qY = MIN_int32_T;
    } else {
      b_qY = c - 1;
    }
    stripeWidth = rt_roundd_snf((double)b_qY / 2.0) * floor((M + 1.0) / 2.0);
    if (stripeWidth < 2.147483648E+9) {
      if (stripeWidth >= -2.147483648E+9) {
        b_qY = (int)stripeWidth;
      } else {
        b_qY = MIN_int32_T;
      }
    } else {
      b_qY = MAX_int32_T;
    }
    if (b_qY > 2147483646) {
      b_qY = MAX_int32_T;
    } else {
      b_qY++;
    }
    if (b_qY > 2147483646) {
      qY = MAX_int32_T;
    } else {
      qY = b_qY + 1;
    }
    nParallelStripes = chunksSizeAndLabels_data[c];
    if ((b_qY < 0) && (nParallelStripes < MIN_int32_T - b_qY)) {
      b_qY = MIN_int32_T;
    } else if ((b_qY > 0) && (nParallelStripes > MAX_int32_T - b_qY)) {
      b_qY = MAX_int32_T;
    } else {
      b_qY += nParallelStripes;
    }
    for (r = qY; r <= b_qY; r++) {
      stripeWidth = P_data[r - 1];
      if (stripeWidth < (double)r - 1.0) {
        P_data[r - 1] = P_data[(int)(stripeWidth + 1.0) - 1];
      } else {
        P_data[r - 1] = k;
        k++;
      }
    }
    c = chunksSizeAndLabels_data[c - 1];
  }
  k--;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(b_i, b_r)

  for (b_c = 0; b_c < ub_loop; b_c++) {
    b_i = (int)M;
    for (b_r = 0; b_r < b_i; b_r++) {
      L_data[b_r + L->size[0] * b_c] =
          P_data[(int)(L_data[b_r + L->size[0] * b_c] + 1.0) - 1];
    }
  }
  emxFree_real_T(&P);
  return k;
}

static double rt_roundd_snf(double u)
{
  double y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }
  return y;
}

double b_bwlabel(const emxArray_boolean_T *varargin_1, emxArray_real_T *L)
{
  double numComponents;
  double *L_data;
  int i;
  numComponents = 0.0;
  if ((varargin_1->size[0] == 0) || (varargin_1->size[1] == 0)) {
    int loop_ub;
    loop_ub = L->size[0] * L->size[1];
    L->size[0] = varargin_1->size[0];
    L->size[1] = varargin_1->size[1];
    emxEnsureCapacity_real_T(L, loop_ub);
    L_data = L->data;
    loop_ub = varargin_1->size[0] * varargin_1->size[1];
    for (i = 0; i < loop_ub; i++) {
      L_data[i] = 0.0;
    }
  } else {
    numComponents = b_labelingWu_parallel(varargin_1, varargin_1->size[0],
                                          varargin_1->size[1], L);
  }
  return numComponents;
}

double bwlabel(const emxArray_boolean_T *varargin_1, emxArray_real_T *L)
{
  double numComponents;
  double *L_data;
  int i;
  numComponents = 0.0;
  if ((varargin_1->size[0] == 0) || (varargin_1->size[1] == 0)) {
    int loop_ub;
    loop_ub = L->size[0] * L->size[1];
    L->size[0] = varargin_1->size[0];
    L->size[1] = varargin_1->size[1];
    emxEnsureCapacity_real_T(L, loop_ub);
    L_data = L->data;
    loop_ub = varargin_1->size[0] * varargin_1->size[1];
    for (i = 0; i < loop_ub; i++) {
      L_data[i] = 0.0;
    }
  } else {
    numComponents = labelingWu_parallel(varargin_1, varargin_1->size[0],
                                        varargin_1->size[1], L);
  }
  return numComponents;
}

double c_labelingWu_parallel(const bool im[2742336], double L[2742336])
{
  static double P[1371169];
  double b_j;
  double j;
  double k;
  double label;
  int chunksSizeAndLabels[2216];
  int L_tmp;
  int b_c;
  int b_r;
  int c;
  int c_c;
  int c_r;
  int chunksSizeAndLabels_tmp;
  int d_c;
  int firstLabel;
  int i1;
  int i2;
  int i3;
  int qY;
  int r;
  int startC;
  int thread;
  bool guard1;
  bool guard2;
  bool guard3;
  P[0] = 0.0;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        j, c_c, startC, firstLabel, label, chunksSizeAndLabels_tmp, i1, i2,    \
            d_c, c_r, i3, guard1, guard2, guard3)

  for (thread = 0; thread < 8; thread++) {
    c_c = thread * 276 + 1;
    chunksSizeAndLabels_tmp = (thread + 1) * 276;
    chunksSizeAndLabels[c_c - 1] = chunksSizeAndLabels_tmp + 1;
    label = floor((double)c_c / 2.0) * 621.0 + 1.0;
    firstLabel = (int)label;
    startC = c_c;
    i1 = thread * 276;
    i2 = chunksSizeAndLabels_tmp - i1;
    for (d_c = 0; d_c < i2; d_c++) {
      c_c = (i1 + d_c) + 1;
      for (c_r = 0; c_r < 1242; c_r++) {
        i3 = c_r + 1242 * (c_c - 1);
        if (im[i3]) {
          guard1 = false;
          guard2 = false;
          guard3 = false;
          if (c_c > startC) {
            chunksSizeAndLabels_tmp = c_r + 1242 * (c_c - 2);
            if (im[chunksSizeAndLabels_tmp]) {
              L[i3] = L[chunksSizeAndLabels_tmp];
            } else {
              guard3 = true;
            }
          } else {
            guard3 = true;
          }
          if (guard3) {
            if ((c_r + 1 < 1242) && (c_c > startC)) {
              chunksSizeAndLabels_tmp = c_r + 1242 * (c_c - 2);
              if (im[chunksSizeAndLabels_tmp + 1]) {
                if ((c_c > startC) && (c_r > 0) &&
                    im[chunksSizeAndLabels_tmp - 1]) {
                  L[i3] = L[chunksSizeAndLabels_tmp - 1];
                  while (P[(int)(L[i3] + 1.0) - 1] < L[i3]) {
                    L[i3] = P[(int)(L[c_r + 1242 * (c_c - 1)] + 1.0) - 1];
                  }
                  if (L[chunksSizeAndLabels_tmp - 1] !=
                      L[chunksSizeAndLabels_tmp + 1]) {
                    j = L[chunksSizeAndLabels_tmp + 1];
                    while (P[(int)(j + 1.0) - 1] < j) {
                      j = P[(int)(j + 1.0) - 1];
                    }
                    if (L[c_r + 1242 * (c_c - 1)] > j) {
                      L[i3] = j;
                    }
                    while (P[(int)(L[chunksSizeAndLabels_tmp + 1] + 1.0) - 1] <
                           L[(c_r + 1242 * (c_c - 2)) + 1]) {
                      j = P[(int)(L[(c_r + 1242 * (c_c - 2)) + 1] + 1.0) - 1];
                      P[(int)(L[(c_r + 1242 * (c_c - 2)) + 1] + 1.0) - 1] =
                          L[i3];
                      L[chunksSizeAndLabels_tmp + 1] = j;
                    }
                    P[(int)(L[(c_r + 1242 * (c_c - 2)) + 1] + 1.0) - 1] = L[i3];
                  }
                  while (P[(int)(L[chunksSizeAndLabels_tmp - 1] + 1.0) - 1] <
                         L[(c_r + 1242 * (c_c - 2)) - 1]) {
                    j = P[(int)(L[(c_r + 1242 * (c_c - 2)) - 1] + 1.0) - 1];
                    P[(int)(L[(c_r + 1242 * (c_c - 2)) - 1] + 1.0) - 1] = L[i3];
                    L[chunksSizeAndLabels_tmp - 1] = j;
                  }
                  P[(int)(L[(c_r + 1242 * (c_c - 2)) - 1] + 1.0) - 1] = L[i3];
                } else if ((c_r > 0) && im[i3 - 1]) {
                  L[i3] = L[i3 - 1];
                  while (P[(int)(L[i3] + 1.0) - 1] < L[i3]) {
                    L[i3] = P[(int)(L[c_r + 1242 * (c_c - 1)] + 1.0) - 1];
                  }
                  if (L[i3 - 1] != L[chunksSizeAndLabels_tmp + 1]) {
                    j = L[chunksSizeAndLabels_tmp + 1];
                    while (P[(int)(j + 1.0) - 1] < j) {
                      j = P[(int)(j + 1.0) - 1];
                    }
                    if (L[c_r + 1242 * (c_c - 1)] > j) {
                      L[i3] = j;
                    }
                    while (P[(int)(L[chunksSizeAndLabels_tmp + 1] + 1.0) - 1] <
                           L[(c_r + 1242 * (c_c - 2)) + 1]) {
                      j = P[(int)(L[(c_r + 1242 * (c_c - 2)) + 1] + 1.0) - 1];
                      P[(int)(L[(c_r + 1242 * (c_c - 2)) + 1] + 1.0) - 1] =
                          L[i3];
                      L[chunksSizeAndLabels_tmp + 1] = j;
                    }
                    P[(int)(L[(c_r + 1242 * (c_c - 2)) + 1] + 1.0) - 1] = L[i3];
                  }
                  while (P[(int)(L[i3 - 1] + 1.0) - 1] <
                         L[(c_r + 1242 * (c_c - 1)) - 1]) {
                    j = P[(int)(L[(c_r + 1242 * (c_c - 1)) - 1] + 1.0) - 1];
                    P[(int)(L[(c_r + 1242 * (c_c - 1)) - 1] + 1.0) - 1] = L[i3];
                    L[i3 - 1] = j;
                  }
                  P[(int)(L[(c_r + 1242 * (c_c - 1)) - 1] + 1.0) - 1] = L[i3];
                } else {
                  L[i3] = L[chunksSizeAndLabels_tmp + 1];
                }
              } else {
                guard2 = true;
              }
            } else {
              guard2 = true;
            }
          }
          if (guard2) {
            if ((c_c > startC) && (c_r > 0)) {
              chunksSizeAndLabels_tmp = (c_r + 1242 * (c_c - 2)) - 1;
              if (im[chunksSizeAndLabels_tmp]) {
                L[i3] = L[chunksSizeAndLabels_tmp];
              } else {
                guard1 = true;
              }
            } else {
              guard1 = true;
            }
          }
          if (guard1) {
            if ((c_r > 0) && im[i3 - 1]) {
              L[i3] = L[i3 - 1];
            } else {
              L[i3] = label;
              P[(int)(label + 1.0) - 1] = label;
              label++;
            }
          }
        } else {
          L[i3] = 0.0;
        }
      }
    }
    j = label - (double)firstLabel;
    if (j < 2.147483648E+9) {
      chunksSizeAndLabels_tmp = (int)j;
    } else {
      chunksSizeAndLabels_tmp = MAX_int32_T;
    }
    chunksSizeAndLabels[startC] = chunksSizeAndLabels_tmp;
  }
  for (c = chunksSizeAndLabels[0] - 1; c + 1 <= 2208;
       c = chunksSizeAndLabels[c] - 1) {
    for (r = 0; r < 1242; r++) {
      qY = r + 1242 * c;
      k = L[qY];
      if (k != 0.0) {
        double i;
        double root;
        if (r > 0) {
          i = L[(r + 1242 * (c - 1)) - 1];
          if (i != 0.0) {
            root = i;
            while (P[(int)(root + 1.0) - 1] < root) {
              root = P[(int)(root + 1.0) - 1];
            }
            if (i != k) {
              k = L[qY];
              while (P[(int)(k + 1.0) - 1] < k) {
                k = P[(int)(k + 1.0) - 1];
              }
              if (root > k) {
                root = k;
              }
              k = L[qY];
              while (P[(int)(k + 1.0) - 1] < k) {
                b_j = P[(int)(k + 1.0) - 1];
                P[(int)(k + 1.0) - 1] = root;
                k = b_j;
              }
              P[(int)(k + 1.0) - 1] = root;
            }
            while (P[(int)(i + 1.0) - 1] < i) {
              k = P[(int)(i + 1.0) - 1];
              P[(int)(i + 1.0) - 1] = root;
              i = k;
            }
            P[(int)(i + 1.0) - 1] = root;
            L[qY] = root;
          }
        }
        if (r + 1 < 1242) {
          i = L[(r + 1242 * (c - 1)) + 1];
          if (i != 0.0) {
            root = i;
            while (P[(int)(root + 1.0) - 1] < root) {
              root = P[(int)(root + 1.0) - 1];
            }
            if (i != L[qY]) {
              k = L[qY];
              while (P[(int)(k + 1.0) - 1] < k) {
                k = P[(int)(k + 1.0) - 1];
              }
              if (root > k) {
                root = k;
              }
              k = L[qY];
              while (P[(int)(k + 1.0) - 1] < k) {
                b_j = P[(int)(k + 1.0) - 1];
                P[(int)(k + 1.0) - 1] = root;
                k = b_j;
              }
              P[(int)(k + 1.0) - 1] = root;
            }
            while (P[(int)(i + 1.0) - 1] < i) {
              k = P[(int)(i + 1.0) - 1];
              P[(int)(i + 1.0) - 1] = root;
              i = k;
            }
            P[(int)(i + 1.0) - 1] = root;
            L[qY] = root;
          }
        }
        i = L[r + 1242 * (c - 1)];
        if (i != 0.0) {
          root = i;
          while (P[(int)(root + 1.0) - 1] < root) {
            root = P[(int)(root + 1.0) - 1];
          }
          if (i != L[qY]) {
            k = L[qY];
            while (P[(int)(k + 1.0) - 1] < k) {
              k = P[(int)(k + 1.0) - 1];
            }
            if (root > k) {
              root = k;
            }
            k = L[qY];
            while (P[(int)(k + 1.0) - 1] < k) {
              b_j = P[(int)(k + 1.0) - 1];
              P[(int)(k + 1.0) - 1] = root;
              k = b_j;
            }
            P[(int)(k + 1.0) - 1] = root;
          }
          while (P[(int)(i + 1.0) - 1] < i) {
            k = P[(int)(i + 1.0) - 1];
            P[(int)(i + 1.0) - 1] = root;
            i = k;
          }
          P[(int)(i + 1.0) - 1] = root;
          L[qY] = root;
        }
      }
    }
  }
  k = 1.0;
  c = 1;
  while (c <= 2208) {
    long long b_i;
    int stripeFirstLabel;
    if (c < -2147483647) {
      qY = MIN_int32_T;
    } else {
      qY = c - 1;
    }
    b_i = (long long)rt_roundd_snf((double)qY / 2.0) * 621LL;
    if (b_i < -2147483648LL) {
      b_i = -2147483648LL;
    }
    stripeFirstLabel = (int)b_i + 1;
    qY = chunksSizeAndLabels[c];
    if (((int)b_i + 1 < 0) && (qY < MAX_int32_T - (int)b_i)) {
      qY = MIN_int32_T;
    } else if (((int)b_i + 1 > 0) && (qY > 2147483646 - (int)b_i)) {
      qY = MAX_int32_T;
    } else {
      qY = ((int)b_i + qY) + 1;
    }
    for (r = stripeFirstLabel + 1; r <= qY; r++) {
      b_j = P[r - 1];
      if (b_j < (double)r - 1.0) {
        P[r - 1] = P[(int)(b_j + 1.0) - 1];
      } else {
        P[r - 1] = k;
        k++;
      }
    }
    c = chunksSizeAndLabels[c - 1];
  }
  k--;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(b_r, L_tmp)

  for (b_c = 0; b_c < 2208; b_c++) {
    for (b_r = 0; b_r < 1242; b_r++) {
      L_tmp = b_r + 1242 * b_c;
      L[L_tmp] = P[(int)(L[L_tmp] + 1.0) - 1];
    }
  }
  return k;
}

double d_labelingWu_parallel(const bool im[2742336], double L[2742336])
{
  static double P[1371169];
  double b_j;
  double j;
  double k;
  double label;
  int chunksSizeAndLabels[2216];
  int L_tmp;
  int b_c;
  int b_r;
  int c;
  int c_c;
  int c_r;
  int chunksSizeAndLabels_tmp;
  int d_c;
  int i1;
  int i2;
  int i3;
  int qY;
  int r;
  int startC;
  int thread;
  int y;
  bool guard1;
  P[0] = 0.0;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(           \
        j, b_c, startC, label, chunksSizeAndLabels_tmp, y, i1, i2, d_c, c_r,   \
            i3, guard1)

  for (thread = 0; thread < 8; thread++) {
    b_c = thread * 276 + 1;
    chunksSizeAndLabels_tmp = (thread + 1) * 276;
    chunksSizeAndLabels[b_c - 1] = chunksSizeAndLabels_tmp + 1;
    y = (int)ceil(((double)b_c - 1.0) * 1242.0 / 2.0);
    label = (double)y + 1.0;
    startC = b_c;
    i1 = thread * 276;
    i2 = chunksSizeAndLabels_tmp - i1;
    for (d_c = 0; d_c < i2; d_c++) {
      b_c = (i1 + d_c) + 1;
      for (c_r = 0; c_r < 1242; c_r++) {
        i3 = c_r + 1242 * (b_c - 1);
        if (im[i3]) {
          guard1 = false;
          if ((c_r > 0) && im[i3 - 1]) {
            if (b_c > startC) {
              chunksSizeAndLabels_tmp = c_r + 1242 * (b_c - 2);
              if (im[chunksSizeAndLabels_tmp]) {
                L[i3] = L[chunksSizeAndLabels_tmp];
                while (P[(int)(L[i3] + 1.0) - 1] < L[i3]) {
                  L[i3] = P[(int)(L[c_r + 1242 * (b_c - 1)] + 1.0) - 1];
                }
                if (L[chunksSizeAndLabels_tmp] != L[i3 - 1]) {
                  j = L[i3 - 1];
                  while (P[(int)(j + 1.0) - 1] < j) {
                    j = P[(int)(j + 1.0) - 1];
                  }
                  if (L[c_r + 1242 * (b_c - 1)] > j) {
                    L[i3] = j;
                  }
                  while (P[(int)(L[i3 - 1] + 1.0) - 1] <
                         L[(c_r + 1242 * (b_c - 1)) - 1]) {
                    j = P[(int)(L[(c_r + 1242 * (b_c - 1)) - 1] + 1.0) - 1];
                    P[(int)(L[(c_r + 1242 * (b_c - 1)) - 1] + 1.0) - 1] = L[i3];
                    L[i3 - 1] = j;
                  }
                  P[(int)(L[(c_r + 1242 * (b_c - 1)) - 1] + 1.0) - 1] = L[i3];
                }
                while (P[(int)(L[chunksSizeAndLabels_tmp] + 1.0) - 1] <
                       L[chunksSizeAndLabels_tmp]) {
                  j = P[(int)(L[c_r + 1242 * (b_c - 2)] + 1.0) - 1];
                  P[(int)(L[c_r + 1242 * (b_c - 2)] + 1.0) - 1] = L[i3];
                  L[chunksSizeAndLabels_tmp] = j;
                }
                P[(int)(L[c_r + 1242 * (b_c - 2)] + 1.0) - 1] = L[i3];
              } else {
                L[i3] = L[i3 - 1];
              }
            } else {
              L[i3] = L[i3 - 1];
            }
          } else if (b_c > startC) {
            chunksSizeAndLabels_tmp = c_r + 1242 * (b_c - 2);
            if (im[chunksSizeAndLabels_tmp]) {
              L[i3] = L[chunksSizeAndLabels_tmp];
            } else {
              guard1 = true;
            }
          } else {
            guard1 = true;
          }
          if (guard1) {
            L[i3] = label;
            P[(int)(label + 1.0) - 1] = label;
            label++;
          }
        } else {
          L[i3] = 0.0;
        }
      }
    }
    j = label - ((double)y + 1.0);
    if (j < 2.147483648E+9) {
      chunksSizeAndLabels_tmp = (int)j;
    } else {
      chunksSizeAndLabels_tmp = MAX_int32_T;
    }
    chunksSizeAndLabels[startC] = chunksSizeAndLabels_tmp;
  }
  for (c = chunksSizeAndLabels[0] - 1; c + 1 <= 2208;
       c = chunksSizeAndLabels[c] - 1) {
    for (r = 0; r < 1242; r++) {
      qY = r + 1242 * c;
      k = L[qY];
      if (k != 0.0) {
        double i;
        i = L[r + 1242 * (c - 1)];
        if (i != 0.0) {
          double root;
          root = i;
          while (P[(int)(root + 1.0) - 1] < root) {
            root = P[(int)(root + 1.0) - 1];
          }
          if (i != k) {
            k = L[qY];
            while (P[(int)(k + 1.0) - 1] < k) {
              k = P[(int)(k + 1.0) - 1];
            }
            if (root > k) {
              root = k;
            }
            k = L[qY];
            while (P[(int)(k + 1.0) - 1] < k) {
              b_j = P[(int)(k + 1.0) - 1];
              P[(int)(k + 1.0) - 1] = root;
              k = b_j;
            }
            P[(int)(k + 1.0) - 1] = root;
          }
          while (P[(int)(i + 1.0) - 1] < i) {
            k = P[(int)(i + 1.0) - 1];
            P[(int)(i + 1.0) - 1] = root;
            i = k;
          }
          P[(int)(i + 1.0) - 1] = root;
          L[qY] = root;
        }
      }
    }
  }
  k = 1.0;
  c = 1;
  while (c <= 2208) {
    long long b_i;
    int stripeFirstLabel;
    if (c < -2147483647) {
      qY = MIN_int32_T;
    } else {
      qY = c - 1;
    }
    b_i = qY * 1242LL;
    if (b_i < -2147483648LL) {
      b_i = -2147483648LL;
    }
    stripeFirstLabel = (int)rt_roundd_snf((double)b_i / 2.0) + 1;
    qY = chunksSizeAndLabels[c];
    if ((stripeFirstLabel < 0) && (qY < MIN_int32_T - stripeFirstLabel)) {
      qY = MIN_int32_T;
    } else if ((stripeFirstLabel > 0) &&
               (qY > MAX_int32_T - stripeFirstLabel)) {
      qY = MAX_int32_T;
    } else {
      qY += stripeFirstLabel;
    }
    for (r = stripeFirstLabel + 1; r <= qY; r++) {
      b_j = P[r - 1];
      if (b_j < (double)r - 1.0) {
        P[r - 1] = P[(int)(b_j + 1.0) - 1];
      } else {
        P[r - 1] = k;
        k++;
      }
    }
    c = chunksSizeAndLabels[c - 1];
  }
  k--;
#pragma omp parallel for num_threads(omp_get_max_threads()) private(b_r, L_tmp)

  for (c_c = 0; c_c < 2208; c_c++) {
    for (b_r = 0; b_r < 1242; b_r++) {
      L_tmp = b_r + 1242 * c_c;
      L[L_tmp] = P[(int)(L[L_tmp] + 1.0) - 1];
    }
  }
  return k;
}

/* End of code generation (bwlabel.c) */
