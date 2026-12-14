#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define COURSES 5
#define GROUPS 8
int main(void)
{
    int students[GROUPS][COURSES], i, j, sum = 0;
    double average;
    srand((unsigned int)time(NULL));
    for (i = 0; i < GROUPS; i++) for (j = 0; j < COURSES; j++) students[i][j] = 15 + rand() % 16;
    printf("Число студентов в группах третьего курса:\n");
    for (j = 0; j < GROUPS; j++) { printf("Группа %d: %d\n", j + 1, students[j][2]); sum += students[j][2]; }
    average = (double)sum / GROUPS;
    printf("Среднее число студентов в одной группе: %.2f\n", average);
    return 0;
}

