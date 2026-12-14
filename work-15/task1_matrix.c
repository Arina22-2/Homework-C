#include <stdio.h>
#define MAX 20
int main(void)
{
    int a[MAX][MAX], rows, cols, i, j, row, col, minimum, maximum, value, found = 0;
    printf("Введите число строк и столбцов (1-20): ");
    if (scanf("%d%d", &rows, &cols) != 2 || rows < 1 || rows > MAX || cols < 1 || cols > MAX) return 1;
    for (i = 0; i < rows; i++) for (j = 0; j < cols; j++) a[i][j] = i + j;
    printf("Матрица (значение элемента равно сумме индексов):\n");
    for (i = 0; i < rows; i++) { for (j = 0; j < cols; j++) printf("%4d", a[i][j]); printf("\n"); }
    printf("Введите номер строки для поиска минимума: ");
    if (scanf("%d", &row) != 1 || row < 1 || row > rows) return 1;
    minimum = a[row - 1][0];
    for (j = 1; j < cols; j++) if (a[row - 1][j] < minimum) minimum = a[row - 1][j];
    printf("Минимум в строке: %d\n", minimum);
    printf("Введите номер столбца для поиска максимума: ");
    if (scanf("%d", &col) != 1 || col < 1 || col > cols) return 1;
    maximum = a[0][col - 1];
    for (i = 1; i < rows; i++) if (a[i][col - 1] > maximum) maximum = a[i][col - 1];
    printf("Максимум в столбце: %d\n", maximum);
    printf("Введите значение для поиска на диагонали: ");
    if (scanf("%d", &value) != 1) return 1;
    for (i = 0; i < rows && i < cols; i++) if (a[i][i] == value) found = 1;
    if (found) printf("Значение есть на диагонали.\n"); else printf("Значение не найдено на диагонали.\n");
    return 0;
}
