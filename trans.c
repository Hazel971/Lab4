/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    int values[8];
    if ((N == 32 && M == 32) || (N == 64 && M == 64)) {
        for (int row = 0; row < N; row += 8) {
            for (int col = 0; col < M; col += 8) {
                for (int i = 0; i < (N == 32 ? 8 : 4); ++i) {
                    for (int j = 0; j < 8; ++j)
                        values[j] = A[row+i][col+j];
                    for (int j = 0; j < 4; ++j) {
                        B[col+j][row+i] = values[j];
                        if (N == 32)
                            B[col+j+4][row+i] = values[j+4];
                        else
                            B[col+j][row+i+4] = values[j+4];
                    }
                }
                if (N == 64) {
                    /* Exchange the staged upper-right quadrant for the lower-left. */
                    for (int j = 0; j < 4; ++j) {
                        for (int i = 0; i < 4; ++i)
                            values[i] = A[row+4+i][col+j];
                        for (int i = 0; i < 4; ++i)
                            values[i+4] = B[col+j][row+4+i];
                        for (int i = 0; i < 4; ++i)
                            B[col+j][row+4+i] = values[i];
                        for (int i = 0; i < 4; ++i)
                            B[col+j+4][row+i] = values[i+4];
                    }
                    for (int i = 4; i < 8; ++i) {
                        for (int j = 0; j < 4; ++j)
                            values[j] = A[row+i][col+4+j];
                        for (int j = 0; j < 4; ++j)
                            B[col+4+j][row+i] = values[j];
                    }
                }
            }
        }
        return;
    }
    for (int row = 0; row < N; row += 16)
        for (int col = 0; col < M; col += 16)
            for (int i = row; i < N && i < row+16; ++i)
                for (int j = col; j < M && j < col+16; ++j)
                    B[j][i] = A[i][j];
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

