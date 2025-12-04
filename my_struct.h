#ifndef __MY_STRUCT_H__
#define __MY_STRUCT_H__

	#ifdef __cplusplus
	extern "C" {
	#endif
	
	
	typedef struct
	{
		double x;
		double y;
	}Point;
	
	typedef struct
	{
		int real;
		int imagine;
	}Complex;
	
	typedef struct
	{
		double a;
		double b;
		double c;
		double d;
	}Triplecoeff;
	
	typedef struct
	{
		int m;
		int n;
		double **arr;
	}Matrix;
	
	#ifdef __cplusplus
	}
	#endif

#endif
