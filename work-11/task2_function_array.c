#include <stdio.h>
#include <math.h>

#define N 100

double function(double x);

int main(void)
{
    double a[N], sum_pos = 0.0, sum_neg = 0.0;
    int i, pos = 0, neg = 0;

    for (i = 0; i < N; i++) {
        double x = 1.0 + 2.0 * i / (N - 1);
        a[i] = function(x);
        if (a[i] > 0) { sum_pos += a[i]; pos++; }
        else if (a[i] < 0) { sum_neg += a[i]; neg++; }
    }
    printf("Массив A: сумма положительных = %.4f, сумма отрицательных = %.4f\n", sum_pos, sum_neg);
    printf("Положительных: %d, отрицательных: %d, среднее положительных: ", pos, neg);
    if (pos > 0) printf("%.4f\n", sum_pos / pos); else printf("нет элементов\n");
    return 0;
}

double function(double x)
{
    double c = cos(3.141592653589793 * x);
    return x * x - c * c;
}



