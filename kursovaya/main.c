#include <stdio.h>
#include <math.h>
#include <float.h>

/* Курсовой проект, подзадача 1, вариант 29.
   F1(x) = (1 + sqrt(b*x)) / (0.5 + sin(a*x)^2).
   F2(x) = acos(0.5 * |sin(u - 3)|) + 3*x,
   u = (x^2 - 7*x + 3)/(x - exp(x)) при x <= 2,
   u = atan(x)^2 при x > 2.
   Контроль: a = b = 1, F1(0) = 2, F2(0) = 1.4306301,
   F2(2) = 7.0520830. Углы задаются в радианах. */
#define MAX_POINTS 5000
#define WIDTH 71
#define HEIGHT 21

double calculate_f1(double x, double a, double b);
double calculate_f2(double x);
double calculate_value(int number, double x, double a, double b);
void show_table(int number, double a, double b, double start, double end,
                double step, int mode, int count);
void show_graph(int number, double a, double b, double start, double end);

int main(void)
{
    double a, b, x, result, start, end, step, intervals;
    int choice, number, mode, count;

    printf("Курсовой проект. Вариант 29. Федянина Арина.\n");
    printf("Введите a и b: ");
    if (scanf("%lf%lf", &a, &b) != 2 || !isfinite(a) || !isfinite(b)) {
        printf("Ошибка ввода коэффициентов.\n");
        return 1;
    }

    do {
        printf("\n1 - Значение F1(x)\n2 - Значение F2(x)\n");
        printf("3 - Таблица F1(x)\n4 - Таблица F2(x)\n");
        printf("5 - График\n6 - Завершить работу\n");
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
                result = calculate_value(choice, x, a, b);
                if (isfinite(result)) printf("F%d(%.6g) = %.7f\n", choice, x, result);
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
            default:
                printf("Выберите пункт от 1 до 6.\n");
        }
    } while (choice != 6);
    return 0;
}

double calculate_f1(double x, double a, double b)
{
    double product, angle, result;

    product = b * x;
    angle = a * x;
    if (!isfinite(product) || !isfinite(angle) || product < 0.0) return NAN;
    result = (1.0 + sqrt(product)) / (0.5 + pow(sin(angle), 2.0));
    return isfinite(result) ? result : NAN;
}

double calculate_f2(double x)
{
    double u, denominator, numerator, result;

    if (x <= 2.0) {
        denominator = x - exp(x);
        numerator = x * x - 7.0 * x + 3.0;
        if (!isfinite(denominator) || !isfinite(numerator) || denominator == 0.0) return NAN;
        u = numerator / denominator;
    }
    else {
        u = atan(x);
        u = u * u;
    }
    if (!isfinite(u)) return NAN;
    result = acos(0.5 * fabs(sin(u - 3.0))) + 3.0 * x;
    return isfinite(result) ? result : NAN;
}

double calculate_value(int number, double x, double a, double b)
{
    return number == 1 ? calculate_f1(x, a, b) : calculate_f2(x);
}

void show_table(int number, double a, double b, double start, double end,
                double step, int mode, int count)
{
    double x, result, tolerance;
    int i, printed = 0;
    tolerance = 8.0 * DBL_EPSILON * fmax(fmax(fabs(start), fabs(end)), step);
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
        result = calculate_value(number, x, a, b);
        if (isfinite(result)) printf("%15.7g | %18.7f\n", x, result);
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
    int i, j, k, row, found = 0;
    for (j = 0; j < HEIGHT; j++) for (i = 0; i < WIDTH; i++) field[j][i] = ' ';
    for (k = 0; k < 2; k++) {
        for (i = 0; i < WIDTH; i++) {
            t = (double)i / (WIDTH - 1);
            x = start * (1.0 - t) + end * t;
            y = (number == 3 || number == k + 1) ? calculate_value(k + 1, x, a, b) : NAN;
            values[k][i] = y;
            if (isfinite(y)) {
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
        y = values[k][i];
        if (isfinite(y)) {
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
