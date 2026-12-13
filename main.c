#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>

#define MAX_N 100


int seedOnce();
int rand10(int mmax);
double rand_double(double dmin, double dmax);
int* rand10_arr(int n, int mmax);
double* rand_double_arr(int n, double dm);
double* sort_by_int_part(double* begin, double* end);


int main() {
    setlocale(LC_ALL, "Russian");


    puts("задание 1");
    int m = 1 + rand() % 10;

    int k;
	printf("Угадайте число от 1 до 10: ");
    if (scanf("%d", &k) != 1) {
        puts("Ошибка ввода");
        return 1;
	}
    if (k == m) {
        puts("Вы угадали");
    } else {
        puts("Вы не угадали");
	}

    puts("задание 1.4: Камень(0) Ножницы(1) Бумага(2)");
	const char* names[3] = { "Камень", "Ножницы", "Бумага" };

    int again = 1;
    while (again) {
        int user_choice;
        if (scanf("%d", &user_choice) != 1 || user_choice < 0 || user_choice > 2) {
            puts("Ошибка ввода");
            return 1;
        }
        int computer_choice = rand() % 3;
        printf("Вы выбрали: %s\n", names[user_choice]);
        printf("Компьютер выбрал: %s\n", names[computer_choice]);
        if (user_choice == computer_choice) {
            puts("Ничья!");
        } else if ((user_choice == 0 && computer_choice == 1) ||
                   (user_choice == 1 && computer_choice == 2) ||
                   (user_choice == 2 && computer_choice == 0)) {
            puts("Вы выиграли!");
        } else {
            puts("Компьютер выиграл!");
        }
        puts("Хотите сыграть еще раз? (1 - да, 0 - нет)");
        if (scanf("%d", &again) != 1 || (again != 0 && again != 1)) {
            puts("Ошибка ввода");
            return 1;
		}
    }

    puts("Задание 2");

    int nmax;
	printf("Введите максимальное число nmax: ");
    if (scanf("%d", &nmax) != 1 || nmax <= 0) {
        puts("Ошибка ввода");
        return 1;
    }
    printf("Введите минимальное и максимальное число в диапазоне:");
	double dmin, dmax;
    if (scanf("%lf %lf", &dmin, &dmax) != 2 || dmin >= dmax) {
        puts("Ошибка ввода");
        return 1;
	}
    
    printf("Введите число для диапазона:");
    double dm;
    if (scanf("%lf", &dm) != 1 || dm <= 0) {
        puts("Ошибка ввода");
        return 1;
	}

	printf("Случайное целое число от 1 до %d: %d\n", nmax, rand10(nmax));
	printf("Случайное вещественное число от %.2f до %.2f: %.2f\n", dmin, dmax, rand_double(dmin, dmax));
    
    int n;
    printf("Введите количество элементов массивов (n): ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        puts("Ошибка ввода");
        return 1;
    }

    printf("rand10_arr(%d, %d)\n", n, nmax);
    int* ai = rand10_arr(n, nmax);
    for (int i = 0; i < n; i++) printf("%d ", ai[i]);
    printf("\n");

    printf("rand_double_arr(%d, %.2f)\n", n, dm);
    double* ad = rand_double_arr(n, dm);
    for (int i = 0; i < n; i++) printf("%.3f ", ad[i]);
    printf("\n");

	puts("Задание 3: сортировка по целой части");
	sort_by_int_part(ad, ad + n);
	for (int i = 0; i < n; i++) printf("%.3f ", ad[i]);

    return 0;
}


int seedOnce() {
    static int seeded = 0;         
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
    return seeded;
}

int rand10(int mmax) {
	seedOnce();
	return 1 + rand() % mmax;
}

double rand_double(double dmin, double dmax) {
    seedOnce();
    return dmin + (double)rand() / ((double)RAND_MAX / (dmax - dmin));
}

int* rand10_arr(int n, int mmax) {
    static int buf[MAX_N];
    if (n > MAX_N) n = MAX_N;
    for (int i = 0; i < n; i++)
        buf[i] = rand10(mmax);
    return buf;
}

double* rand_double_arr(int n, double dm) {
    static double buf[MAX_N];
    if (n > MAX_N) n = MAX_N;
    for (int i = 0; i < n; i++)
        buf[i] = rand_double(-dm, dm);
    return buf;
}

double* sort_by_int_part(double* begin, double* end) {
    for (double* i = begin; i < end - 1; i++) {
        for (double* j = i + 1; j < end; j++) {
            if ((int)(*i) < (int)(*j)) {
                double temp = *i;
                *i = *j;
                *j = temp;
            }
        }
	}
}