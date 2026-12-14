#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 7

void fill_matrix(int a[N][N]);
void print_matrix(int a[N][N]);
void transpose(int a[N][N], int t[N][N]);
int sum_negative_row(int a[N][N], int row);
int count_neighbors(int a[N][N], int type);
void find_max(int a[N][N], int *row, int *col);

int main(void)
{
    int a[N][N], t[N][N], row, col, horizontal, vertical;
    srand((unsigned int)time(NULL));
    fill_matrix(a);
    transpose(a, t);
    printf("Исходная матрица:\n"); print_matrix(a);
    printf("Транспонированная матрица:\n"); print_matrix(t);
    printf("Сумма отрицательных элементов пятой строки: %d\n", sum_negative_row(a, 4));
    horizontal = count_neighbors(a, 0);
    vertical = count_neighbors(a, 1);
    printf("Одинаковых соседей в строках: %d\n", horizontal);
    printf("Одинаковых соседей в столбцах: %d\n", vertical);
    printf("Одинаковых соседей в строках и столбцах: %d\n", horizontal + vertical);
    find_max(a, &row, &col);
    printf("Максимум %d, строка %d, столбец %d\n", a[row][col], row + 1, col + 1);
    return 0;
}
void fill_matrix(int a[N][N])
{
    int i, j;
    for (i = 0; i < N; i++) for (j = 0; j < N; j++) a[i][j] = rand() % 21 - 10;
}
void print_matrix(int a[N][N])
{
    int i, j;
    for (i = 0; i < N; i++) { for (j = 0; j < N; j++) printf("%4d", a[i][j]); printf("\n"); }
}
void transpose(int a[N][N], int t[N][N])
{
    int i, j;
    for (i = 0; i < N; i++) for (j = 0; j < N; j++) t[j][i] = a[i][j];
}
int sum_negative_row(int a[N][N], int row)
{
    int j, sum = 0;
    for (j = 0; j < N; j++) if (a[row][j] < 0) sum += a[row][j];
    return sum;
}
int count_neighbors(int a[N][N], int type)
{
    int i, j, count = 0;
    for (i = 0; i < N; i++) for (j = 0; j < N; j++) {
        if (type == 0 && j + 1 < N && a[i][j] == a[i][j + 1]) count++;
        if (type == 1 && i + 1 < N && a[i][j] == a[i + 1][j]) count++;
    }
    return count;
}
void find_max(int a[N][N], int *row, int *col)
{
    int i, j;
    *row = 0; *col = 0;
    for (i = 0; i < N; i++) for (j = 0; j < N; j++) {
        if (a[i][j] >= a[*row][*col]) { *row = i; *col = j; }
    }
}
