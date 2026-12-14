#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>

int main(void)
{
    wchar_t name[50], greeting[100];
    int i;
    setlocale(LC_ALL, "");
    wprintf(L"Введите имя: ");
    if (wscanf(L"%49ls", name) != 1) return 1;
    for (i = 0; name[i] != L'\0'; i++) {
        if (i == 0) name[i] = towlower(name[i]);
        else name[i] = towupper(name[i]);
    }
    wcscpy(greeting, L"Привет, ");
    wcscat(greeting, name);
    wprintf(L"%ls!\n", greeting);
    return 0;
}
