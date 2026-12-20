/*
 * Курсовой проект по дисциплине «Основы программирования и алгоритмизации».
 * Вариант 29. Федянина Арина Алексеевна, бИД-262.
 * Вычисление и табулирование функций, анализ данных и обработка массива.
 */
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#ifdef __TINYC__
/* В заголовках Tiny C Compiler эта функция может отсутствовать. */
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int, unsigned long,
    const char *, int, wchar_t *, int);
#ifndef CP_UTF8
#define CP_UTF8 65001
#endif
#ifndef MB_ERR_INVALID_CHARS
#define MB_ERR_INVALID_CHARS 8
#endif
#endif
#endif

/* Формулы варианта 29.
   F1(x) = (1 + sqrt(b*x)) / (0.5 + sin(a*x)^2).
   F2(x) = acos(0.5 * |sin(u - 3)|) + 3*x,
   u = (x^2 - 7*x + 3)/(x - exp(x)) при x <= 2,
   u = atan(x)^2 при x > 2.
   Контроль: a = b = 1, F1(0) = 2, F2(0) = 1.4306301,
   F2(2) = 7.0520830. Углы задаются в радианах. */
#define MAX_POINTS 5000
#define WIDTH 71
#define HEIGHT 21

/* Последний набор результатов доступен для сохранения и поиска. */
double saved_x[MAX_POINTS], saved_y[MAX_POINTS];
int saved_valid[MAX_POINTS];
int saved_count = 0, saved_function = 0;

/* Прототипы пользовательских функций. */
int calculate_f1(double x, double a, double b, double *result);
int calculate_f2(double x, double *result);
int calculate_value(int number, double x, double a, double b, double *result);
void show_table(int number, double a, double b, double start, double end,
                double step, int mode, int count);
void show_graph(int number, double a, double b, double start, double end);
void calculation_menu(double a, double b);
void options_menu(double a, double b);
void calculate_set(int number, double a, double b, const double xs[], int count);
int insert_values(const double source[], int count, double A, double B, double result[]);
void individual_task(void);

/* Главное меню, ввод исходных данных и вызов функций. */
int main(void)
{
    double a, b, x, result, start, end, step, intervals;
    int choice, number, mode, count;

#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    puts("=========================================================");
    puts("  КУРСОВОЙ ПРОЕКТ. Анализ функций");
    puts("  Вариант 29. Федянина Арина Алексеевна, бИД-262");
    puts("=========================================================");
    srand((unsigned)time(NULL));
    printf("Введите a и b: ");
    if (scanf("%lf%lf", &a, &b) != 2 || !isfinite(a) || !isfinite(b)) {
        printf("Ошибка ввода коэффициентов.\n");
        return 1;
    }

    do {
        puts("\n========================= МЕНЮ =========================");
        puts(" [1] Вычислить значение F1(x)");
        puts(" [2] Вычислить значение F2(x)");
        puts(" [3] Табулировать F1(x)");
        puts(" [4] Табулировать F2(x)");
        puts(" [5] Построить график");
        puts(" [6] Завершить работу");
        puts(" [7] Дополнительные расчёты");
        puts(" [8] Файл, максимум, поиск и индивидуальное задание");
        puts("========================================================");
        printf("Ваш выбор: ");
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода пункта меню.\n");
            return 1;
        }
        switch (choice) {
            case 1:
            case 2:
                printf("Введите x: ");
                if (scanf("%lf", &x) != 1 || !isfinite(x)) {
                    printf("Ошибка ввода x.\n");
                    return 1;
                }
                saved_valid[0] = calculate_value(choice, x, a, b, &result);
                saved_count = 1;
                saved_function = choice;
                saved_x[0] = x;
                if (saved_valid[0]) saved_y[0] = result;
                if (saved_valid[0]) printf("F%d(%.6g) = %.7f\n", choice, x, result);
                else printf("Значение не вычислено: недопустимый аргумент или переполнение.\n");
                break;
            case 3:
            case 4:
                printf("1 - (xn, xk), 2 - [xn, xk), 3 - (xn, xk], 4 - [xn, xk]\n");
                printf("Введите тип промежутка, xn, xk и шаг: ");
                if (scanf("%d%lf%lf%lf", &mode, &start, &end, &step) != 4 ||
                    !isfinite(start) || !isfinite(end) || !isfinite(step)) {
                    printf("Ошибка ввода промежутка.\n");
                    return 1;
                }
                if (mode < 1 || mode > 4 || start > end || step <= 0.0) {
                    printf("Проверьте тип промежутка, границы и шаг.\n");
                    break;
                }
                intervals = (end - start) / step;
                if (!isfinite(intervals) || intervals > MAX_POINTS - 1 ||
                    (start < end && start + step == start)) {
                    printf("Неверный шаг или слишком много точек.\n");
                    break;
                }
                count = (int)floor(intervals + 1e-10) + 1;
                show_table(choice - 2, a, b, start, end, step, mode, count);
                break;
            case 5:
                printf("График: 1 - F1, 2 - F2, 3 - обе функции: ");
                if (scanf("%d", &number) != 1) {
                    printf("Ошибка ввода номера графика.\n");
                    return 1;
                }
                if (number < 1 || number > 3) {
                    printf("Неверный номер графика.\n");
                    break;
                }
                printf("Введите начало и конец диапазона: ");
                if (scanf("%lf%lf", &start, &end) != 2 ||
                    !isfinite(start) || !isfinite(end)) {
                    printf("Ошибка ввода диапазона.\n");
                    return 1;
                }
                if (start >= end) printf("Начало должно быть меньше конца.\n");
                else show_graph(number, a, b, start, end);
                break;
            case 6:
                printf("Работа завершена.\n");
                break;
            case 7:
                calculation_menu(a, b);
                break;
            case 8:
                options_menu(a, b);
                break;
            default:
                printf("Выберите пункт от 1 до 8.\n");
        }
    } while (choice != 6);
    return 0;
}

/* Вычисление первой функции с проверкой допустимости. */
int calculate_f1(double x, double a, double b, double *result)
{
    double product, angle, value;

    product = b * x;
    angle = a * x;
    if (!isfinite(product) || !isfinite(angle) || product < 0.0) return 0;
    value = (1.0 + sqrt(product)) / (0.5 + pow(sin(angle), 2.0));
    if (!isfinite(value)) return 0;
    *result = value;
    return 1;
}

/* Вычисление второй функции с выбором ветви для u. */
int calculate_f2(double x, double *result)
{
    double u, denominator, numerator, value;

    if (x <= 2.0) {
        denominator = x - exp(x);
        numerator = x * x - 7.0 * x + 3.0;
        if (!isfinite(denominator) || !isfinite(numerator) || denominator == 0.0) return 0;
        u = numerator / denominator;
    }
    else {
        u = atan(x);
        u = u * u;
    }
    if (!isfinite(u)) return 0;
    value = acos(0.5 * fabs(sin(u - 3.0))) + 3.0 * x;
    if (!isfinite(value)) return 0;
    *result = value;
    return 1;
}

int calculate_value(int number, double x, double a, double b, double *result)
{
    if (number == 1) return calculate_f1(x, a, b, result);
    if (number == 2) return calculate_f2(x, result);
    return 0;
}

/* Табулирование на промежутке с учётом его границ. */
void show_table(int number, double a, double b, double start, double end,
                double step, int mode, int count)
{
    double x, result, tolerance;
    int i, printed = 0;
    tolerance = 8.0 * DBL_EPSILON * fmax(fmax(fabs(start), fabs(end)), step);
    saved_count = 0;
    saved_function = number;
    if (tolerance > step * 1e-7) tolerance = step * 1e-7;
    if (start < end && tolerance > (end - start) * 1e-7)
        tolerance = (end - start) * 1e-7;
    printf("\n%15s | %18s\n", "x", number == 1 ? "F1(x)" : "F2(x)");
    printf("------------------------------------\n");
    for (i = 0; i < count; i++) {
        x = start + i * step;
        if (fabs(x - end) <= tolerance) x = end;
        if (x > end || (i == 0 && (mode == 1 || mode == 3)) ||
            (x == end && (mode == 1 || mode == 2))) continue;
        saved_valid[saved_count] = calculate_value(number, x, a, b, &result);
        saved_x[saved_count] = x;
        if (saved_valid[saved_count]) saved_y[saved_count] = result;
        if (saved_valid[saved_count++]) printf("%15.7g | %18.7f\n", x, result);
        else printf("%15.7g | %18s\n", x, "не вычислено");
        printed++;
    }
    if (!printed) printf("На выбранной сетке нет точек.\n");
}

/* График выводится точками в консоль; две функции обозначаются 1 и 2. */
void show_graph(int number, double a, double b, double start, double end)
{
    char field[HEIGHT][WIDTH];
    double values[2][WIDTH], x, y, low = 0.0, high = 0.0, scale, t;
    int valid[2][WIDTH];
    int i, j, k, row, found = 0;
    for (j = 0; j < HEIGHT; j++) for (i = 0; i < WIDTH; i++) field[j][i] = ' ';
    for (k = 0; k < 2; k++) {
        for (i = 0; i < WIDTH; i++) {
            t = (double)i / (WIDTH - 1);
            x = start * (1.0 - t) + end * t;
            valid[k][i] = 0;
            if (number == 3 || number == k + 1)
                valid[k][i] = calculate_value(k + 1, x, a, b, &y);
            if (valid[k][i]) {
                values[k][i] = y;
                if (!found || y < low) low = y;
                if (!found || y > high) high = y;
                found = 1;
            }
        }
    }
    if (!found) {
        printf("Нет вычисленных точек для графика.\n");
        return;
    }
    scale = fmax(fabs(low), fabs(high));
    if (scale == 0.0) scale = 1.0;
    for (k = 0; k < 2; k++) for (i = 0; i < WIDTH; i++) {
        if (valid[k][i]) {
            y = values[k][i];
            if (low == high) row = HEIGHT / 2;
            else row = (int)round((high / scale - y / scale) /
                                  (high / scale - low / scale) * (HEIGHT - 1));
            if (row < 0) row = 0;
            if (row >= HEIGHT) row = HEIGHT - 1;
            field[row][i] = field[row][i] == ' ' ? (char)('1' + k) : '*';
        }
    }
    printf("\nГрафик: 1 - F1, 2 - F2, * - совпадение точек.\n");
    printf("Верхняя граница y = %.6g\n", high);
    for (j = 0; j < HEIGHT; j++) {
        printf("|");
        for (i = 0; i < WIDTH; i++) putchar(field[j][i]);
        printf("|\n");
    }
    printf("Нижняя граница y = %.6g\n", low);
    printf("x: от %.6g до %.6g; 71 точка по горизонтали.\n", start, end);
}

/* Печать и запоминание произвольного набора аргументов. */
void calculate_set(int number, double a, double b, const double xs[], int count)
{
    int i;
    saved_count = count;
    saved_function = number;
    printf("\n%15s | %18s\n", "x", number == 1 ? "F1(x)" : "F2(x)");
    printf("------------------------------------\n");
    for (i = 0; i < count; i++) {
        saved_x[i] = xs[i];
        saved_valid[i] = calculate_value(number, xs[i], a, b, &saved_y[i]);
        if (saved_valid[i]) printf("%15.7g | %18.7g\n", xs[i], saved_y[i]);
        else printf("%15.7g | %18s\n", xs[i], "не вычислено");
    }
}

void clear_input(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

/* Имена файлов вводятся в UTF-8. */
FILE *open_text_file(const char *path, int write_mode)
{
#ifdef _WIN32
    wchar_t wide_path[256];
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, path, -1,
                             wide_path, 256)) return NULL;
    return _wfopen(wide_path, write_mode ? L"w" : L"r");
#else
    return fopen(path, write_mode ? "w" : "r");
#endif
}

int read_function(void)
{
    int number;
    printf("Выберите функцию (1 или 2): ");
    if (scanf("%d", &number) != 1) { clear_input(); return 0; }
    if (number != 1 && number != 2) return 0;
    return number;
}

/* Расчёты для заданного набора, десяти или случайных точек. */
void calculation_menu(double a, double b)
{
    double xs[MAX_POINTS], start, step, end, t;
    int mode, number, count, i;
    printf("1 - Ввести набор значений x\n2 - 10 точек от x с шагом\n");
    printf("3 - Случайные точки в открытом интервале\n0 - Назад\nВыбор: ");
    if (scanf("%d", &mode) != 1) { clear_input(); return; }
    if (mode == 0) return;
    if (mode < 1 || mode > 3 || !(number = read_function())) {
        printf("Неверный выбор.\n"); return;
    }
    if (mode == 1) {
        printf("Количество значений (1..%d): ", MAX_POINTS);
        if (scanf("%d", &count) != 1) { clear_input(); return; }
        if (count < 1 || count > MAX_POINTS) { printf("Неверное количество.\n"); return; }
        printf("Введите %d значений x: ", count);
        for (i = 0; i < count; i++) {
            if (scanf("%lf", &xs[i]) != 1) { clear_input(); printf("Ошибка ввода.\n"); return; }
            if (!isfinite(xs[i])) { printf("Требуется конечное число.\n"); return; }
        }
    } else if (mode == 2) {
        count = 10;
        printf("Введите начальное x и ненулевой шаг: ");
        if (scanf("%lf%lf", &start, &step) != 2) { clear_input(); return; }
        if (!isfinite(start) || !isfinite(step) || step == 0 || start + step == start) {
            printf("Недопустимые начальное значение или шаг.\n"); return;
        }
        for (i = 0; i < count; i++) {
            xs[i] = start + i * step;
            if (!isfinite(xs[i]) || (i > 0 && xs[i] == xs[i-1])) {
                printf("Переполнение или недостаточная точность сетки.\n"); return;
            }
        }
    } else {
        printf("Введите левую и правую границы и количество точек: ");
        if (scanf("%lf%lf%d", &start, &end, &count) != 3) { clear_input(); return; }
        if (!isfinite(start) || !isfinite(end) || start >= end ||
            count < 1 || count > MAX_POINTS || nextafter(start, end) >= end) {
            printf("Неверные границы или количество точек.\n"); return;
        }
        for (i = 0; i < count; i++) {
            t = ((double)rand() + 1.0) / ((double)RAND_MAX + 2.0);
            xs[i] = start * (1.0 - t) + end * t;
            if (xs[i] <= start) xs[i] = nextafter(start, end);
            if (xs[i] >= end) xs[i] = nextafter(end, start);
        }
    }
    calculate_set(number, a, b, xs, count);
}

/* Работа с файлом и дополнительные операции над результатами. */
void options_menu(double a, double b)
{
    double xs[MAX_POINTS], value, target, epsilon, max_value;
    int mode, number, count, status, i, found, best;
    char path[256];
    FILE *file;
    printf("1 - Прочитать аргументы из файла и вычислить\n");
    printf("2 - Сохранить последнюю таблицу в файл\n");
    printf("3 - Максимум последнего набора\n4 - Найти аргументы по значению функции\n");
    printf("5 - Индивидуальное задание с массивом\n0 - Назад\nВыбор: ");
    if (scanf("%d", &mode) != 1) { clear_input(); return; }
    if (mode == 0) return;
    if (mode == 5) {
        individual_task();
        return;
    }
    if (mode == 1) {
        number = read_function();
        if (!number) { printf("Неверный номер функции.\n"); return; }
        printf("Имя входного файла без пробелов: ");
        if (scanf("%255s", path) != 1) return;
        file = open_text_file(path, 0);
        if (!file) { printf("Не удалось открыть файл.\n"); return; }
        count = 0;
        while ((status = fscanf(file, "%lf", &value)) == 1) {
            if (!isfinite(value) || count == MAX_POINTS) {
                printf("Некорректное число или слишком много значений.\n"); fclose(file); return;
            }
            xs[count++] = value;
        }
        if (status != EOF || ferror(file) || count == 0) {
            printf("Файл пуст, содержит некорректные данные или не прочитан.\n"); fclose(file); return;
        }
        fclose(file);
        calculate_set(number, a, b, xs, count);
        return;
    }
    if (mode < 2 || mode > 4) { printf("Неверный выбор.\n"); return; }
    if (!saved_count) { printf("Сначала вычислите значения функции.\n"); return; }
    if (mode == 2) {
        printf("Имя выходного файла без пробелов (существующий файл будет перезаписан): ");
        if (scanf("%255s", path) != 1) return;
        file = open_text_file(path, 1);
        if (!file) { printf("Не удалось открыть файл для записи.\n"); return; }
        fprintf(file, "x\tF%d(x)\n", saved_function);
        for (i = 0; i < saved_count; i++) {
            if (saved_valid[i]) fprintf(file, "%.17g\t%.17g\n", saved_x[i], saved_y[i]);
            else fprintf(file, "%.17g\tundefined\n", saved_x[i]);
        }
        if (fclose(file) != 0) printf("Ошибка записи файла.\n");
        else printf("Таблица сохранена.\n");
    } else if (mode == 3) {
        found = 0; best = 0; max_value = 0;
        for (i = 0; i < saved_count; i++) {
            if (saved_valid[i] && (!found || saved_y[i] > max_value)) {
                found = 1; best = i; max_value = saved_y[i];
            }
        }
        if (found) printf("Максимум F%d(%.17g) = %.17g\n", saved_function, saved_x[best], max_value);
        else printf("Нет вычисленных значений.\n");
    } else {
        printf("Введите значение функции и абсолютную точность (>= 0): ");
        if (scanf("%lf%lf", &target, &epsilon) != 2) { clear_input(); return; }
        if (!isfinite(target) || !isfinite(epsilon) || epsilon < 0) {
            printf("Недопустимое значение или точность.\n"); return;
        }
        found = 0;
        for (i = 0; i < saved_count; i++) {
            if (saved_valid[i] && fabs(saved_y[i] - target) <= epsilon) {
                printf("x = %.17g; F%d(x) = %.17g\n", saved_x[i], saved_function, saved_y[i]);
                found++;
            }
        }
        if (!found) printf("Совпадений в последнем наборе нет.\n");
    }
}

/* Вставки проверяются только для исходных элементов массива. */
int insert_values(const double source[], int count, double A, double B, double result[])
{
    int i, size = 0;
    for (i = 0; i < count; i++) {
        if (source[i] > A) result[size++] = A;
        result[size++] = source[i];
        if (source[i] < B) result[size++] = B;
    }
    return size;
}

void individual_task(void)
{
    double source[MAX_POINTS], result[3 * MAX_POINTS], A, B;
    int count, size, i;
    printf("Количество исходных элементов (1..%d): ", MAX_POINTS);
    if (scanf("%d", &count) != 1) { clear_input(); return; }
    if (count < 1 || count > MAX_POINTS) {
        printf("Неверное количество.\n"); return;
    }
    printf("Введите %d элементов массива: ", count);
    for (i = 0; i < count; i++) {
        if (scanf("%lf", &source[i]) != 1) { clear_input(); return; }
        if (!isfinite(source[i])) { printf("Требуется конечное число.\n"); return; }
    }
    printf("Введите A и B: ");
    if (scanf("%lf%lf", &A, &B) != 2) { clear_input(); return; }
    if (!isfinite(A) || !isfinite(B)) { printf("Требуются конечные числа.\n"); return; }
    size = insert_values(source, count, A, B, result);
    printf("Преобразованный массив (%d):\n", size);
    for (i = 0; i < size; i++) printf("%.17g%s", result[i], i + 1 == size ? "\n" : " ");
}
