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

float* matrixMutiply3x3(float* A, float* B)
{
    if (A == NULL || B == NULL)
    {
        return NULL;
    }

    float* result = (float*)malloc(sizeof(float) * 9);
    if (result == NULL)
    {
        return NULL; // Memory allocation failed
    }

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            float sum = 0.0f;
            for (int k = 0; k < 3; k++)
            {
                sum += A[i * 3 + k] * B[k * 3 + j];
            }
            result[i * 3 + j] = sum;
        }
    }

    return result;
}
