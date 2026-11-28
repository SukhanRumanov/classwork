#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>


#define N 100

double* full_elements(double* ptr_array, int n); 
int put_elements(double* ptr_array, int n); 
double* calc_elements(double* ptr_array, int n);
float Zero_to_negative(float a);
double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);
int find_last_pozitive_index(double* ptr_array, int n);
double find_last_pozitive_element(double* ptr_array, int n);
int find_last_negative_index(double* ptr_array, int n);

int main()
{
	setlocale(LC_ALL, "Russian");
	puts("Задание 1");

	double array[N];
	int size;

	printf("Введите размер массива > ");
	if (scanf("%d", &size) != 1 || size <= 0 || size > N) {
		puts("Ошибка: введен некорректный размер массива.");
		return 1;
	}
	

	full_elements(array, size);
	put_elements(array, size);
	puts("Преобразованный массив(отрицательные элементы обнулены): ");
	calc_elements(array, size);
	put_elements(array, size);

	puts("Задание 2");

	int begin, end;
	printf("Введите начало диапазона: ");
	scanf("%d", &begin);
	printf("Введите конец диапазона: ");
	scanf("%d", &end);

	if (begin < 0 || end > size || begin >= end) {
		puts("Ошибка: введен некорректный диапазон.");
		return 1;
	}

	double sum = sum_elements(array, begin, end);
	printf("Сумма элементов в диапазоне: %lf\n", sum);

	double element;
	printf("Введите элемент для поиска: ");
	scanf("%lf", &element);
	int index = find_element(array, size, element);
	printf("Индекс элемента %lf: %d\n", element, index);

	puts("Задание 3");
	int last_positive_index = find_last_pozitive_index(array, size);
	if (last_positive_index != -1) {
		printf("Индекс последнего положительного элемента: %d\n", last_positive_index);
		double last_positive_element = find_last_pozitive_element(array, size);
		printf("Последний положительный элемент: %lf\n", last_positive_element);
	}
	else {
		puts("Положительных элементов нет.");
	}

	puts("Задание 4");

	double array2[N];
	full_elements(array2, size);
	put_elements(array2, size);

	int last_negative_index = find_last_negative_index(array2, size);
	if (last_negative_index != -1) {
		printf("Индекс последнего отрицательного элемента: %d\n", last_negative_index);
	}
	else {
		puts("Отрицательных элементов нет.");
	}

	return 0;
}

double* full_elements(double* ptr_array, int n)
{
	srand(time(NULL));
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
	for (int i = 0; i < n0; i++)
	{
		ptr_array[i] = Zero_to_negative(ptr_array[i]);
	}
	return ptr_array;
}

float Zero_to_negative(float a) {
	if (a < 0)
		return 0;
	else
		return a;
}

double sum_elements(double* ptr_array, int begin, int end) {
	int sum = 0;
	for (int i = begin; i < end; i++)
	{
		sum = sum + ptr_array[i];
	}
}

int find_element(double* ptr_array, int n, double element) {
	for (int i = 0; i < n; i++){
		if (ptr_array[i] == element)
			return i;
	}
	return -1;
}

int find_last_pozitive_index(double* ptr_array, int n){
	for (int i = n - 1; i >= 0; i--){
		if (ptr_array[i] > 0)
			return i;
	}
	return -1;
}

double find_last_pozitive_element(double* ptr_array, int n){
	for (int i = n - 1; i >= 0; i--) {
		if (ptr_array[i] > 0)
			return ptr_array[i];
	}
	return -1;
}

int find_last_negative_index(double* ptr_array, int n) {
	for (int i = n - 1; i >= 0; i--){
		if (ptr_array[i] < 0)
			return i;
	}
	return -1;
}



	