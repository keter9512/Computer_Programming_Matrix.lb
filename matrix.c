#include "matrixOp.h"
#include <stdio.h>
#include <stdlib.h>

float* MtrixTranspose(float* matrix, int rows, int cols)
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
int main()
{
    int rows = 2;
    int cols = 3;
    float matrix[6] = {1, 2, 3, 4, 5, 6};

    float* transposedMatrix = MtrixTranspose(matrix, rows, cols);
    if (transposedMatrix == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Original Matrix:\n");
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%.2f ", matrix[i * cols + j]);
        }
        printf("\n");
    }

    printf("\nTransposed Matrix:\n");
    for (int i = 0; i < cols; i++)
    {
        for (int j = 0; j < rows; j++)
        {
            printf("%.2f ", transposedMatrix[i * rows + j]);
        }
        printf("\n");
    }

    free(transposedMatrix);
    return 0;
}