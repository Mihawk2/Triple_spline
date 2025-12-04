#include "my_operation.h"
#define EPS 1e-12

Matrix* copy_mat(Matrix* original)
{
    if (original == NULL) return NULL;
    
    Matrix* copy = init_mat(original->m, original->n);
    if (copy == NULL) return NULL;
    
    for (int i = 0; i < original->m; i++) {
        for (int j = 0; j < original->n; j++) {
            copy->arr[i][j] = original->arr[i][j];
        }
    }
    return copy;
}

Matrix* add_mat(Matrix* A, Matrix* B)
{
    
    if (A == NULL || B == NULL) {
        printf("错误：输入矩阵为空！\n");
        return NULL;
    }
    
    
    if (A->m != B->m || A->n != B->n) {
        printf("错误：矩阵维度不匹配！加法要求两矩阵维度相同。\n");
        printf("矩阵A: %d x %d, 矩阵B: %d x %d\n", A->m, A->n, B->m, B->n);
        return NULL;
    }
    
    
    Matrix* result = init_mat(A->m, A->n);
    if (result == NULL) {
        return NULL;
    }
    
    
    for (int i = 0; i < A->m; i++) {
        for (int j = 0; j < A->n; j++) {
            result->arr[i][j] = A->arr[i][j] + B->arr[i][j];
        }
    }
    
    return result;
}

Matrix* multiply_mat(Matrix* A, Matrix* B)
{
    
    if (A == NULL || B == NULL) {
        printf("错误：输入矩阵为空！\n");
        return NULL;
    }
    
    
    if (A->n != B->m) {
        printf("错误：矩阵维度不满足乘法条件！\n");
        printf("矩阵A的列数(%d)必须等于矩阵B的行数(%d)\n", A->n, B->m);
        return NULL;
    }
    
    
    Matrix* result = init_mat(A->m, B->n);
    if (result == NULL) {
        return NULL;
    }
    
    
    for (int i = 0; i < A->m; i++) {
        for (int j = 0; j < B->n; j++) {
            double sum = 0.0;
            for (int k = 0; k < A->n; k++) {
                sum += A->arr[i][k] * B->arr[k][j];
            }
            result->arr[i][j] = sum;
        }
    }
    
    return result;
}

Matrix* dotply_mat(Matrix* A, Matrix* B)
{
    if (A == NULL || B == NULL) {
        printf("错误：输入矩阵为空！\n");
        return NULL;
    }
    
    
    if (A->m != B->m || A->n != B->n) {
        printf("错误：矩阵维度不匹配！加法要求两矩阵维度相同。\n");
        printf("矩阵A: %d x %d, 矩阵B: %d x %d\n", A->m, A->n, B->m, B->n);
        return NULL;
    }

    Matrix* result = init_mat(A->m, A->n);
    if (result == NULL) {
        return NULL;
    }

    for (int i = 0; i < A->m; i++) {
        for (int j = 0; j < A->n; j++) {
            result->arr[i][j] = A->arr[i][j] * B->arr[i][j];
        }
    }
    
    return result;
}

double det_mat(Matrix* mat)
{
    // 检查是否为方阵
    if (mat == NULL || mat->m != mat->n) {
        printf("错误：只有方阵才能计算行列式！\n");
        return 0.0;
    }
    
    // 创建矩阵副本以免修改原矩阵
    Matrix* temp = copy_mat(mat);
    if (temp == NULL) return 0.0;
    
    int n = temp->m;
    double det = 1.0;
    const double EPSILON = 1e-10;
    
    if (n == 1)
    {
        return mat->arr[0][0];
    }
    if (n == 2)
    {
        return (mat->arr[0][0] * mat->arr[1][1] - mat->arr[0][1] * mat->arr[1][0]);
    }
    if (n == 3)
    {
        return (mat->arr[0][0] * mat->arr[1][1] * mat->arr[2][2] + 
                mat->arr[0][1] * mat->arr[1][2] * mat->arr[2][0] + 
                mat->arr[0][2] * mat->arr[1][0] * mat->arr[2][1] - 
                mat->arr[0][0] * mat->arr[1][2] * mat->arr[2][1] - 
                mat->arr[0][1] * mat->arr[1][0] * mat->arr[2][2] - 
                mat->arr[0][2] * mat->arr[1][1] * mat->arr[2][0]);
    }
    unsigned int j = 0;
    // 高斯消元法
    for (unsigned int i = 0; i < n; i++)
    {
        // 判断主对角线元素是否为 0
        if (temp->arr[i][i] == 0)
        {
            // 按列查找主元，如果主元存在非0元，则交换行
            for (j = i + 1; j < n; j++)
            {
                if (temp->arr[j][i] != 0)
                {
                    double* arr_row_temp = temp->arr[j];
                    temp->arr[j] = temp->arr[i];
                    temp->arr[i] = arr_row_temp;
                    det *= -1;
                }
            }
            // 如果下三角元均为0，行列式值返回0
            if (j == n)
            {
                destroy_mat(temp);
                return 0.0;
            }
            
            
        }
        
    }
    
    
    destroy_mat(temp);
    return det;
}

int matrix_inverse(const Matrix *A, Matrix *inv)
{
    if (!A || !inv) return -3;

    if (A->m != A->n)
        return -1;   // 不是方阵

    int n = A->n;

    if (inv->m != n || inv->n != n)
        return -2;   // 尺寸不匹配

    // 构造增广矩阵 [A | I]，大小 n × (2n)
    double **aug = (double **)malloc(n * sizeof(double *));
    if (!aug) return -3;

    for (int i = 0; i < n; ++i) {
        aug[i] = (double *)malloc(2 * n * sizeof(double));
        if (!aug[i]) {
            for (int k = 0; k < i; ++k) free(aug[k]);
            free(aug);
            return -3;
        }
    }

    // 初始化增广矩阵：左边是 A，右边是单位阵 I
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            aug[i][j]     = A->arr[i][j];         // A
            aug[i][j + n] = (i == j) ? 1.0 : 0.0; // I
        }
    }

    // 高斯–约当消元，带简单的行主元选取
    for (int col = 0; col < n; ++col) {
        // 1. 在当前列 col 找主元（绝对值最大）
        int pivot_row = col;
        double max_val = fabs(aug[col][col]);
        for (int r = col + 1; r < n; ++r) {
            double val = fabs(aug[r][col]);
            if (val > max_val) {
                max_val = val;
                pivot_row = r;
            }
        }

        if (max_val < EPS) {
            // 认为是奇异矩阵，不可逆
            for (int i = 0; i < n; ++i) free(aug[i]);
            free(aug);
            return -4;
        }

        // 2. 如果主元不在当前行，交换 pivot_row 和 col 两行
        if (pivot_row != col) {
            double *tmp = aug[pivot_row];
            aug[pivot_row] = aug[col];
            aug[col] = tmp;
        }

        // 3. 将主元这一行规范化，使主元变为 1
        double pivot = aug[col][col];
        for (int j = 0; j < 2 * n; ++j)
            aug[col][j] /= pivot;

        // 4. 用当前列的主元行去消去其它行该列，使该列除主元外都为 0
        for (int r = 0; r < n; ++r) {
            if (r == col) continue;
            double factor = aug[r][col];
            if (fabs(factor) < EPS) continue;
            for (int j = 0; j < 2 * n; ++j)
                aug[r][j] -= factor * aug[col][j];
        }
    }

    // 此时增广矩阵左半部分为单位阵，右半部分就是逆矩阵
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            inv->arr[i][j] = aug[i][j + n];

    // 释放增广矩阵
    for (int i = 0; i < n; ++i) free(aug[i]);
    free(aug);

    return 0;
}