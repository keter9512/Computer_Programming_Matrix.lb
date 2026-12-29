#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>

float* MtrixAddition(float* matrixA, float* matrixB, int rows, int cols)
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
int main()
{
    int rows = 2;
    int cols = 3;
    float matrixA[6] = {1, 2, 3, 4, 5, 6};
    float matrixB[6] = {6, 5, 4, 3, 2, 1};

    float* addedMatrix = MtrixAddition(matrixA, matrixB, rows, cols);
    if (addedMatrix == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Original Matrix A:\n");
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%.2f ", matrixA[i * cols + j]);
        }
        printf("\n");
    }

    printf("\nOriginal Matrix B:\n");
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%.2f ", matrixB[i * cols + j]);
        }
        printf("\n");
    }

    printf("\nAdded Matrix:\n");
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%.2f ", addedMatrix[i * cols + j]);
        }
        printf("\n");
    }

    free(addedMatrix);
    return 0;
}
