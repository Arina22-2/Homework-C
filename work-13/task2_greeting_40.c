#include <stdio.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>

int main(void)
{
    wchar_t name[33], greeting[41];
    int i, length;
    setlocale(LC_ALL, "");
    wprintf(L"Введите имя (до 32 букв): ");
    if (wscanf(L"%32ls", name) != 1) return 1;
    for (i = 0; name[i] != L'\0'; i++) name[i] = towupper(name[i]);
    wcscpy(greeting, L"Привет, ");
    wcscat(greeting, name);
    length = (int)wcslen(greeting);
    while (length < 40) greeting[length++] = L'!';
    greeting[length] = L'\0';
    wprintf(L"%ls\n", greeting);
    return 0;
}
