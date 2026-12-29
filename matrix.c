#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>

float* transpose(float* matrix, int rows, int cols)
{
    float* transposedMatrix = (float*)malloc(sizeof(float) * rows * cols);
    if (transposedMatrix == NULL)
    {
        return NULL; // Memory allocation failed
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            transposedMatrix[j * rows + i] = matrix[i * cols + j];
        }
    }

    return transposedMatrix;
}

float* matrixAdd(float* matrixA, float* matrixB, int rows, int cols)
{
    float* addedMatrix = (float*)malloc(sizeof(float) * rows * cols);
    if (addedMatrix == NULL)
    {
        return NULL; // Memory allocation failed
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            addedMatrix[i * cols + j] = matrixA[i * cols + j] + matrixB[i * cols + j];
        }
    }

    return addedMatrix;
}

float* determinant2x2(float* A)
{
    float* det = (float*)malloc(sizeof(float));
    if (det == NULL)
    {
        return NULL; // Memory allocation failed
    }

    det[0] = A[0] * A[3] - A[1] * A[2];
    return det;
}

float* determinant3x3(float* A)
{
    float* det = (float*)malloc(sizeof(float));
    if (det == NULL)
    {
        return NULL; // Memory allocation failed
    }

    // Expand along the first row, with A stored in row-major order:
    // [0 1 2]
    // [3 4 5]
    // [6 7 8]
    det[0] = A[0] * (A[4] * A[8] - A[5] * A[7])
           - A[1] * (A[3] * A[8] - A[5] * A[6])
           + A[2] * (A[3] * A[7] - A[4] * A[6]);

    return det;
}
