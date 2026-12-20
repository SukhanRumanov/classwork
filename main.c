#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

double Y(double x);
double V(double x);
int V_ok(double x);
int skip_point(double x, double x1, double x2, int type);
int print_value(double (*f)(double), int (*ok)(double), int num, double x);
int tabulate(double (*f)(double), int (*ok)(double), int num, double x1, double x2, double step, int type);
double col_x(double x1, double step, int j, int n, int cols);
int graph(double (*f)(double), int (*ok)(double), double x1, double x2, double step);
int sort_array(double (*f)(double), int (*ok)(double), int num, double x1, double x2, double step, int type);
int insertion_sort_pairs(double* x, double* y, int n, int start, int step);

int main() {
	setlocale(LC_ALL, "Russian");
	srand((unsigned int)time(NULL));

	double (*f)(double) = Y;
	int (*ok)(double) = NULL;
	int menu = 0, submenu = 0, num = 0, type = 1, res = 0, i;
	double x, x1, x2, step;

	while (menu != 3) {
		puts("\nМеню:");
		puts("1. Работа с функцией");
		puts("2. Работа с массивом");
		puts("3. Завершение работы");
		printf("Выберите раздел: ");
		while (scanf("%d", &menu) != 1) {
			while (getchar() != '\n');
			printf("Ошибка ввода, повторите: ");
		}

		if (menu == 1) {
			submenu = 0;
			while (submenu != 4) {
				puts("\nРабота с функцией:");
				puts("1. Найти значение F(x) в точке");
				puts("2. Табулировать F(x) на интервале");
				puts("3. Построить график функции");
				puts("4. Назад");
				printf("Выберите действие: ");
				while (scanf("%d", &submenu) != 1) {
					while (getchar() != '\n');
					printf("Ошибка ввода, повторите: ");
				}
				if (submenu == 4) break;

				if (submenu >= 1 && submenu <= 3) {
					printf("Выберите функцию (1 - F1, 2 - F2): ");
					while (scanf("%d", &num) != 1 || num < 1 || num > 2) {
						while (getchar() != '\n');
						printf("Ошибка ввода (нужно 1 или 2), повторите: ");
					}
					f = (num == 1) ? Y : V;
					ok = (num == 1) ? NULL : V_ok;
				}

				if (submenu == 1) {
					printf("Введите значение x: ");
					while (scanf("%lf", &x) != 1) {
						while (getchar() != '\n');
						printf("Ошибка ввода, повторите: ");
					}
					print_value(f, ok, num, x);
				}
				else if (submenu == 2 || submenu == 3) {
					printf("Введите начальное значение x1: ");
					while (scanf("%lf", &x1) != 1) {
						while (getchar() != '\n');
						printf("Ошибка ввода, повторите: ");
					}
					printf("Введите конечное значение x2 (не меньше x1): ");
					while (scanf("%lf", &x2) != 1 || x2 < x1) {
						while (getchar() != '\n');
						printf("Ошибка ввода (x2 не меньше x1), повторите: ");
					}
					printf("Введите шаг (больше 0): ");
					while (scanf("%lf", &step) != 1 || step <= 0) {
						while (getchar() != '\n');
						printf("Ошибка ввода (шаг больше 0), повторите: ");
					}

					if (submenu == 2) {
						puts("Выберите тип интервала:");
						puts("1 - отрезок [x1, x2]");
						puts("2 - интервал (x1, x2)");
						puts("3 - полуинтервал [x1, x2)");
						puts("4 - полуинтервал (x1, x2]");
						printf("Тип: ");
						while (scanf("%d", &type) != 1 || type < 1 || type > 4) {
							while (getchar() != '\n');
							printf("Ошибка ввода (нужно от 1 до 4), повторите: ");
						}
						res = tabulate(f, ok, num, x1, x2, step, type);
						if (res == 0) puts("Функция не определена ни в одной точке интервала.");
					}
					else {
						res = graph(f, ok, x1, x2, step);
						if (res == 0) puts("Функция не определена ни в одной точке интервала.");
						if (res == 2) puts("Точек больше, чем столбцов: показаны точки, равномерно взятые по всему диапазону.");
					}
				}
				else {
					puts("Неверный пункт меню. Попробуйте снова.");
				}
			}
		}
		else if (menu == 2) {
			submenu = 0;
			while (submenu != 5) {
				puts("\nРабота с массивом:");
				puts("1. Значение F(X) для заданного набора x");
				puts("2. Значение F(X) от xmin с шагом dx");
				puts("3. Значение F(X) от произвольного значения");
				puts("4. Сортировка вставками (чётные и нечётные позиции)");
				puts("5. Назад");
				printf("Выберите действие: ");
				while (scanf("%d", &submenu) != 1) {
					while (getchar() != '\n');
					printf("Ошибка ввода, повторите: ");
				}
				if (submenu == 5) break;

				if (submenu >= 1 && submenu <= 4) {
					printf("Выберите функцию (1 - F1, 2 - F2): ");
					while (scanf("%d", &num) != 1 || num < 1 || num > 2) {
						while (getchar() != '\n');
						printf("Ошибка ввода (нужно 1 или 2), повторите: ");
					}
					f = (num == 1) ? Y : V;
					ok = (num == 1) ? NULL : V_ok;
				}

				if (submenu == 1) {
					int k;
					printf("Введите количество точек: ");
					while (scanf("%d", &k) != 1) {
						while (getchar() != '\n');
						printf("Ошибка ввода, повторите: ");
					}
					for (i = 0; i < k; i++) {
						printf("Введите x[%d]: ", i + 1);
						while (scanf("%lf", &x) != 1) {
							while (getchar() != '\n');
							printf("Ошибка ввода, повторите: ");
						}
						print_value(f, ok, num, x);
					}
				}
				else if (submenu == 2) {
					printf("Введите начальное значение x: ");
					while (scanf("%lf", &x1) != 1) {
						while (getchar() != '\n');
						printf("Ошибка ввода, повторите: ");
					}
					printf("Введите шаг dx (больше 0): ");
					while (scanf("%lf", &step) != 1 || step <= 0) {
						while (getchar() != '\n');
						printf("Ошибка ввода (шаг больше 0), повторите: ");
					}
					for (i = 0; i < 10; i++) print_value(f, ok, num, x1 + i * step);
				}
				else if (submenu == 3) {
					double xmin, xmax;
					int N;
					printf("Введите xmin: ");
					while (scanf("%lf", &xmin) != 1) {
						while (getchar() != '\n');
						printf("Ошибка ввода, повторите: ");
					}
					printf("Введите xmax (больше xmin): ");
					while (scanf("%lf", &xmax) != 1 || xmax <= xmin) {
						while (getchar() != '\n');
						printf("Ошибка ввода (xmax больше xmin), повторите: ");
					}
					printf("Введите N: ");
					while (scanf("%d", &N) != 1) {
						while (getchar() != '\n');
						printf("Ошибка ввода, повторите: ");
					}
					for (i = 0; i < N; i++) {
						x = ((rand() + 1.0) / ((double)RAND_MAX + 2.0)) * (xmax - xmin) + xmin;
						print_value(f, ok, num, x);
					}
				}
				else if (submenu == 4) {
					printf("Введите начальное значение x1: ");
					while (scanf("%lf", &x1) != 1) {
						while (getchar() != '\n');
						printf("Ошибка ввода, повторите: ");
					}
					printf("Введите конечное значение x2 (не меньше x1): ");
					while (scanf("%lf", &x2) != 1 || x2 < x1) {
						while (getchar() != '\n');
						printf("Ошибка ввода (x2 не меньше x1), повторите: ");
					}
					printf("Введите шаг (больше 0): ");
					while (scanf("%lf", &step) != 1 || step <= 0) {
						while (getchar() != '\n');
						printf("Ошибка ввода (шаг больше 0), повторите: ");
					}
					puts("Выберите тип интервала:");
					puts("1 - отрезок [x1, x2]");
					puts("2 - интервал (x1, x2)");
					puts("3 - полуинтервал [x1, x2)");
					puts("4 - полуинтервал (x1, x2]");
					printf("Тип: ");
					while (scanf("%d", &type) != 1 || type < 1 || type > 4) {
						while (getchar() != '\n');
						printf("Ошибка ввода (нужно от 1 до 4), повторите: ");
					}
					res = sort_array(f, ok, num, x1, x2, step, type);
					if (res == 0) puts("Функция не определена ни в одной точке интервала (массив пуст).");
				}
				else {
					puts("Неверный пункт меню. Попробуйте снова.");
				}
			}
		}
		else if (menu == 3) {
			puts("Выход из программы.");
		}
		else {
			puts("Неверный пункт меню. Попробуйте снова.");
		}
	}
	return 0;
}

double Y(double x) {
	return atan(x) / (1 + pow(sin(x), 2));
}

double V(double x) {
	if (x > 0 && x <= 5) return sin(pow(x, 3)) - sqrt(log(fabs(sin(x))));
	if (x > 5 && x < 10) return 0.75 * exp(x);
	return 3 * pow(sin(x), 3) + cos(x);
}

int V_ok(double x) {
	if (x > 0 && x <= 5) {
		double s = fabs(sin(x));
		return s > 0 && log(s) >= 0;
	}
	return 1;
}

int skip_point(double x, double x1, double x2, int type) {
	int is_left = fabs(x - x1) < 1e-9;
	int is_right = fabs(x - x2) < 1e-9;
	return (type == 2 && (is_left || is_right)) || (type == 3 && is_right) || (type == 4 && is_left);
}

int print_value(double (*f)(double), int (*ok)(double), int num, double x) {
	if (!(ok == NULL || ok(x))) {
		printf("F%d(%lf) не определена (не входит в ОДЗ).\n", num, x);
		return 0;
	}
	printf("F%d(%lf) = %lf\n", num, x, f(x));
	return 1;
}

int tabulate(double (*f)(double), int (*ok)(double), int num, double x1, double x2, double step, int type) {
	int n = (int)floor((x2 - x1) / step + 1e-9);
	int defined = 0;

	printf("Табулирование F%d(x) на %s%.4lf, %.4lf%s\n", num,
		(type == 1 || type == 3) ? "[" : "(", x1, x2,
		(type == 1 || type == 4) ? "]" : ")");
	puts("+------------+----------------+");
	puts("|      x     |      F(x)      |");
	puts("+------------+----------------+");
	for (int i = 0; i <= n; i++) {
		double x = x1 + i * step;
		if (x > x2 + 1e-9) break;
		if (skip_point(x, x1, x2, type)) continue;
		if (ok == NULL || ok(x)) {
			printf("| %10.4lf | %14.6lf |\n", x, f(x));
			defined++;
		}
		else {
			printf("| %10.4lf | не определена  |\n", x);
		}
	}
	puts("+------------+----------------+");
	return defined;
}

double col_x(double x1, double step, int j, int n, int cols) {
	return x1 + ((cols > 1) ? j * (n - 1) / (cols - 1) : 0) * step;
}

int graph(double (*f)(double), int (*ok)(double), double x1, double x2, double step) {
	int n = (int)floor((x2 - x1) / step + 1e-9) + 1;
	int cols = (n < 60) ? n : 60;
	double ymin = 0, ymax = 0, dy, y;
	int found = 0, i, j;

	for (j = 0; j < cols; j++) {
		double x = col_x(x1, step, j, n, cols);
		if (!(ok == NULL || ok(x))) continue;
		y = f(x);
		if (!found || y < ymin) ymin = y;
		if (!found || y > ymax) ymax = y;
		found = 1;
	}
	if (!found) return 0;

	if (ymax - ymin < 0.000001) ymax = ymin + 1;
	dy = (ymax - ymin) / (19);
	for (i = 0; i < 20; i++) {
		printf("%9.3lf |", ymax - i * dy);
		for (j = 0; j < cols; j++) {
			double x = col_x(x1, step, j, n, cols);
			putchar(((ok == NULL || ok(x)) && (int)((ymax - f(x)) / dy + 0.5) == i) ? '*' : ' ');
		}
		putchar('\n');
	}
	printf("          +");
	for (j = 0; j < cols; j++) putchar('-');
	printf("\n           x от %.3lf до %.3lf\n", x1, col_x(x1, step, cols - 1, n, cols));
	return (n > 60) ? 2 : 1;
}

int sort_array(double (*f)(double), int (*ok)(double), int num, double x1, double x2, double step, int type) {
	int n = (int)floor((x2 - x1) / step + 1e-9);
	double* x_arr = (double*)malloc((n + 1) * sizeof(double));
	double* y_arr = (double*)malloc((n + 1) * sizeof(double));
	int count = 0, i;

	if (x_arr == NULL || y_arr == NULL) {
		free(x_arr);
		free(y_arr);
		return 0;
	}
	for (i = 0; i <= n; i++) {
		double x = x1 + i * step;
		if (x > x2 + 1e-9) break;
		if (skip_point(x, x1, x2, type) || !(ok == NULL || ok(x))) continue;
		x_arr[count] = x;
		y_arr[count] = f(x);
		count++;
	}

	if (count > 0) {
		printf("\nИсходный массив значений F%d(x):\n", num);
		for (i = 0; i < count; i++) printf("%2d: x = %8.4lf, y = %10.6lf\n", i, x_arr[i], y_arr[i]);

		insertion_sort_pairs(x_arr, y_arr, count, 0, 2);
		insertion_sort_pairs(x_arr, y_arr, count, 1, 2);

		printf("\nОтсортированный массив (по возрастанию Y):\n");
		for (i = 0; i < count; i++) printf("%2d: x = %8.4lf, y = %10.6lf\n", i, x_arr[i], y_arr[i]);
	}
	free(x_arr);
	free(y_arr);
	return count;
}

int insertion_sort_pairs(double* x, double* y, int n, int start, int step) {
	for (int i = start + step; i < n; i += step) {
		double key_y = y[i];
		double key_x = x[i];
		int j = i - step;
		while (j >= start && y[j] > key_y) {
			y[j + step] = y[j];
			x[j + step] = x[j];
			j -= step;
		}
		y[j + step] = key_y;
		x[j + step] = key_x;
	}
	return 0;
}