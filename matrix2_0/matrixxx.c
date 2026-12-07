#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>
int** create_matrix(int n, int t);
void  ochistka(int** A, int n);
void  vvod(int** A, int n, int t);
void  random_fill(int** A, int n, int t);
int   iz_faila(int** A, int* n, int* t);
void  vivod(int** A, int n, int t);
int   poisk(int** A, int n, int t, int* best_row, int* best_sum);
void  sort_row(int* row, int t);
void  sohranit(int** A, int n, int t, int row, int sum);
int main() {
    setlocale(LC_CTYPE, "RUS");
    srand(time(NULL));
    printf("*************************************************\n");
    printf("*            Курсовой проект                    *\n");
    printf("*   Дисциплина: Основы программирования         *\n");
    printf("*         Тема: Обработка матрицы               *\n");
    printf("*   Выполнил: Студенихин П.А., бОТИ-262         *\n");
    printf("*************************************************\n");
    printf("\nЗадача: Среди строк целочисленной матрицы, содержащих только нечетные элементы, найти строку с максимальной суммой модулей элементов\n\n");
    int again = 1;
    while (again) {
        int n = 0, t = 0, choice;
        int best_row = -1, best_sum = 0;
        int** A = NULL;
        printf("Выберите способ заполнения:\n");
        printf("1) Случайными числами\n");
        printf("2) Вручную\n");
        printf("3) Из файла\n");
        printf("Ответ: ");
        scanf_s("%d", &choice);
        if (choice == 3) {
            if (iz_faila(NULL, &n, &t) == 0) continue;
            A = create_matrix(n, t);
            iz_faila(A, &n, &t);
        }
        else {
            printf("Введите количество строк: ");
            scanf_s("%d", &n);
            printf("Введите количество столбцов: ");
            scanf_s("%d", &t);
            if (n <= 0 || t <= 0) {
                printf("Ошибка: размеры должны быть больше нуля.\n");
                continue;              
            }
            A = create_matrix(n, t);
            if (choice == 1) random_fill(A, n, t);
            else if (choice == 2) vvod(A, n, t);
            else { printf("Неверный выбор, будет рандом\n"); random_fill(A, n, t); }
        }
        printf("\nИсходная матрица:\n");
        vivod(A, n, t);
        if (poisk(A, n, t, &best_row, &best_sum)) {
            printf("\nСтрока %d — только нечётные, сумма модулей = %d\n", best_row + 1, best_sum);
            printf("Строка до сортировки: ");
            for (int j = 0; j < t; j++) printf("%d ", A[best_row][j]);
            printf("\n");
            sort_row(A[best_row], t);
            printf("Строка после сортировки: ");
            for (int j = 0; j < t; j++) printf("%d ", A[best_row][j]);
            printf("\n");
            printf("\nПреобразованная матрица:\n");
            vivod(A, n, t);
            int save;
            printf("\nСохранить результат в файл? (1 - да, 0 - нет): ");
            scanf_s("%d", &save);
            if (save == 1) {
                sohranit(A, n, t, best_row, best_sum);
            }
        }
        else {
            printf("\nСтрок, состоящих только из нечётных элементов, не найдено.\n");
        }
        ochistka(A, n);
        printf("\nПродолжить работу? (1 - да, 0 - нет): ");
        scanf_s("%d", &again);
        printf("\n");
    }
    printf("Программа завершена.\n");
    return 0;
}
//ВЫДЕЛЕНИЕ ПАМЯТИ 
int** create_matrix(int n, int t) {
    int** A = malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        A[i] = malloc(t * sizeof(int));
    return A;
}
void ochistka(int** A, int n) {
    for (int i = 0; i < n; i++) free(A[i]);
    free(A);
}
//РУЧНОЙ ВВОД 
void vvod(int** A, int n, int t) {
    printf("Введите элементы:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < t; j++) {
            printf("A[%d][%d] = ", i, j);
            scanf_s("%d", &A[i][j]);
        }
}
void random_fill(int** A, int n, int t) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < t; j++)
            A[i][j] = rand() % 41 - 20;
}
int iz_faila(int** A, int* n, int* t) {
    FILE* f = fopen("matrix.txt", "r");
    if (!f) { printf("Нет файла matrix.txt\n"); return 0; }
    if (fscanf_s(f, "%d %d", n, t) != 2) {
        printf("Ошибка чтения размеров\n");
        fclose(f);
        return 0;
    }
    if (A != NULL) {
        for (int i = 0; i < *n; i++)
            for (int j = 0; j < *t; j++)
                fscanf_s(f, "%d", &A[i][j]);
    }
    fclose(f);
    return 1;
}
// ВЫВОД МАТРИЦЫ 
void vivod(int** A, int n, int t) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < t; j++) printf("%5d", A[i][j]);
        printf("\n");
    }
}
//  ПОИСК ПО ЗАДАНИЮ 
int poisk(int** A, int n, int t, int* best_row, int* best_sum) {
    *best_row = -1;
    *best_sum = 0;
    int found = 0;
    for (int i = 0; i < n; i++) {
        int all_odd = 1;
        int sum = 0;

        for (int j = 0; j < t; j++) {
            if (A[i][j] % 2 == 0) { all_odd = 0; break; }
            sum += abs(A[i][j]);
        }
        if (all_odd) {
            found = 1;
            if (sum > *best_sum) {
                *best_sum = sum;
                *best_row = i;
            }
        }
    }
    return found;
}
//  СОРТИРОВКА СТРОКИ (ПУЗЫРЁК)
void sort_row(int* row, int t) {
    for (int i = 0; i < t - 1; i++)
        for (int j = 0; j < t - i - 1; j++)
            if (row[j] > row[j + 1]) {
                int tmp = row[j];
                row[j] = row[j + 1];
                row[j + 1] = tmp;
            }
}
// ЗАПИСЬ В ФАЙЛ
void sohranit(int** A, int n, int t, int row, int sum) {
    FILE* f = fopen("result.txt", "w");
    if (!f) { printf("Не смог создать result.txt\n"); return; }

    fprintf(f, "%d %d\n", n, t);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < t; j++) fprintf(f, "%d ", A[i][j]);
        fprintf(f, "\n");
    }
    fprintf(f, "Строка: %d\nСумма модулей: %d\n", row + 1, sum);
    fclose(f);
    printf("Сохранено в result.txt\n");
}