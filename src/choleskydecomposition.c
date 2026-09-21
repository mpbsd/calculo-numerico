#include "linearsystems.h"

int main(void)
{
  int N = 3;
  double** A = NULL;
  double** L = NULL;
  double** R = NULL;
  double** S = NULL;
  double detA;

  matrixmalloc(&A, N);
  matrixmalloc(&L, N);
  matrixmalloc(&R, N);
  matrixmalloc(&S, N);

  A[0][0] =  5.0;
  A[0][1] = -1.0;
  A[0][2] =  2.0;
  A[1][0] = -1.0;
  A[1][1] =  8.0;
  A[1][2] =  4.0;
  A[2][0] =  2.0;
  A[2][1] =  4.0;
  A[2][2] = 10.0;

  matrixprint("A", A, N);

  detA = choleskydecomposition(A, &L, N);

  if (matrixissymmetric(A, N) && detA > 0) {
    printf("\ndet(A) = %f\n", detA);
    matrixprint("L", L, N);

    matrixtranspose(L, &R, N);
    matrixprodbymatrix(L, R, &S, N);
    matrixprodbyscalar(-1.0, S, &R, N);
    matrixsum(A, R, &S, N);

    matrixprint("A-LL^t", S, N);
  } else {
    printf("A matriz informada não é positiva definida.\n");
  }

  matrixfree(&A, N);
  matrixfree(&L, N);
  matrixfree(&R, N);
  matrixfree(&S, N);

  exit(EXIT_SUCCESS);
}
