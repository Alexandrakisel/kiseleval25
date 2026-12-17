/*
 * Лабораторная работа 25. Теория ГСЧ
 * Задание 1: игра "Угадай число" + 4* игра в кости
 * Задание 2: функции генерации случайных чисел четырьмя способами
 * Задание 3 (с 5* и вариантом 7): генерация в произвольном интервале,
 *            упорядочивание первой половины массива по возрастанию,
 *            оценка последовательности гистограммой частот
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <windows.h>

#define N 1000    /* максимальный размер массива для оценки */
#define K 10      /* число оценок (корзин) для гистограммы */
#define R 50      /* максимальная высота гистограммы в символах */

/* ================= ЗАДАНИЕ 1 ================= */

/* Игра "Угадай число" */
void z1(void)
{
    int m, k, tries = 0;

    m = 1 + rand() % 10;   /* загаданное число от 1 до 10 */

    printf("Я загадал число от 1 до 10. Угадайте его!\n");
    while (1)
    {
        printf("Введите число: ");
        if (scanf("%d", &k) != 1)
            return;
        tries++;

        if (k == m)          /* проверка k == m и диагностическое сообщение */
        {
            printf("Угадали! Это число %d. Попыток: %d\n", m, tries);
            break;
        }
        else if (k < m)
            printf("Больше!\n");
        else
            printf("Меньше!\n");
    }
}

/* 4*. Игра в кости: игрок против компьютера, по два кубика у каждого */
void z1_dice(void)
{
    int p1, p2;
    char c;

    printf("Игра в кости. Бросаем по два кубика (1..6).\n");
    do
    {
        p1 = 1 + rand() % 6 + rand() % 6;   /* сумма двух кубиков игрока */
        p2 = 1 + rand() % 6 + rand() % 6;   /* сумма двух кубиков компьютера */

        printf("Ваши кубики: %d  Кубики компьютера: %d -> ", p1, p2);
        if (p1 > p2)      printf("вы выиграли!\n");
        else if (p1 < p2) printf("компьютер выиграл.\n");
        else              printf("ничья.\n");

        printf("Ещё раз? (y/n): ");
        scanf(" %c", &c);   /* пробел перед %c пропускает '\n' в буфере */
    } while (c == 'y' || c == 'Y');
}

/* ================= ЗАДАНИЕ 2 ================= */

/* Целое число от 1 до mmax */
int rand10(int mmax)
{
    return 1 + rand() % mmax;
}

/* Вещественное число в диапазоне [dmin, dmax] */
double rand_double(double dmin, double dmax)
{
    return dmin + (dmax - dmin) * rand() / (double)RAND_MAX;
}

/* n целых чисел от 1 до mmax.
   Обращение к другой разработанной функции: внутри цикла зовётся rand10 */
int *rand10_arr(int *arr, int n, int mmax)
{
    int i;
    for (i = 0; i < n; i++)
        arr[i] = rand10(mmax);
    return arr;
}

/* n вещественных чисел в диапазоне от -dm до +dm.
   Обращение к другой разработанной функции: внутри цикла зовётся rand_double */
double *rand_double_arr(double *arr, int n, double dm)
{
    int i;
    for (i = 0; i < n; i++)
        arr[i] = rand_double(-dm, dm);
    return arr;
}

void z2(void)
{
    int ints[20];
    double dbls[20];
    int mmax, i;
    double dm;

    printf("\n--- Задание 2 ---\n");

    printf("Введите mmax для целых чисел: ");
    scanf("%d", &mmax);
    rand10_arr(ints, 20, mmax);
    printf("20 целых чисел от 1 до %d:\n", mmax);
    for (i = 0; i < 20; i++)
        printf("%d ", ints[i]);
    printf("\n");

    printf("Введите dm для вещественных чисел (от -dm до +dm): ");
    scanf("%lf", &dm);
    rand_double_arr(dbls, 10, dm);
    printf("10 вещественных чисел от -%.2f до %.2f:\n", dm, dm);
    for (i = 0; i < 10; i++)
        printf("%.4f ", dbls[i]);
    printf("\n");
}

/* ================= ЗАДАНИЕ 3 (5* + вариант 7) ================= */

/* Гистограмма частот по массиву счётчиков counter[K].
   lmin - начало интервала, st - ширина одной корзины (для подписей).
   Пункт 4 методички: вертикальная гистограмма, в каждой строке '*',
   число которых равно нормированному значению
   x = counter[i] / counter[nmax] * R */
void histogram(int counter[], double lmin, double st)
{
    int i, row, nmax = 0;
    double x;

    /* ищем максимальный счётчик - по нему нормируем все столбцы */
    for (i = 0; i < K; i++)
        if (counter[i] > nmax)
            nmax = counter[i];

    printf("\n--- Гистограмма частот ---\n");
    for (i = 0; i < K; i++)
        printf("корзина %2d [%7.3f..%7.3f): %4d раз\n", i + 1, lmin + i * st, lmin + (i + 1) * st, counter[i]);

    if (nmax == 0)
    {
        printf("Нет данных для гистограммы\n");
        return;
    }

    /* печать сверху вниз: '*' там, где нормированная высота столбца >= row */
    for (row = R; row >= 1; row--)
    {
        for (i = 0; i < K; i++)
        {
            x = (double)counter[i] / nmax * R;  
            if (x >= row)
                printf(" * ");
            else
                printf("   ");
        }
        printf("\n");
    }

    for (i = 0; i < K; i++)
        printf("%2d ", i + 1);
    printf("\n");
}

/* Вариант 7: упорядочивание элементов первой половины массива по возрастанию.
   Сортировка пузырьком, границы ограничены half = n/2:
   упорядочиваются только индексы 0..half-1 */
void sort_first_half(double *arr, int n)
{
    int half = n / 2;
    int i, j;
    double tmp;

    for (i = 0; i < half - 1; i++)
        for (j = 0; j < half - 1 - i; j++)
            if (arr[j] > arr[j + 1])
            {
                tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
}


void put_array(double *arr, int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("%.3f ", arr[i]);
    printf("\n");
}

/* === Единая функция задания 3 ===
   1) Пользователь задаёт произвольный интервал [amin, amax] и размер массива
   2) Массив заполняется вещественными числами интервала (функции задания 2)
   3) Вариант 7: первая половина массива упорядочивается по возрастанию
   4) Подсчёт частот по K корзинам и построение гистограммы */
void z3(void)
{
    double array[N];        /* массив случайных чисел */
    int counter[K] = {0};  
    double amin, amax, step;
    int n, i, idx;
    int half;

    /* --- 5*: произвольный интервал генерации --- */
    printf("Введите границы интервала [amin, amax]: ");
    scanf("%lf %lf", &amin, &amax);
    if (amin >= amax)
    {
        printf("Неверный интервал\n");
        return;
    }

    printf("Введите размер массива (2..%d): ", N);
    if (scanf("%d", &n) != 1 || n < 2 || n > N)
    {
        printf("Неверный размер\n");
        return;
    }

    /* --- Пункт 2 методички: генерация массива функциями из задания 2 ---
       Значения вещественные в [amin, amax], поэтому rand_double */
    printf("\nМассив до сортировки:\n");
    for (i = 0; i < n; i++)
        array[i] = rand_double(amin, amax);
    put_array(array, n);

    /* --- Вариант 7: сортировка первой половины по возрастанию --- */
    sort_first_half(array, n);
    half = n / 2;
    printf("Массив после сортировки первой половины (индексы 0..%d):\n", half - 1);
    put_array(array, n);

    /* --- Пункт 3 методички: подсчёт частот ---
       В методичке counter[array[i]]++ - вариант для целых значений 1..K.
       У нас значения вещественные в произвольном интервале, поэтому делим
       интервал на K равных корзин: idx = (array[i] - amin) / step,
       где step = (amax - amin) / K. Счётчик увеличивается по номеру корзины */
    step = (amax - amin) / K;
    for (i = 0; i < n; i++)
    {
        idx = (int)((array[i] - amin) / step);
        if (idx >= K) idx = K - 1;   /* значение amax попадает в последнюю корзину */
        counter[idx]++;
    }

    /* --- Пункт 4 методички: гистограмма по счётчикам ---
       Сортировка поменяла порядок элементов, но не их состав, поэтому
       гистограмма та же, что была бы по неотсортированному массиву */
    histogram(counter, amin, step);
}

int main()
{
    int k = 0;
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");
    srand(time(NULL));   /* рандомизация: новая последовательность каждый запуск.Вызывается один раз до первого rand() */

    while (k != 5)
    {
        printf("\n1 - Задание 1 (Угадай число)\n");
        printf("2 - Задание 1* (игра в кости)\n");
        printf("3 - Задание 2 (функции генерации чисел)\n");
        printf("4 - Задание 3 (интервал + вариант 7 + гистограмма)\n");
        printf("5 - Выход\n");
        printf("Ваш выбор: ");
        if (scanf("%d", &k) != 1)
            break;

        switch (k)
        {
            case 1: z1();      break;
            case 2: z1_dice(); break;
            case 3: z2();      break;
            case 4: z3();      break;
            case 5: printf("Выход\n"); break;
            default: printf("Нет такого пункта\n");
        }
    }
    return 0;
}
