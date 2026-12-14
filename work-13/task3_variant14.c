#include <stdio.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>

int main(void)
{
    wchar_t line[500];
    int wanted, length = 0, count = 0, i;
    setlocale(LC_ALL, "");
    wprintf(L"Введите предложение: ");
    if (fgetws(line, 500, stdin) == NULL) return 1;
    wprintf(L"Введите длину слова: ");
    if (wscanf(L"%d", &wanted) != 1) return 1;
    for (i = 0; ; i++) {
        if (line[i] == L'\0' || iswspace(line[i])) {
            if (length == wanted && length > 0) count++;
            length = 0;
            if (line[i] == L'\0') break;
        } else if (!iswpunct(line[i])) length++;
    }
    wprintf(L"Слов заданной длины: %d\n", count);
    return 0;
}
