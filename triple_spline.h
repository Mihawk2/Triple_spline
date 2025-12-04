#ifndef __TRIPLE_SPLINE_H__
#define __TRIPLE_SPLINE_H__

	#ifdef __cplusplus
	extern "C" {
	#endif

	#include "my_struct.h"
	#include "initialize.h"
	#include "my_operation.h"
	#include <stdio.h>

	#define MAXLEN              10

	extern void Init(void);
	extern Matrix *cal_coeff(Point p[], int len);

	#ifdef __cplusplus
	}
	#endif

#endif
