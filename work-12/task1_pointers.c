#include <stdio.h>
int main(void)
{
    char chars[2] = {'A', 'B'};
    int ints[2] = {5, 6};
    double doubles[2] = {3.14, 6.28};
    long double long_doubles[2] = {1.0L, 2.0L};
    unsigned short unsigned_shorts[2] = {10, 20};
    _Bool bools[2] = {0, 1};
    float pi_value = 3.14159f;
    char *pc = chars;
    int *pi = ints;
    double *pd = doubles;
    long double *pld = long_doubles;
    unsigned short *pus = unsigned_shorts;
    _Bool *pb = bools;
    float *p1, *p2;
    printf("Размеры указателей: char %zu, int %zu, double %zu байт\n", sizeof(pc), sizeof(pi), sizeof(pd));
    printf("Тип указателя определяет шаг: char %td, int %td, double %td байт\n", (char *)(pc + 1) - (char *)pc, (char *)(pi + 1) - (char *)pi, (char *)(pd + 1) - (char *)pd);
    printf("Другие шаги: long double %td, unsigned short %td, _Bool %td байт\n", (char *)(pld + 1) - (char *)pld, (char *)(pus + 1) - (char *)pus, (char *)(pb + 1) - (char *)pb);
    p1 = p2 = &pi_value;
    printf("p1=%p, *p1=%.5f; p2=%p, *p2=%.5f\n", (void *)p1, *p1, (void *)p2, *p2);
    printf("Адреса первых элементов: %p %p %p\n", (void *)chars, (void *)ints, (void *)doubles);
    printf("Размеры значений: char %zu, int %zu, double %zu байт\n", sizeof(chars[0]), sizeof(ints[0]), sizeof(doubles[0]));
    return 0;
}
