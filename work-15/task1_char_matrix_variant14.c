#include <stdio.h>
#define MAX 20
int main(void)
{
    char a[MAX][MAX], value, minimum, maximum;
    int rows, cols, i, j, row, col, found = 0;
    printf("Введите число строк и столбцов (1-20): ");
    if (scanf("%d%d", &rows, &cols) != 2 || rows < 1 || rows > MAX || cols < 1 || cols > MAX) return 1;
    for (i = 0; i < rows; i++) for (j = 0; j < cols; j++) a[i][j] = 'A' + j;
    printf("     "); for (j = 0; j < cols; j++) printf("%3d", j); printf("\n");
    for (i = 0; i < rows; i++) {
        printf("%3d: ", i);
        for (j = 0; j < cols; j++) printf("%3c", a[i][j]);
        printf("\n");
    }
    printf("Левый нижний элемент: %c\n", a[rows - 1][0]);
    printf("Индекс строки для поиска минимума: ");
    if (scanf("%d", &row) != 1 || row < 0 || row >= rows) return 1;
    minimum = a[row][0];
    for (j = 1; j < cols; j++) if (a[row][j] < minimum) minimum = a[row][j];
    printf("Минимум в строке: %c\n", minimum);
    printf("Индекс столбца для поиска максимума: ");
    if (scanf("%d", &col) != 1 || col < 0 || col >= cols) return 1;
    maximum = a[0][col];
    for (i = 1; i < rows; i++) if (a[i][col] > maximum) maximum = a[i][col];
    printf("Максимум в столбце: %c\n", maximum);
    printf("Буква для поиска на диагонали: ");
    scanf(" %c", &value);
    for (i = 0; i < rows && i < cols; i++) if (a[i][i] == value) found = 1;
    if (found) printf("Буква найдена.\n"); else printf("Буква не найдена.\n");
    return 0;
}
