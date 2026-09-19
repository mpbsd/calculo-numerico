#ifndef LINEAR_SYSTEMS_DOT_H
#define LINEAR_SYSTEMS_DOT_H

#include <stdio.h>
#include <stdlib.h>

#define MAX(X, Y) (((X) >= (Y)) ? (X) : (Y))
#define ABS(X) (MAX(-1.0 * (X), (X)))
#define MAXITER 4096
#define TOLERANCE 0.000001

typedef enum { T, F } bool_t;

void matrixmalloc(double*** X, int n);
void matrixfree(double*** X, int n);
void matrixprint(char* label, double** X, int n);
void matrixsum(double** X, double** Y, double*** R, int n);
void matrixprodbyscalar(double c, double** X, double*** R, int n);
void matrixprodbymatrix(double** X, double** Y, double*** R, int n);
double pludecomposition(double** A, double*** P, double*** L, double*** U, int n);
void matrixtranspose(double** X, double ***R, int n);
bool_t matrixissymmetric(double** A, int n);
double sqrt(double x);
double choleskydecomposition(double** A, double*** L, int n);

#endif
