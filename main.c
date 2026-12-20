#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

double* full_random(double* ptr_array, int n);
int put_elements(double* ptr_array, int n); 
void sort_bubble(double* ptrarr, int n);
void sort_kokteil(double* ptrarr, int n);
void sort_select(double* ptrarr, int n);
void sort_insert(double* ptrarr, int n);
double* full_partially_sorted(double* ptr_array, int n);
double* full_nearly_sorted(double* ptr_array, int n);
double* full_reverse_sorted(double* ptr_array, int n);


int main() {
	setlocale(LC_ALL, "Russian");
	srand((unsigned int)time(NULL));
	puts("Задание 1 и 2");
	int mode;
	puts("Введите номер задания(1 или 2):");
	if (scanf("%d", &mode) != 1) {
		puts("Ошибка ввода");
		return 1;
	}

	if (mode == 1) {
		puts("Задание 1");
		int n;
		puts("Введите количество элементов массива:");
		if (scanf("%d", &n) != 1 || n <= 0) {
			puts("Ошибка ввода");
			return 1;
		}
		double* arr = (double*)malloc(n * sizeof(double));
		if (!arr) {
			puts("Ошибка выделения памяти");
			return 1;
		}
		full_random(arr, n);
		puts("Пузрырьковая сортировка:");
		sort_bubble(arr, n);
		put_elements(arr, n);

		puts("Сортировка коктейль:");
        full_random(arr, n);
		sort_kokteil(arr, n);
		put_elements(arr, n);

		puts("Сортировка выбором:");
        full_random(arr, n);
		sort_select(arr, n);
		put_elements(arr, n);

		puts("Сортировка вставками:");
        full_random(arr, n);
		sort_insert(arr, n);
		put_elements(arr, n);

		free(arr);
	}

    else if (mode == 2) {
        puts("Задание 2");
        int n;
        puts("Введите количество элементов массива:");
        if (scanf("%d", &n) != 1 || n <= 0) {
            puts("Ошибка ввода");
            return 1;
        }

        double* arr = (double*)malloc(n * sizeof(double));
        if (!arr) {
            puts("Ошибка выделения памяти");
            return 1;
        }

        clock_t t;
        double elapsed;

        puts("\n=== Случайный массив ===");

        puts("Сортировка пузырьком:");
        full_random(arr, n);
        t = clock();
        sort_bubble(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка коктейльная:");
        full_random(arr, n);
        t = clock();
        sort_kokteil(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка выбором:");
        full_random(arr, n);
        t = clock();
        sort_select(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка вставкой:");
        full_random(arr, n);
        t = clock();
        sort_insert(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("\n=== Частично отсортированный массив (75%) ===");

        puts("Сортировка пузырьком:");
        full_partially_sorted(arr, n);
        t = clock();
        sort_bubble(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка коктейльная:");
        full_partially_sorted(arr, n);
        t = clock();
        sort_kokteil(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка выбором:");
        full_partially_sorted(arr, n);
        t = clock();
        sort_select(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка вставкой:");
        full_partially_sorted(arr, n);
        t = clock();
        sort_insert(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("\n=== Обратно отсортированный массив ===");

        puts("Сортировка пузырьком:");
        full_reverse_sorted(arr, n);
        t = clock();
        sort_bubble(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка коктейльная:");
        full_reverse_sorted(arr, n);
        t = clock();
        sort_kokteil(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка выбором:");
        full_reverse_sorted(arr, n);
        t = clock();
        sort_select(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка вставкой:");
        full_reverse_sorted(arr, n);
        t = clock();
        sort_insert(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("\n=== Почти отсортированный массив (смещение ≤ 5) ===");

        puts("Сортировка пузырьком:");
        full_nearly_sorted(arr, n);
        t = clock();
        sort_bubble(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка коктейльная:");
        full_nearly_sorted(arr, n);
        t = clock();
        sort_kokteil(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка выбором:");
        full_nearly_sorted(arr, n);
        t = clock();
        sort_select(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        puts("Сортировка вставкой:");
        full_nearly_sorted(arr, n);
        t = clock();
        sort_insert(arr, n);
        elapsed = (double)(clock() - t) / CLOCKS_PER_SEC;
        printf("Время: %lf секунд\n", elapsed);

        free(arr);
        return 0;
    }

    return 0;
	
}


double* full_random(double* ptr_array, int n)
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

void sort_bubble(double* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1; j++)
        {
            if (ptrarr[j] > ptrarr[j + 1])
            {
                double temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
            }
        }
    }
}

void sort_kokteil(double* ptrarr, int n) {
    int ILeft = 1;
    int IRight = n - 1;
    while (ILeft <= IRight)
    {
        for (int j = ILeft; j <= IRight; j++)
        {
            if (ptrarr[j - 1] > ptrarr[j])
            {
                double temp = ptrarr[j - 1];
                ptrarr[j - 1] = ptrarr[j];
                ptrarr[j] = temp;
            }
        }
        IRight--;
        for (int j = IRight; j >= ILeft; j--)
        {
            if (ptrarr[j - 1] > ptrarr[j])
            {
                double temp = ptrarr[j - 1];
                ptrarr[j - 1] = ptrarr[j];
                ptrarr[j] = temp;
            }
        }
        ILeft++;
    }
}

void sort_select(double* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int imax = i;
        for (int j = i + 1; j < n; j++) {
            if (ptrarr[j] > ptrarr[imax]) {
                imax = j;
            }
        }
        if (imax != i) {
            double temp = ptrarr[i];
            ptrarr[i] = ptrarr[imax];
            ptrarr[imax] = temp;
        }
    }
}

void sort_insert(double* ptrarr, int n) {
    for (int i = 1; i < n; i++) {
        double temp = ptrarr[i];
        int j = i;
        while (j > 0 && ptrarr[j - 1] > temp) {
            ptrarr[j] = ptrarr[j - 1];
            j--;
        }
        ptrarr[j] = temp;
    }
}


static void shuffle(double* arr, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        double temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}


double* full_partially_sorted(double* ptr_array, int n)
{
    full_random(ptr_array, n);
    for (int i = 1; i < n; i++) {
        double temp = ptr_array[i];
        int j = i;
        while (j > 0 && ptr_array[j - 1] > temp) {
            ptr_array[j] = ptr_array[j - 1];
            j--;
        }
        ptr_array[j] = temp;
    }

    int count = n / 4;
    if (count < 1) count = 1;

    for (int k = 0; k < count; k++) {
        int i = rand() % n;
        int j = rand() % n;
        double temp = ptr_array[i];
        ptr_array[i] = ptr_array[j];
        ptr_array[j] = temp;
    }
    return ptr_array;
}

double* full_reverse_sorted(double* ptr_array, int n)
{
    full_random(ptr_array, n);
    for (int i = 1; i < n; i++) {
        double temp = ptr_array[i];
        int j = i;
        while (j > 0 && ptr_array[j - 1] > temp) {
            ptr_array[j] = ptr_array[j - 1];
            j--;
        }
        ptr_array[j] = temp;
    }
    for (int i = 0; i < n / 2; i++) {
        double temp = ptr_array[i];
        ptr_array[i] = ptr_array[n - 1 - i];
        ptr_array[n - 1 - i] = temp;
    }
    return ptr_array;
}

double* full_nearly_sorted(double* ptr_array, int n)
{
    full_random(ptr_array, n);
	sort_bubble(ptr_array, n);

    for (int i = 0; i < n; i++) {
        int offset = rand() % 11 - 5;
        int j = i + offset;
        if (j >= 0 && j < n) {
            double temp = ptr_array[i];
            ptr_array[i] = ptr_array[j];
            ptr_array[j] = temp;
        }
    }
    return ptr_array;
}