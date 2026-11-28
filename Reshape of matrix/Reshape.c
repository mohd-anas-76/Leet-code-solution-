#include <stdlib.h>

int** matrixReshape(int** mat, int matSize, int* matColSize, int r, int c, int* returnSize, int** returnColumnSizes) {
    int rows = matSize;
    int cols = matColSize[0];

    // If reshape is not possible, return a copy of the original matrix
    if (rows * cols != r * c) {
        *returnSize = rows;
        *returnColumnSizes = (int*)malloc(rows * sizeof(int));
        int** originalCopy = (int**)malloc(rows * sizeof(int*));

        for (int i = 0; i < rows; i++) {
            (*returnColumnSizes)[i] = cols;
            originalCopy[i] = (int*)malloc(cols * sizeof(int));
            for (int j = 0; j < cols; j++) {
                originalCopy[i][j] = mat[i][j];
            }
        }
        return originalCopy;
    }

    // Allocate the reshaped r x c matrix
    *returnSize = r;
    *returnColumnSizes = (int*)malloc(r * sizeof(int));
    int** reshaped = (int**)malloc(r * sizeof(int*));

    for (int i = 0; i < r; i++) {
        (*returnColumnSizes)[i] = c;
        reshaped[i] = (int*)malloc(c * sizeof(int));
    }

    // Fill in row-traversing order using a flat index k
    int total = rows * cols;
    for (int k = 0; k < total; k++) {
        reshaped[k / c][k % c] = mat[k / cols][k % cols];
    }

    return reshaped;
}
