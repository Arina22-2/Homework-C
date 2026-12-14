#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void fill_array(double *a, int n);
void print_array(double *a, int n);
double *make_array(double *a, int na, double *b, int nb, double *c, int nc);

int main(void)
{
    double *a, *b, *c, *d;
    int na, nb, nc;
    srand((unsigned int)time(NULL));
    na = 10 + rand() % 41;
    nb = 10 + rand() % 41;
    nc = 10 + rand() % 41;
    a = malloc(na * sizeof(double));
    b = malloc(nb * sizeof(double));
    c = malloc(nc * sizeof(double));
    if (a == NULL || b == NULL || c == NULL) {
        puts("Ошибка выделения памяти.");
        free(a); free(b); free(c);
        return 1;
    }
    fill_array(a, na); fill_array(b, nb); fill_array(c, nc);
    d = make_array(a, na, b, nb, c, nc);
    if (d == NULL) {
        puts("Ошибка выделения памяти.");
        free(a); free(b); free(c);
        return 1;
    }
    printf("Массив A: "); print_array(a, na);
    printf("Массив B: "); print_array(b, nb);
    printf("Массив C: "); print_array(c, nc);
    printf("Массив D: "); print_array(d, na + nb + 1);
    free(a); free(b); free(c); free(d);
    return 0;
}
void fill_array(double *a, int n)
{
    int i;
    for (i = 0; i < n; i++) a[i] = (rand() % 201 - 100) / 10.0;
}
void print_array(double *a, int n)
{
    int i;
    for (i = 0; i < n; i++) printf("%.1f ", a[i]);
    printf("\n");
}
double *make_array(double *a, int na, double *b, int nb, double *c, int nc)
{
    double *d, sum = 0.0;
    int i, j = 0;
    d = malloc((na + nb + 1) * sizeof(double));
    if (d == NULL) return NULL;
    for (i = 0; i < na; i++) d[j++] = a[i];
    for (i = nb - 1; i >= 0; i--) d[j++] = b[i];
    for (i = 0; i < nc; i++) sum += c[i];
    d[j] = sum;
    return d;
}
