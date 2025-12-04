#ifndef __MY_OPERATION_H__
#define __MY_OPERATION_H__

	#ifdef __cplusplus
	extern "C" {
	#endif

	#include "my_struct.h"
	#include "initialize.h"
	#include "destory.h"
    #include <stdlib.h>
    #include <stdio.h>
	#include <math.h>

	Matrix* add_mat(Matrix* mat_1, Matrix* mat_2);
	Matrix* multiply_mat(Matrix* mat_1, Matrix* mat_2);
	Matrix* dotply_mat(Matrix* A, Matrix* B);
	double det_mat(Matrix* mat);
	Matrix* inv_mat(Matrix* mat);
	int matrix_inverse(const Matrix *A, Matrix *inv);

	#ifdef __cplusplus
	}
	#endif

#endif
