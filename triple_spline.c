#include "triple_spline.h"

Triplecoeff triplecoeff[10];
Matrix *final_B;


int main(void)
{
    Init(); 
    Point p[10] = {
        {1, 7}, {4, 6}, {8, 13}, {10, 7}, {12, 18}, 
        {15, 24}, {18, 43}, {19, 34}, {25, 73}, {28, 62}
    };// 3 4 2 2 3 3 1 6 3;
    Matrix *A, *inv_A, *triple_m;
    A = cal_coeff(p, 10);
    // for(unsigned int i = 0; i < A->m; i++)
    // {
    //     for(unsigned int j = 0; j < A->n; j++)
    //     {
    //         printf("%.2f\t", A->arr[i][j]);
    //     }
    //     printf("    %.2f", final_B->arr[i][0]);
    //     printf("\n");
    // }
//     printf("========================================\
// ====================================================\n");
    // printf("%d", ret);
    
    return 0;
}

void Init(void)
{
    for (unsigned char i = 0; i < 10; i++)
    {
        triplecoeff[i].a = 0.0;
        triplecoeff[i].b = 0.0;
        triplecoeff[i].c = 0.0;
        triplecoeff[i].d = 0.0;
    }
}

Matrix *cal_coeff(Point p[], int len)
{
	Matrix *coeff, *B, *inv_coef, *m;
    coeff = init_mat(len, len);
    inv_coef = init_mat(len, len);
    B = init_mat(len, 1);
    // 三次样条系数ai
    for(unsigned int i = 0; i < len; i++)
    {

        if(i == 0 || i == len - 1)
        {
            B->arr[i][0] = 0;
        }
        else
        {
            // B->arr[i][0] = 6 * ((p[i + 1].y - p[i].y)/(p[i + 1].x - p[i].x) 
            //                 - (p[i].y - p[i - 1].y)/(p[i].x - p[i - 1].x));
            B->arr[i][0] = (p[i + 1].y - p[i].y)/(p[i + 1].x - p[i].x);
        }
        // printf("%.2f\n", B->arr[0][i]);

        // 存储系数矩阵以及结果矩阵，在自然边界条件下
        // 夹持边界为2*h0，h0；h(n-1)，2*h(n-1)
        // 非扭结边界为-h1，h0+h1，-h0；-h(n-1)，h(n-2)+h(n-1)，-h(n-2)
        for(unsigned int j = 0; j < len; j++)
        {
            if(i == 0 || i == len - 1)
            {
                // // 自然边界
                // if(j == i)
                // {
                //     coeff->arr[i][j] = 1;
                // }
                // else
                // {
                //     coeff->arr[i][j] = 0;
                // }
                
                // // 夹持边界
                // if (j == 0 && i == 0)
                //     coeff->arr[i][j] = 2 * (p[i + 1].x - p[i].x);
                // else if (j == 1 && i == 0)
                //     coeff->arr[i][j] = p[i + 1].x - p[i].x;
                // else if (j == len - 2 && i == len - 1)
                //     coeff->arr[i][j] = p[i].x - p[i - 1].x;
                // else if (j == len - 1 && i == len - 1)
                //     coeff->arr[i][j] = 2 * (p[i].x - p[i - 1].x);
                // else
                //     coeff->arr[i][j] = 0;


                // 非扭结边界条件
                if (j == 0 && i == 0)
                    coeff->arr[i][j] = -(p[i + 2].x - p[i + 1].x);
                else if (j == 1 && i == 0)
                    coeff->arr[i][j] = p[i + 1].x - p[i].x + p[i + 2].x - p[i + 1].x;
                else if (j == 2 && i == 0)
                    coeff->arr[i][j] = -(p[i + 1].x - p[i].x);
                else if (j == len - 3 && i == len - 1)
                    coeff->arr[i][j] = -(p[i].x - p[i - 1].x);
                else if (j == len - 2 && i == len - 1)
                    coeff->arr[i][j] = p[i].x - p[i - 1].x + p[i - 1].x - p[i - 2].x;
                else if (j == len - 1 && i == len - 1)
                    coeff->arr[i][j] = -(p[i - 1].x - p[i - 2].x);
                else
                    coeff->arr[i][j] = 0;
            }
            else
            {
                if(j == i - 1)
                {
                    coeff->arr[i][j] = p[i].x - p[i - 1].x;
                }
                else if(j == i)
                {
                    coeff->arr[i][j] = 2 * (p[i].x - p[i - 1].x + p[i + 1].x - p[i].x);
                }
                else if(j == i + 1)
                {
                    coeff->arr[i][j] = p[i + 1].x - p[i].x;
                }
                else
                {
                    coeff->arr[i][j] = 0;
                }
            }
        }
    }
    final_B = B;
    // 系数矩阵求逆，之后求出对应mi的值
    int ret = matrix_inverse(coeff, inv_coef);
    m = multiply_mat(inv_coef, B);

    /* 求出所有系数
       ai = yi
       ci = mi/2
       di = (m(i+1)-mi)/6hi
       bi = (y(i+1)-yi)/hi - hi*mi/2 - hi*(m(i+1)-mi)/6
       hi = x(i+1)-xi
    */

    for (unsigned int i = 0; i < len; i++)
    {
        triplecoeff[i].a = p[i].y;
        triplecoeff[i].c = m->arr[i][0] / 2;
        if (i != len - 1)
        {
            triplecoeff[i].d = (m->arr[i+1][0] - m->arr[i][0])/(6*(p[i+1].x - p[i].x));
            triplecoeff[i].b = (p[i+1].y - p[i].y)/(p[i+1].x - p[i].x) - 
                               (p[i+1].x - p[i].x)/2 * m->arr[i][0] - 
                               (p[i+1].x - p[i].x)/6 * (m->arr[i+1][0] - m->arr[i][0]);
        }
    }
    for (unsigned int i = 0; i < len; i++)
    {
        printf("%.6f\t%.6f\t%.6f\t%.6f\t", 
                triplecoeff[i].a, triplecoeff[i].b, triplecoeff[i].c, triplecoeff[i].d);
        printf("\n");
    }
    
    // for(unsigned int i = 0; i < coeff->m; i++)
    // {
    //     for(unsigned int j = 0; j < coeff->n; j++)
    //     {
    //         printf("%.4f\t", coeff->arr[i][j]);
    //     }
    //     printf("\n");
    // }

    // for(unsigned int i = 0; i < B->m; i++)
    // {
    //     for(unsigned int j = 0; j < B->n; j++)
    //     {
    //         printf("%.4f\t", B->arr[i][j]);
    //     }
    //     printf("\n");
    // }

    return coeff;
}

