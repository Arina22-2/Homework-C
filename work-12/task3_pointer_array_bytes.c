#include <stdio.h>
#include <stddef.h>

void print_bytes(void *value, size_t size);

int main(void)
{
    int a[10] = {1,2,3,4,5,6,7,8,9,10};
    int *p = a + 4, i;
    int whole = 12345;
    float single = 12345.0f;
    double real = 12345.0;
    printf("Адрес массива: %p, адрес первого элемента: %p, адрес всего массива: %p\n", (void *)a, (void *)&a[0], (void *)&a);
    printf("Адрес p=%p, значение *p=%d; p+4=%p; p-2=%p\n", (void *)p, *p, (void *)(p + 4), (void *)(p - 2));
    p = a; p++;
    printf("После p++: адрес %p, значение %d\n", (void *)p, *p);
    printf("p+4: адрес %p, значение %d\n", (void *)(p + 4), *(p + 4));
    p = a + 4;
    printf("p-2: адрес %p, значение %d\n", (void *)(p - 2), *(p - 2));
    printf("Элементы через один вперёд: ");
    for (p = a; p < a + 10; p += 2) printf("%d ", *p);
    printf("\nЭлементы с конца: ");
    p = a + 10;
    for (i = 0; i < 10; i++) { p--; printf("%d ", *p); }
    printf("\nБайты int 12345: "); print_bytes(&whole, sizeof(whole));
    printf("Байты float 12345.0: "); print_bytes(&single, sizeof(single));
    printf("Байты double 12345.0: "); print_bytes(&real, sizeof(real));
    return 0;
}
void print_bytes(void *value, size_t size)
{
    unsigned char *bytes = (unsigned char *)value;
    size_t i;
    for (i = 0; i < size; i++) printf("%u ", (unsigned int)bytes[i]);
    { int marker = 1; if (*(unsigned char *)&marker == 1) printf("(little-endian)\n"); else printf("(big-endian)\n"); }
}




