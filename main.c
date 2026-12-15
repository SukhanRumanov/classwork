#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define Count 2


typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char brand[50];
    char maker[50];
    float capacity;
    int year;
    Date date;
}Truck;

double f(double x);
int write_in_file(char* filename, Truck tructs[], int size);

int main() {
    setlocale(LC_ALL, "Russian");


    puts("задание 1");
	char fname[20] = "number.txt";
    FILE* out;
    if ((out = fopen(fname, "wt")) == NULL) {
        puts("Ошибка открытия файла");
        return 1;
	}
    fprintf(out, "%d", 7);
	fclose(out);

    puts("Б");
    if ((out = fopen(fname, "a")) == NULL) {
        puts("Ошибка открытия файла");
        return 1;
    }
    fprintf(out, "%d", 83);
    fclose(out);

	puts("В");
    if ((out = fopen(fname, "a")) == NULL) {
        puts("Ошибка открытия файла");
        return 1;
    }
    fprintf(out, "\n%d", 55);
    fclose(out);

    puts("Задание 2");
    double step;
    printf("Введите шаг табуляции: ");
    scanf("%lf", &step);

	int choice;
    printf("Выберите: 1) запись в новый файл 2) дозапись в существующий :");

    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Ошибка\n");
        return 1;
	}
    
    char fname2[20] = "temp.txt";
    if (choice == 1) {
        if((out = fopen(fname2, "wt")) == NULL) {
            puts("Ошибка");
            return 1;
        }
    }
    else {
        if ((out = fopen(fname2, "a")) == NULL) {
            puts("Ошибка");
            return 1;
        }
    }


    if (step <= 0.0) {
        printf("Ошибка: шаг табуляции должен быть больше 0\n");
    }
    else {
        fprintf(out, "|--------------------------|\n");
        fprintf(out, "|      x           F(x)    |\n");
        fprintf(out, "|--------------------------|\n");
        for (double x = 0.2; x <= 2.2 + 0.0001; x += step) {
            fprintf(out, "|%10.4lf | %12.6lf |\n", x, f(x));
        }
        fprintf(out, "|--------------------------|\n");
    }

    puts("задание 3");
    puts("задание 3");
    Truck trucks[Count];
    for (int i = 0; i < Count; i++) {
        printf("Введите данные для грузовика %d:\n", i + 1);
        printf("Марка: ");
        scanf("%s", trucks[i].brand);
        printf("Производитель: ");
        scanf("%s", trucks[i].maker);
        printf("Грузоподъемность (тонн): ");
        scanf("%f", &trucks[i].capacity);
        printf("Год выпуска: ");
        scanf("%d", &trucks[i].year);
        printf("Дата регистрации: ");
        scanf("%d %d %d", &trucks[i].date.day, &trucks[i].date.month, &trucks[i].date.year);
    }

    char fname3[20] = "Tructs.txt";
    write_in_file(&fname3, trucks, Count);
    


    return 0;
}
    

double f(double x) {
    return 1.8 * pow(x, 2) - sin(10 * x);
}

int write_in_file(char* filename, Truck tructs[], int size) {
    FILE* out;

    if ((out = fopen(filename, "a")) == NULL) {
        puts("Ошибка");
        return 1;
    }

    for (int i = 0; i < size; i++) {
        fprintf(out,
            "Бренд: %20s , Изготовитель: %20s, Грузоподьемность: %lf, Год выпуска: %d, Дата регистрации: %2d.%2d.%4d\n",
            tructs[i].brand,
            tructs[i].maker,
            tructs[i].capacity,
            tructs[i].year,
            tructs[i].date.day,
            tructs[i].date.month,
            tructs[i].date.year);
    }
    fclose(out);
    return 1;
}