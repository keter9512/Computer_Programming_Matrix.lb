#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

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
        return NULL;
    }

    int size = rows * cols;
    for (int i = 0; i < size; i++)
    {
        result[i] = A[i] * B[i];
    }

    return result;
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

// Internal helpers (not exported in matrix.h)
static float det3x3Value(const float* A)
{
    return A[0] * (A[4] * A[8] - A[5] * A[7])
         - A[1] * (A[3] * A[8] - A[5] * A[6])
         + A[2] * (A[3] * A[7] - A[4] * A[6]);
}

static float* computeAdjoint(const float* A, int rows, int cols)
{
    if (A == NULL || rows != cols || (rows != 2 && rows != 3))
    {
        return NULL;
    }

    float* adj = (float*)malloc(sizeof(float) * rows * cols);
    if (adj == NULL)
    {
        return NULL;
    }

    if (rows == 2)
    {
        adj[0] = A[3];
        adj[1] = -A[1];
        adj[2] = -A[2];
        adj[3] = A[0];
        return adj;
    }

    // For 3x3: each entry is the signed determinant of the remaining 2x2 minor,
    // placed at the transposed position (cofactor matrix transpose).
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            float m[4];
            int k = 0;
            for (int i = 0; i < 3; i++)
            {
                if (i == r) continue;
                for (int j = 0; j < 3; j++)
                {
                    if (j == c) continue;
                    m[k++] = A[i * 3 + j];
                }
            }

            float minorDet = m[0] * m[3] - m[1] * m[2];
            if ((r + c) % 2 != 0)
            {
                minorDet = -minorDet;
            }

            adj[c * 3 + r] = minorDet;
        }
    }

    return adj;
}

static float* computeInverse(const float* A, int n)
{
    if (A == NULL || (n != 1 && n != 2 && n != 3))
    {
        return NULL;
    }

    float* inv = (float*)malloc(sizeof(float) * n * n);
    if (inv == NULL)
    {
        return NULL;
    }

    if (n == 1)
    {
        if (fabsf(A[0]) < 1e-8f)
        {
            free(inv);
            return NULL;
        }
        inv[0] = 1.0f / A[0];
        return inv;
    }

    if (n == 2)
    {
        float det = A[0] * A[3] - A[1] * A[2];
        if (fabsf(det) < 1e-8f)
        {
            free(inv);
            return NULL;
        }
        inv[0] = A[3] / det;
        inv[1] = -A[1] / det;
        inv[2] = -A[2] / det;
        inv[3] = A[0] / det;
        return inv;
    }

    float det = det3x3Value(A);
    if (fabsf(det) < 1e-8f)
    {
        free(inv);
        return NULL; // Singular matrix: inverse does not exist
    }

    float* adj = computeAdjoint(A, 3, 3);
    if (adj == NULL)
    {
        free(inv);
        return NULL;
    }

    for (int i = 0; i < 9; i++)
    {
        inv[i] = adj[i] / det;
    }

    free(adj);
    return inv;
}

static float* multiplyMatrix(const float* A, const float* B, int aRows, int aCols, int bCols)
{
    float* result = (float*)malloc(sizeof(float) * aRows * bCols);
    if (A == NULL || B == NULL || aRows <= 0 || aCols <= 0 || bCols <= 0 || result == NULL)
    {
        free(result);
        return NULL;
    }

    for (int i = 0; i < aRows; i++)
    {
        for (int j = 0; j < bCols; j++)
        {
            float sum = 0.0f;
            for (int k = 0; k < aCols; k++)
            {
                sum += A[i * aCols + k] * B[k * bCols + j];
            }
            result[i * bCols + j] = sum;
        }
    }

    return result;
}

float* adjoint(float* A, int rows, int cols)
{
    return computeAdjoint(A, rows, cols);
}

float* invMatrix3x3(float* A, int rows, int cols)
{
    if (rows != 3 || cols != 3)
    {
        return NULL;
    }
    return computeInverse(A, 3);
}

// Moore-Penrose pseudo-inverse for full-rank matrices (result has dimensions cols x rows).
// Returns NULL if memory allocation fails or the matrix is rank-deficient (Gram matrix singular).
float* pseudoInverse(float* A, int rows, int cols)
{
    if (A == NULL || rows <= 0 || cols <= 0 || rows > 3 || cols > 3)
    {
        return NULL;
    }

    // For an invertible square matrix, the pseudo-inverse equals the regular inverse.
    if (rows == cols)
    {
        float* inv = computeInverse(A, rows);
        if (inv != NULL)
        {
            return inv;
        }
    }

    float* At = transpose(A, rows, cols);
    if (At == NULL)
    {
        return NULL;
    }

    float* result = NULL;

    if (rows >= cols)
    {
        // Tall matrix: A+ = (A^T * A)^-1 * A^T
        float* AtA = multiplyMatrix(At, A, cols, rows, cols);
        if (AtA != NULL)
        {
            float* invAtA = computeInverse(AtA, cols);
            if (invAtA != NULL)
            {
                result = multiplyMatrix(invAtA, At, cols, cols, rows);
            }
            free(invAtA);
        }
        free(AtA);
    }
    else
    {
        // Wide matrix (rows < cols): A+ = A^T * (A * A^T)^-1
        float* AAt = multiplyMatrix(A, At, rows, cols, rows);
        if (AAt != NULL)
        {
            float* invAAt = computeInverse(AAt, rows);
            if (invAAt != NULL)
            {
                result = multiplyMatrix(At, invAAt, cols, rows, rows);
            }
            free(invAAt);
        }
        free(AAt);
    }

    free(At);
    return result;
}
