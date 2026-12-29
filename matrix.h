#ifndef MATRIX_H
#define MATRIX_H

float* matrixAdd(float* A, float* B, int rows, int cols);
float* elementWiseMutiply(float* A, float* B, int rows, int cols);
float* transpose(float* A, int rows, int cols);
float* matrixMutiply3x3(float* A, float* B);
float* determinant2x2(float* A);
float* determinant3x3(float* A);
float* adjoint(float* A, int rows, int cols);
float* invMatrix3x3(float* A, int rows, int cols);
float* pseudoInverse(float* A, int rows, int cols);

#endif