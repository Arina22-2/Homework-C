#include <stdio.h>
#include <stddef.h>
#include <wchar.h>
#define PRINT_SIZE(type, name) { type values[2]; printf(name ": %td байт\n", (char *)&values[1] - (char *)&values[0]); }
int main(void)
{
    PRINT_SIZE(char, "char");
    PRINT_SIZE(short int, "short int");
    PRINT_SIZE(unsigned short int, "unsigned short int");
    PRINT_SIZE(int, "int");
    PRINT_SIZE(unsigned char, "unsigned char");
    PRINT_SIZE(wchar_t, "wchar_t");
    PRINT_SIZE(long long int, "long long int");
    PRINT_SIZE(size_t, "size_t");
    PRINT_SIZE(float, "float");
    PRINT_SIZE(double, "double");
    PRINT_SIZE(signed int, "signed int");
    return 0;
}
