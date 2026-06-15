#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <stdbool.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_M 100
#define MAX_N 100

typedef struct {
    long comparisons;
    long swaps;
} SortStats;

// --- ФУНКЦИЯ БЕЗОПАСНОГО ВВОДА ЧИСЕЛ ---
int getSafeInt(const char* prompt, int min, int max) {
    int value;
    char term;
    while (1) {
        printf("%s", prompt);
        // Проверяем, что введено именно число и после него идет перевод строки/пробел
        if (scanf("%d%c", &value, &term) == 2 && (term == '\n' || term == ' ')) {
            if (value >= min && value <= max) return value;
            printf("Ошибка: число должно быть в диапазоне от %d до %d!\n", min, max);
        }
        else {
            printf("Ошибка: некорректный ввод! Введите целое число.\n");
            while (getchar() != '\n'); // Очистка буфера от "мусора"
        }
    }
}

// --- ПУЗЫРЬКОВАЯ СОРТИРОВКА ---
SortStats bubbleSort(int matrix[MAX_M][MAX_N], int M, int col) {
    SortStats stats = { 0, 0 };
    for (int i = 0; i < M - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < M - 1 - i; j++) {
            stats.comparisons++;
            if (matrix[j][col] > matrix[j + 1][col]) {
                int temp = matrix[j][col];
                matrix[j][col] = matrix[j + 1][col];
                matrix[j + 1][col] = temp;
                stats.swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return stats;
}

// --- СОРТИРОВКА ВЫБОРОМ ---
SortStats selectionSort(int matrix[MAX_M][MAX_N], int M, int col) {
    SortStats stats = { 0, 0 };
    for (int i = 0; i < M - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < M; j++) {
            stats.comparisons++;
            if (matrix[j][col] < matrix[min_idx][col]) min_idx = j;
        }
        if (min_idx != i) {
            int temp = matrix[i][col];
            matrix[i][col] = matrix[min_idx][col];
            matrix[min_idx][col] = temp;
            stats.swaps++;
        }
    }
    return stats;
}

// --- СОРТИРОВКА ВСТАВКАМИ ---
SortStats insertionSort(int matrix[MAX_M][MAX_N], int M, int col) {
    SortStats stats = { 0, 0 };
    for (int i = 1; i < M; i++) {
        int key = matrix[i][col], j = i - 1;
        while (j >= 0) {
            stats.comparisons++;
            if (matrix[j][col] > key) {
                matrix[j + 1][col] = matrix[j][col];
                stats.swaps++;
                j--;
            }
            else break;
        }
        matrix[j + 1][col] = key;
    }
    return stats;
}

// --- СОРТИРОВКА ШЕЛЛА ---
SortStats shellSort(int matrix[MAX_M][MAX_N], int M, int col) {
    SortStats stats = { 0, 0 };
    for (int gap = M / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < M; i++) {
            int temp = matrix[i][col], j = i;
            while (j >= gap) {
                stats.comparisons++;
                if (matrix[j - gap][col] > temp) {
                    matrix[j][col] = matrix[j - gap][col];
                    stats.swaps++;
                    j -= gap;
                }
                else break;
            }
            matrix[j][col] = temp;
        }
    }
    return stats;
}

// --- БЫСТРАЯ СОРТИРОВКА ---
int partition(int matrix[MAX_M][MAX_N], int col, int low, int high, SortStats* stats) {
    int pivot = matrix[high][col], i = low - 1;
    for (int j = low; j < high; j++) {
        stats->comparisons++;
        if (matrix[j][col] <= pivot) {
            i++;
            if (i != j) {
                int temp = matrix[i][col];
                matrix[i][col] = matrix[j][col];
                matrix[j][col] = temp;
                stats->swaps++;
            }
        }
    }
    if (i + 1 != high) {
        int temp = matrix[i + 1][col];
        matrix[i + 1][col] = matrix[high][col];
        matrix[high][col] = temp;
        stats->swaps++;
    }
    return i + 1;
}

void quickSortRec(int matrix[MAX_M][MAX_N], int col, int low, int high, SortStats* stats) {
    if (low < high) {
        int pi = partition(matrix, col, low, high, stats);
        quickSortRec(matrix, col, low, pi - 1, stats);
        quickSortRec(matrix, col, pi + 1, high, stats);
    }
}

SortStats quickSort(int matrix[MAX_M][MAX_N], int M, int col) {
    SortStats stats = { 0, 0 };
    if (M > 1) quickSortRec(matrix, col, 0, M - 1, &stats);
    return stats;
}

void copyMatrix(int source[MAX_M][MAX_N], int dest[MAX_M][MAX_N], int M, int N) {
    for (int i = 0; i < M; i++)
        for (int j = 0; j < N; j++) dest[i][j] = source[i][j];
}

void printMatrix(int matrix[MAX_M][MAX_N], int M, int N, const char* name) {
    printf("\n>>> Результат (%s) <<<\n", name);
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) printf("%4d", matrix[i][j]);
        printf("\n");
    }
}

int main() {
    setlocale(LC_ALL, "");
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    printf("=== ЛАБОРАТОРНАЯ РАБОТА: СОРТИРОВКИ ===\n\n");

    int M = getSafeInt("Введите количество строк M (1-100): ", 1, MAX_M);
    int N = getSafeInt("Введите количество столбцов N (1-100): ", 1, MAX_N);
    int choice = getSafeInt("Выбор ввода (1 - Случайно, 2 - Вручную): ", 1, 2);

    int matrix[MAX_M][MAX_N];
    if (choice == 1) {
        srand((unsigned int)time(NULL));
        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++) matrix[i][j] = rand() % 100;
    }
    else {
        printf("Введите %d элементов:\n", M * N);
        for (int i = 0; i < M; i++)
            for (int j = 0; j < N; j++) matrix[i][j] = getSafeInt("", -999, 999);
    }

    // Показываем исходную матрицу
    printf("\nИСХОДНАЯ МАТРИЦА:\n");
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) printf("%4d", matrix[i][j]);
        printf("\n");
    }

    SortStats stats[5];
    int sortedMatrices[5][MAX_M][MAX_N];
    const char* names[] = { "Пузырек", "Отбор", "Вставки", "Шелл", "Быстрая" };
    SortStats(*sortFuncs[])(int[MAX_M][MAX_N], int, int) = { bubbleSort, selectionSort, insertionSort, shellSort, quickSort };

    // Обработка
    for (int i = 0; i < 5; i++) {
        copyMatrix(matrix, sortedMatrices[i], M, N);
        stats[i].comparisons = 0; stats[i].swaps = 0;
        for (int j = 0; j < N; j++) {
            SortStats res = sortFuncs[i](sortedMatrices[i], M, j);
            stats[i].comparisons += res.comparisons;
            stats[i].swaps += res.swaps;
        }
    }

    // Сначала выводим отсортированные матрицы
    if (M <= 15 && N <= 15) {
        printf("\n--- ОТСОРТИРОВАННЫЕ МАТРИЦЫ ---");
        for (int i = 0; i < 5; i++) printMatrix(sortedMatrices[i], M, N, names[i]);
    }

    // В конце — финальная таблица статистики
    printf("\n===============================================\n");
    printf("           ИТОГОВАЯ ТАБЛИЦА СТАТИСТИКИ\n");
    printf("===============================================\n");
    printf("%-15s %-15s %-15s\n", "Метод", "Сравнений", "Перестановок");
    printf("-----------------------------------------------\n");
    for (int i = 0; i < 5; i++) {
        printf("%-15s %-15ld %-15ld\n", names[i], stats[i].comparisons, stats[i].swaps);
    }
    printf("===============================================\n");

    return 0;
}