#include "linearsystems.h"

void matrixmalloc(double*** X, int n)
{
  int i;

  *X = malloc(n * sizeof(double*));

  for (i = 0; i <= n - 1; i++) {
    (*X)[i] = malloc(n * sizeof(double));
  }
}

void matrixfree(double*** X, int n)
{
  int i;

  for (i = 0; i <= n - 1; i++) {
    free((*X)[i]);
  }

  free(*X);
}

void matrixprint(char* label, double** X, int n)
{
  int i;
  int j;

  printf("\n%s: \n", label);

  for (i = 0; i <= n - 1; i++) {
    for (j = 0; j <= n - 1; j++) {
      printf("%s%+12.6f%s", (j == 0) ? "[" : " ",
          X[i][j], (j == n - 1) ? "]\n" : " ");
    }
  }
}

void matrixsum(double** X, double** Y, double*** R, int n)
{
  int i;
  int j;

  for (i = 0; i <= n - 1; i++) {
    for (j = 0; j <= n - 1; j++) {
      (*R)[i][j] = X[i][j] + Y[i][j];
    }
  }
}

void matrixprodbyscalar(double c, double** X, double*** R, int n)
{
  int i;
  int j;

  for (i = 0; i <= n - 1; i++) {
    for (j = 0; j <= n - 1; j++) {
      (*R)[i][j] = c * X[i][j];
    }
  }
}

void matrixprodbymatrix(double** X, double** Y, double*** R, int n)
{
  int i;
  int j;
  int k;

  for (i = 0; i <= n - 1; i++) {
    for (j = 0; j <= n - 1; j++) {
      (*R)[i][j] = 0;
      for (k = 0; k <= n - 1; k++) {
        (*R)[i][j] += X[i][k] * Y[k][j];
      }
    }
  }
}

double pludecomposition(double** A, double*** P, double*** L, double*** U, int n)
{
  int i;
  int j;
  int k;
  int p;
  int* pivot = NULL;
  double** B = NULL;
  double d = 1.0;
  double m;
  double r;
  double t;

  pivot = malloc(n * sizeof(int));
  matrixmalloc(&B, n);

  for (i = 0; i <= n - 1; i++) {
    pivot[i] = i;
    for (j = 0; j <= n - 1; j++) {
      B[i][j] = A[i][j];
    }
  }

  for (j = 0; j <= n - 1; j++) {
    p = j;
    m = ABS(B[j][j]);
    for (k = j + 1; k <= n - 1; k++) {
      if (ABS(B[k][j]) > m) {
        m = ABS(B[k][j]);
        p = k;
      }
    }
    if (p != j) {
      for (k = 0; k <= n - 1; k++) {
        t = B[j][k];
        B[j][k] = B[p][k];
        B[p][k] = t;
      }
      i = pivot[j];
      pivot[j] = pivot[p];
      pivot[p] = i;
      d *= -1.0;
    }
    d *= B[j][j];
    if (ABS(B[j][j]) != 0) {
      r = 1.0 / B[j][j];
      for (i = j + 1; i <= n - 1; i++) {
        m = B[i][j] * r;
        B[i][j] = m;
        for (k = j + 1; k <= n - 1; k++) {
          B[i][k] = B[i][k] - m * B[j][k];
        }
      }
    }
  }

  for (i = 0; i <= n - 1; i++) {
    for (j = 0; j <= n - 1; j++) {
      (*P)[i][j] = (i == pivot[j]) ? 1.0 : 0.0;
      if (i <= j) {
        (*L)[i][j] = (i == j) ? 1.0 : 0.0;
        (*U)[i][j] = B[i][j];
      } else {
        (*L)[i][j] = B[i][j];
        (*U)[i][j] = 0.0;
      }
    }
  }

  free(pivot);
  matrixfree(&B, n);

  return d;
}

void matrixtranspose(double** X, double*** R, int n)
{
  int i;
  int j;

  for (i = 0; i <= n - 1; i++) {
    for (j = 0; j <= n - 1; j++) {
      (*R)[i][j] = X[j][i];
    }
  }
}

bool_t matrixissymmetric(double** A, int n)
{
  int i;
  int j;
  int b = 1;

  for (i = 0; i <= n - 1; i++) {
    for (j = i; j <= n - 1; j++) {
      b *= (A[i][j] == A[j][i]) ? 1 : 0;
    }
  }

  return (b == 1) ? T : F;
}

double sqrt(double x)
{
  double y = 1.0;
  int n = 0;

  if (x >= 0) {
    while (ABS(y * y - x) >= TOLERANCE && n <= MAXITER) {
      y = 0.5 * (y + x / y);
      ++n;
    }
  } else {
    y = -1.0;
  }

  return y;
}

double choleskydecomposition(double** A, double*** L, int n)
{
  double** B = NULL;
  double d = 1.0;
  double r;
  double s;
  double t;
  int i;
  int j;
  int k;

  matrixmalloc(&B, n);

  for (i = 0; i <= n - 1; i++) {
    for (j = 0; j <= n - 1; j++) {
      B[i][j] = A[i][j];
    }
  }

  for (j = 0; j <= n - 1; j++) {
    s = 0.0;
    for (k = 0; k <= j - 1; k++) {
      s += B[j][k] * B[j][k];
    }
    t = B[j][j] - s;
    if (t > 0) {
      B[j][j] = sqrt(t);
      r = 1.0 / B[j][j];
      d *= t;
      for (i = j + 1; i <= n - 1; i++) {
        s = 0.0;
        for (k = 0; k <= j - 1; k++) {
          s += B[i][k] * B[j][k];
        }
        B[i][j] = (B[i][j] - s) * r;
      }
    } else {
      d = -1.0;
    }
  }

  if (d > 0) {
    for (i = 0; i <= n - 1; i++) {
      for (j = 0; j <= n - 1; j++) {
        (*L)[i][j] = (i < j) ? 0.0 : B[i][j];
      }
    }
  }

  matrixfree(&B, n);

  return d;
}
