#include "initialize.h"

Matrix* init_mat(int rows, int cols)
{
    if (rows <= 0 || cols <= 0) {
        printf("错误：矩阵维度必须为正数！\n");
        return NULL;
    }
    
    Matrix* matrix = (Matrix*)malloc(sizeof(Matrix));
    if (matrix == NULL) {
        printf("错误：内存分配失败！\n");
        return NULL;
    }
    
    matrix->m = rows;
    matrix->n = cols;
    
    
    matrix->arr = (double**)malloc(rows * sizeof(double*));
    if (matrix->arr == NULL) {
        printf("错误：内存分配失败！\n");
        free(matrix);
        return NULL;
    }
    
    
    for (int i = 0; i < rows; i++) {
        matrix->arr[i] = (double*)malloc(cols * sizeof(double));
        if (matrix->arr[i] == NULL) {
            printf("错误：内存分配失败！\n");
            for (int j = 0; j < i; j++) {
                free(matrix->arr[j]);
            }
            free(matrix->arr);
            free(matrix);
            return NULL;
        }
        for (int j = 0; j < cols; j++) {
            matrix->arr[i][j] = 0.0;
        }
    }
    
    return matrix;
}