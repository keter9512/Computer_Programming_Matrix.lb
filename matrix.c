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

float* elementWiseMutiply(float* A, float* B, int rows, int cols)
{
    if (A == NULL || B == NULL || rows <= 0 || cols <= 0)
    {
        return NULL;
    }

    float* result = (float*)malloc(sizeof(float) * rows * cols);
    if (result == NULL)
    {
        return NULL; // Memory allocation failed
    }

    int size = rows * cols;
    for (int i = 0; i < size; i++)
    {
        result[i] = A[i] * B[i];
    }

    return result;
}
