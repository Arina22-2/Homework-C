#include <stdio.h>
#include <stdlib.h>
#include <math.h>

double* full_elements(double *array, int n);
double* calc_elements(double *array, int n);
int put_elements(double *array, int n);

double* full_elements(double *array, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        double x = n == 1 ? 1.0 : 1.0 + 2.0 * i / (n - 1);
        double c = cos(3.141592653589793 * x);
        array[i] = x * x - c * c;
    }
    return array;
}
double* calc_elements(double *array, int n)
{
    double *result = (double *)malloc(n * sizeof(double));
    int i;
    if (result == NULL) return NULL;
    for (i = 0; i < n; i++) { result[i] = array[i]; if (i % 2 == 1) result[i] += 1.0; }
    return result;
}
int put_elements(double *array, int n)
{
    int i; for (i = 0; i < n; i++) printf("%.2f ", array[i]); printf("\n"); return 0;
}
int main(void)
{
    double *a, *b;
    int n;
    printf("Введите размер массива (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) return 1;
    a = (double *)malloc(n * sizeof(double));
    if (a == NULL) { puts("error"); return 1; }
    if (full_elements(a, n) == NULL) { free(a); return 1; }
    b = calc_elements(a, n);
    if (b == NULL) { free(a); puts("error"); return 1; }
    printf("Исходный массив: "); put_elements(a, n);
    printf("После увеличения каждого второго элемента на 1: "); put_elements(b, n);
    free(a); free(b);
    return 0;
}

