#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int delete_negative(double *a, int n);
int insert_after_positive(double **a, int *n);
int print_array(double *a, int n);
int main(void)
{
    double *a;
    int n, i;
    srand((unsigned int)time(NULL));
    n = 10 + rand() % 11;
    a = (double *)malloc(n * sizeof(double));
    if (a == NULL) { puts("error"); return 1; }
    for (i = 0; i < n; i++) a[i] = (double)(rand() % 201 - 100) / 100.0;
    printf("Случайный массив: "); print_array(a, n);
    n = delete_negative(a, n);
    printf("После удаления отрицательных элементов: "); print_array(a, n);
    if (insert_after_positive(&a, &n) != 0) { free(a); puts("Ошибка выделения памяти."); return 1; }
    printf("После вставки -999 после положительных элементов: "); print_array(a, n);
    free(a);
    return 0;
}
int delete_negative(double *a, int n)
{
    int i, j = 0;
    for (i = 0; i < n; i++) if (a[i] >= 0.0) a[j++] = a[i];
    return j;
}
int insert_after_positive(double **a, int *n)
{
    int i, count = 0, j;
    double *b;
    for (i = 0; i < *n; i++) if ((*a)[i] > 0.0) count++;
    if (count == 0) return 0;
    b = (double *)malloc((*n + count) * sizeof(double));
    if (b == NULL) return 1;
    j = 0;
    for (i = 0; i < *n; i++) { b[j++] = (*a)[i]; if ((*a)[i] > 0.0) b[j++] = -999.0; }
    free(*a); *a = b; *n = j;
    return 0;
}
int print_array(double *a, int n)
{
    int i; for (i = 0; i < n; i++) printf("%.2f ", a[i]); printf("\n"); return 0;
}

