#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

double* full_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);
double Zero_to_negative(double a);
double* frandom(double* arr, int size);
int delete_k(double* ptr_arr, int size, int k);
int* insert(int* ptr_arr, int* size, int index, int num);
double* merge(double* a, int na, double* b, int nb, double* c, int nc);

int main(void) {
    setlocale(LC_ALL, "Russian");

    puts("задание 1");
    double* ptr_array;
    int size;
    printf("Введите размер массива: ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        puts("Ошибка: неверный размер массива.");
        return 1;
    }
    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }
    full_elements(ptr_array, size);
    puts("Исходный массив:");
    put_elements(ptr_array, size);
    double* res = calc_elements(ptr_array, size);
    if (res == NULL) {
        puts("error");
        free(ptr_array);
        return -1;
    }
    puts("После преобразований:");
    put_elements(res, size);
    free(ptr_array);
    free(res);

    puts("Задание 2");

    double* arr = (double*)malloc(size * sizeof(double));
    if (arr == NULL) {
        puts("error");
        return -1;
    }
    srand((unsigned)time(NULL));
    frandom(arr, size);
    puts("Исходный массив:");
    put_elements(arr, size);

    int imax = 0;
    int imin = 0;
    for (int i = 1; i < size; i++) {
        if (arr[i] > arr[imax]) imax = i;
        if (arr[i] < arr[imin]) imin = i;
    }

    int n = size;
    if (imax == imin) {
        n = delete_k(arr, n, imax);
    }
    else if (imax > imin) {
        n = delete_k(arr, n, imax);
        n = delete_k(arr, n, imin);
    }
    else {
        n = delete_k(arr, n, imin);
        n = delete_k(arr, n, imax);
    }

    puts("После удаления:");
    put_elements(arr, n);
    free(arr);

	puts("Задание 2.2");
    int size2 = size;
    int* arr2 = (int*)malloc(size2 * sizeof(int));
    if (arr2 == NULL) {
        puts("error");
        return -1;
    }
    for (int i = 0; i < size2; i++) {
        arr2[i] = rand() % 200 - 100;
    }

    puts("Исходный массив 2.2:");
    for (int i = 0; i < size2; i++) printf("array[%d] = %d\n", i, arr2[i]);

    int imin1 = 0;
    for (int i = 1; i < size2; i++) {
        if (arr2[i] < arr2[imin1]) imin1 = i;
    }

    arr2 = insert(arr2, &size2, imin1 + 1, -999);
    if (arr2 == NULL) { puts("error"); return -1; }
    arr2 = insert(arr2, &size2, imin1, -999);
    if (arr2 == NULL) { puts("error"); return -1; }

    puts("После вставки -999 до и после минимального:");
    for (int i = 0; i < size2; i++) printf("array[%d] = %d\n", i, arr2[i]);

    free(arr2);
    puts("Задание 3");
    int na = 10 + rand() % 41;
    int nb = 10 + rand() % 41;
    int nc = 10 + rand() % 41;

    double* a = (double*)malloc(na * sizeof(double));
    double* b = (double*)malloc(nb * sizeof(double));
    double* c = (double*)malloc(nc * sizeof(double));
    if (a == NULL || b == NULL || c == NULL) {
        puts("error");
        free(a);
        free(b);
        free(c);
        return -1;
    }
    frandom(a, na);
    frandom(b, nb);
    frandom(c, nc);

    double* d = merge(a, na, b, nb, c, nc);
    if (d == NULL) {
        puts("error");
        free(a);
        free(b);
        free(c);
        return -1;
    }

    int nd = (na - na / 4) + (nb - nb / 4) + (nc - nc / 4);
	puts("Массив a:");
	put_elements(a, na);
    puts("Массив b:");
    put_elements(b, nb);
    puts("Массив c:");
    put_elements(c, nc);
    puts("Массив d:");
    put_elements(d, nd);

    free(a);
    free(b);
    free(c);
    free(d);

    return 0;
}

double* full_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++)
    {
        ptr_array[i] = (rand() % 200 - 100);
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("array[%d] = %lf\n", i, ptr_array[i]);
    }
    puts("\n");
    return 0;
}

double* calc_elements(double* ptr_array, int n0)
{
    double* res;
    res = (double*)malloc(n0 * sizeof(double));
    if (res == NULL) {
        puts("error");
        return NULL;
    }
    for (int i = 0; i < n0; i++)
    {
        res[i] = Zero_to_negative(ptr_array[i]);
    }
    return res;
}

double Zero_to_negative(double a) {
    if (a < 0)
        return 0;
    else
        return a;
}

double* frandom(double* arr, int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = (double)rand() / RAND_MAX * 2.0 - 1.0;
    }
    return arr;
}

int delete_k(double* ptr_arr, int size, int k) {
    int n = size - 1;
    for (int i = k; i < (size - 1); i++) ptr_arr[i] = ptr_arr[i + 1];
    return n;
}

int* insert(int* ptr_arr, int* size, int index, int num) {
    int size_n = (*size);
    if (ptr_arr == NULL) return NULL;
    int* ptr_arr_n = (int*)realloc(ptr_arr, (size_n + 1) * sizeof(int));
    if (ptr_arr_n == NULL) return ptr_arr;
    ptr_arr = ptr_arr_n;
    for (int i = size_n; i > index; i--)
        ptr_arr[i] = ptr_arr[i - 1];
    ptr_arr[index] = num;
    *size = size_n + 1;
    return ptr_arr;
}

double* merge(double* a, int na, double* b, int nb, double* c, int nc) {
    int ka = na - na / 4;
    int kb = nb - nb / 4;
    int kc = nc - nc / 4;
    int nd = ka + kb + kc;

    double* d = (double*)malloc(nd * sizeof(double));
    if (d == NULL) return NULL;

    int k = 0;
    for (int i = 0; i < na; i++)
        if ((i + 1) % 4 != 0) d[k++] = a[i];

    for (int i = 0; i < nb; i++)
        if ((i + 1) % 4 != 0) d[k++] = b[i];

    for (int i = 0; i < nc; i++)
        if ((i + 1) % 4 != 0) d[k++] = c[i];

    return d;
}