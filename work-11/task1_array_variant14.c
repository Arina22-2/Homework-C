#include <stdio.h>
#define N 10

int main(void)
{
    float a[N], b[N];
    float sum = 0.0f, average;
    int i;

    printf("Введите 10 вещественных чисел:\n");
    for (i = 0; i < N; i++) {
        printf("a[%d] = ", i + 1);
        if (scanf("%f", &a[i]) != 1) {
            printf("Ошибка ввода.\n");
            return 1;
        }
        b[i] = a[i];
        if (i % 2 == 1) b[i] = b[i] + 1.0f;
        sum = sum + a[i];
    }
    average = sum / N;

    printf("\n| номер | исходное | новое |\n");
    for (i = 0; i < N; i++)
        printf("| %5d | %8.2f | %5.2f |\n", i + 1, a[i], b[i]);
    printf("Среднее исходных элементов: %.2f\n", average);
    return 0;
}
