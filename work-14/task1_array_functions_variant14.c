#include <stdio.h>
#include <math.h>
#define MAX 100

double* full_elements(double *a, int n);
int put_elements(double *a, int n);
double* calc_elements(double *a, int n);
double sum_elements(double *a, int begin, int end);
int find_element(double *a, int n, double value);
double max_in_range(double *a, int begin, int end);

int main(void)
{
    double a[MAX], *result, value, sum;
    int n, begin, end, index;
    printf("Введите количество элементов (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) return 1;
    if (full_elements(a, n) == NULL) return 1;
    printf("Исходный массив: "); put_elements(a, n);
    result = calc_elements(a, n);
    printf("После увеличения каждого второго элемента на 1: "); put_elements(result, n);
    printf("Введите границы индексов для суммы: ");
    if (scanf("%d%d", &begin, &end) != 2 || begin < 0 || end >= n || begin > end) return 1;
    sum = sum_elements(a, begin, end);
    printf("Сумма элементов = %.2f\nВведите число для поиска: ", sum);
    if (scanf("%lf", &value) != 1) return 1;
    index = find_element(a, n, value);
    if (index == -1) printf("Элемент не найден.\n"); else printf("Индекс элемента: %d\n", index);
    printf("Введите номера K и L для поиска максимума (от 1): ");
    if (scanf("%d%d", &begin, &end) != 2 || begin < 1 || end > n || begin > end) return 1;
    value = max_in_range(a, begin - 1, end - 1);
    printf("Максимум на диапазоне: %.2f\n", value);
    return 0;
}

double* full_elements(double *a, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        double x = n == 1 ? 1.0 : 1.0 + 2.0 * i / (n - 1);
        double c = cos(3.141592653589793 * x);
        a[i] = x * x - c * c;
    }
    return a;
}
int put_elements(double *a, int n)
{
    int i;
    for (i = 0; i < n; i++) printf("%.2f ", a[i]);
    printf("\n");
    return 0;
}
double* calc_elements(double *a, int n)
{
    static double b[MAX];
    int i;
    for (i = 0; i < n; i++) { b[i] = a[i]; if (i % 2 == 1) b[i] += 1.0; }
    return b;
}
double sum_elements(double *a, int begin, int end)
{
    double sum = 0.0;
    int i;
    for (i = begin; i <= end; i++) sum += a[i];
    return sum;
}
int find_element(double *a, int n, double value)
{
    int i;
    for (i = 0; i < n; i++) if (a[i] == value) return i;
    return -1;
}
double max_in_range(double *a, int begin, int end)
{
    int i, index = begin;
    for (i = begin + 1; i <= end; i++) if (a[i] > a[index]) index = i;
    return a[index];
}



