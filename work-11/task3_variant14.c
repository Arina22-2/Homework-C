#include <stdio.h>
#define MAX 100
int main(void)
{
    int a[MAX], n, i, max, max_i, count = 0;
    printf("Введите размер массива (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) return 1;
    for (i = 0; i < n; i++) { printf("a[%d] = ", i); if (scanf("%d", &a[i]) != 1) return 1; }
    max = a[0]; max_i = 0;
    for (i = 1; i < n; i++) if (a[i] > max) { max = a[i]; max_i = i; }
    for (i = 0; i < max_i; i++) if (a[i] > 0) count++;
    printf("Максимальный элемент = %d, его индекс = %d\n", max, max_i);
    printf("Количество положительных элементов до максимального: %d\n", count);
    return 0;
}
