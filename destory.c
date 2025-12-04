#include "destory.h"

void destroy_mat(Matrix* matrix) {
    if (matrix == NULL) return;
    
    if (matrix->arr != NULL) {
        for (int i = 0; i < matrix->m; i++) {
            free(matrix->arr[i]);
        }
        free(matrix->arr);
    }
    free(matrix);
}