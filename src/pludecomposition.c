#include "linearsystems.h"

int main(void)
{
  int N = 3;
  double** A = NULL;
  double** P = NULL;
  double** L = NULL;
  double** U = NULL;
  double** R = NULL;
  double** S = NULL;
  double detA;

  matrixmalloc(&A, N);
  matrixmalloc(&P, N);
  matrixmalloc(&L, N);
  matrixmalloc(&U, N);
  matrixmalloc(&R, N);
  matrixmalloc(&S, N);

  A[0][0] = 10.0;
  A[0][1] =  9.0;
  A[0][2] =  9.0;
  A[1][0] =  1.0;
  A[1][1] =  2.0;
  A[1][2] =  3.0;
  A[2][0] =  7.0;
  A[2][1] =  2.0;
  A[2][2] =  8.0;

  matrixprint("A", A, N);

  detA = pludecomposition(A, &P, &L, &U, N);

  printf("\ndet(A) = %+12.6f\n", detA);

  matrixprint("P", P, N);
  matrixprint("L", L, N);
  matrixprint("U", U, N);

  matrixprodbymatrix(L, U, &R, N);
  matrixprodbymatrix(P, R, &S, N);
  matrixprodbyscalar(-1.0, S, &R, N);
  matrixsum(A, R, &S, N);

  matrixprint("A-PLU", S, N);

  matrixfree(&A, N);
  matrixfree(&P, N);
  matrixfree(&L, N);
  matrixfree(&U, N);
  matrixfree(&R, N);
  matrixfree(&S, N);

  exit(EXIT_SUCCESS);
}
