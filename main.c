#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define PARAM_B 1.0
#define GRAPH_WIDTH 60
#define MAX_POINTS 60
#define GRAPH_HEIGHT 20
#define MAX_G 1000
#define INPUT_FILE "input.txt"
#define OUTPUT_FILE "output.txt"

typedef double (*Function)(double);

double Y(double x);
double V(double x);
int check_range(double x1, double x2, double step);
int clear_input();
int tabulate(Function f, double x1, double x2, double step, int type, double* x_arr, double* y_arr, int* def_arr, int* count);
int graphic(Function f, double x1, double x2, double step, double* y_values, int* def, int* count, double* ymin, double* ymax);
int find_max(Function f, double x1, double x2, double step, int type, double* max_value);
int find_x_by_y(Function f, double x1, double x2, double step, int type, double target_y, double epsilon, double* res_x, double* res_y, int* count);
int insertion_sort_pairs(double* x, double* y, int n, int start, int step);

int main() {
	setlocale(LC_ALL, "Russian");
	int menu = 0;
	srand((unsigned int)time(NULL));

	double x_arr[MAX_G];
	double y_arr[MAX_G];
	int def_arr[MAX_G];

	while (1) {
		puts("\nМеню:");
		puts("1. Найти значение F1(x) в точке");
		puts("2. Найти значение F2(x) в точке");
		puts("3. Табулировать F1(x) на интервале");
		puts("4. Табулировать F2(x) на интервале");
		puts("5. Построить график функции");
		puts("6. значение F(X)  для заданного набора x");
		puts("7. значение F(X) от xmin с шагом dx");
		puts("8. значение F(X) от произвольного значения");
		puts("9. Считать значения x из файла и вычислить F(X)");
		puts("10. Табулировать F(X) из файла");
		puts("11. Найти максимальное значение F(X) на интервале");
		puts("12. Найти x по заданному значению F(X)");
		puts("13. Сортировка вставками(четные и нечетные позиции)");
		puts("14. Завершение работы");
		printf("Выберите пункт меню: ");

		if (scanf("%d", &menu) != 1) {
			puts("Ошибка ввода");
			if (!clear_input()) break;
			continue;
		}

		if (menu == 1 || menu == 2) {
			double x;
			int num = (menu == 1) ? 1 : 2;
			Function f = (num == 1) ? Y : V;
			printf("Введите значение x: ");
			if (scanf("%lf", &x) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			double y = f(x);
			if (!isnan(y)) {
				printf("F%d(%lf) = %lf\n", num, x, y);
			}
			else {
				puts("Ошибка: недопустимое значение x (не входит в ОДЗ).");
			}
		}
		else if (menu == 3 || menu == 4) {
			double x1, x2, step;
			int type;
			int num = (menu == 3) ? 1 : 2;
			Function f = (num == 1) ? Y : V;
			printf("Введите начальное значение x1: ");
			if (scanf("%lf", &x1) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите конечное значение x2: ");
			if (scanf("%lf", &x2) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите шаг табулирования: ");
			if (scanf("%lf", &step) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}

			puts("Выберите тип интервала:");
			puts("1 - отрезок [x1, x2]");
			puts("2 - интервал (x1, x2)");
			puts("3 - полуинтервал [x1, x2)");
			puts("4 - полуинтервал (x1, x2]");
			printf("Тип: ");
			if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
				puts("Ошибка: неверный тип интервала.");
				if (!clear_input()) break;
				continue;
			}

			int err = check_range(x1, x2, step);
			if (err) {
				if (err == 1) puts("Ошибка: шаг должен быть положительным.");
				else if (err == 2) puts("Ошибка: x1 должно быть не больше x2.");
				else puts("Ошибка: слишком много точек (максимум 1000).");
				continue;
			}

			int count;
			int flag = tabulate(f, x1, x2, step, type, x_arr, y_arr, def_arr, &count);

			printf("Табулирование F%d(x) на ", num);
			switch (type) {
			case 1: printf("[%.4lf, %.4lf]\n", x1, x2); break;
			case 2: printf("(%.4lf, %.4lf)\n", x1, x2); break;
			case 3: printf("[%.4lf, %.4lf)\n", x1, x2); break;
			case 4: printf("(%.4lf, %.4lf]\n", x1, x2); break;
			}
			printf("+------------+----------------+\n");
			printf("|      x     |      F(x)      |\n");
			printf("+------------+----------------+\n");
			for (int i = 0; i < count; i++) {
				if (def_arr[i]) {
					printf("| %10.4lf | %14.6lf |\n", x_arr[i], y_arr[i]);
				}
				else {
					printf("| %10.4lf | не определена   |\n", x_arr[i]);
				}
			}
			printf("+------------+----------------+\n");
			if (!flag) {
				puts("Функция не определена ни в одной точке интервала.");
			}
		}
		else if (menu == 5) {
			int num;
			double x1, x2, step;
			printf("Выберите функцию для графика (1 - F1, 2 - F2): ");
			if (scanf("%d", &num) != 1 || (num != 1 && num != 2)) {
				puts("Ошибка: недопустимый номер функции.");
				if (!clear_input()) break;
				continue;
			}
			Function f = (num == 1) ? Y : V;
			printf("Введите начальное значение x1: ");
			if (scanf("%lf", &x1) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите конечное значение x2: ");
			if (scanf("%lf", &x2) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите шаг: ");
			if (scanf("%lf", &step) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}

			int err = check_range(x1, x2, step);
			if (err) {
				if (err == 1) puts("Ошибка: шаг должен быть положительным.");
				else if (err == 2) puts("Ошибка: x1 должно быть не больше x2.");
				else puts("Ошибка: слишком много точек (максимум 1000).");
				continue;
			}

			int count;
			double ymin, ymax;
			int n = graphic(f, x1, x2, step, y_arr, def_arr, &count, &ymin, &ymax);
			if (n == 0) {
				puts("Функция не определена ни в одной точке интервала.");
				continue;
			}

			if (ymax - ymin < 0.000001) ymax = ymin + 1;
			double dy = (ymax - ymin) / (GRAPH_HEIGHT - 1);
			double yrow = ymax;

			for (int i = 0; i < GRAPH_HEIGHT; i++) {
				printf("%9.3lf |", yrow);
				for (int j = 0; j < count; j++) {
					if (!def_arr[j]) {
						printf(" ");
						continue;
					}
					int row = (int)((ymax - y_arr[j]) / dy + 0.5);
					if (row == i) printf("*");
					else printf(" ");
				}
				printf("\n");
				yrow = yrow - dy;
			}
			printf("          +");
			for (int j = 0; j < count; j++) printf("-");
			printf("\n");
			printf("           x от %.3lf до %.3lf\n", x1, x1 + (count - 1) * step);

			if (n == 2) {
				puts("График построен с ограничением по количеству точек.");
			}
		}
		else if (menu == 6) {
			int num;
			printf("Выберите функцию (1 - F1, 2 - F2): ");
			if (scanf("%d", &num) != 1 || (num != 1 && num != 2)) {
				puts("Ошибка: недопустимый номер функции.");
				if (!clear_input()) break;
				continue;
			}
			Function f = (num == 1) ? Y : V;
			printf("Введите количество точек: ");
			int k;
			if (scanf("%d", &k) != 1 || k <= 0 || k > MAX_POINTS) {
				puts("Ошибка: недопустимое количество точек.");
				if (!clear_input()) break;
				continue;
			}
			for (int i = 0; i < k; i++) {
				double x;
				printf("Введите x[%d]: ", i + 1);
				if (scanf("%lf", &x) != 1) {
					puts("Ошибка ввода");
					if (!clear_input()) break;
					continue;
				}
				double y = f(x);
				if (!isnan(y)) {
					printf("F%d(%lf) = %lf\n", num, x, y);
				}
				else {
					printf("F%d(%lf) не определена (не входит в ОДЗ).\n", num, x);
				}
			}
		}
		else if (menu == 7) {
			int num;
			double x1, step;
			printf("Выберите функцию (1 - F1, 2 - F2): ");
			if (scanf("%d", &num) != 1 || (num != 1 && num != 2)) {
				puts("Ошибка: недопустимый номер функции.");
				if (!clear_input()) break;
				continue;
			}
			Function f = (num == 1) ? Y : V;
			printf("Введите начальное значение x: ");
			if (scanf("%lf", &x1) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите шаг dx: ");
			if (scanf("%lf", &step) != 1 || step <= 0) {
				puts("Ошибка: шаг должен быть положительным.");
				if (!clear_input()) break;
				continue;
			}
			for (int i = 0; i < 10; i++) {
				double x = x1 + i * step;
				double y = f(x);
				if (!isnan(y)) {
					printf("F%d(%lf) = %lf\n", num, x, y);
				}
				else {
					printf("F%d(%lf) не определена (не входит в ОДЗ).\n", num, x);
				}
			}
		}
		else if (menu == 8) {
			int num;
			double xmin, xmax;
			int N;
			printf("Выберите функцию (1 - F1, 2 - F2): ");
			if (scanf("%d", &num) != 1 || (num != 1 && num != 2)) {
				puts("Ошибка: недопустимый номер функции.");
				if (!clear_input()) break;
				continue;
			}
			Function f = (num == 1) ? Y : V;
			printf("Введите xmin: ");
			if (scanf("%lf", &xmin) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите xmax: ");
			if (scanf("%lf", &xmax) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите N: ");
			if (scanf("%d", &N) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}

			if (xmin >= xmax || N < 0) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}

			for (int i = 0; i < N; i++) {
				double x = ((rand() + 1.0) / ((double)RAND_MAX + 2.0)) * (xmax - xmin) + xmin;
				double y = f(x);
				if (!isnan(y)) {
					printf("F%d(%lf) = %lf\n", num, x, y);
				}
				else {
					printf("F%d(%lf) не определена (не входит в ОДЗ).\n", num, x);
				}
			}
		}
		else if (menu == 9) {
			int num;
			printf("Выберите функцию для табулирования (1 - F1, 2 - F2): ");
			if (scanf("%d", &num) != 1 || (num != 1 && num != 2)) {
				puts("Ошибка: недопустимый номер функции.");
				if (!clear_input()) break;
				continue;
			}
			Function f = (num == 1) ? Y : V;

			double x;
			FILE* file = fopen(INPUT_FILE, "r");
			if (!file) {
				printf("Ошибка: не удалось открыть файл %s для чтения.\n", INPUT_FILE);
				continue;
			}
			int is_ok = (fscanf(file, "%lf", &x) == 1);
			fclose(file);
			if (!is_ok) {
				puts("Ошибка: не удалось прочитать значение x из файла.");
				continue;
			}

			printf("Прочитанное значение x: %lf\n", x);

			double y = f(x);
			if (!isnan(y)) {
				printf("F%d(%lf) = %lf\n", num, x, y);
			}
			else {
				printf("F%d(%lf) не определена (не входит в ОДЗ).\n", num, x);
			}
		}
		else if (menu == 10) {
			int num1;
			printf("Выберите функцию для табулирования (1 - F1, 2 - F2): ");
			if (scanf("%d", &num1) != 1 || (num1 != 1 && num1 != 2)) {
				puts("Ошибка: недопустимый номер функции.");
				if (!clear_input()) break;
				continue;
			}
			Function f = (num1 == 1) ? Y : V;
			double x1, x2, step;
			int type;
			printf("Введите начальное значение x1: ");
			if (scanf("%lf", &x1) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите конечное значение x2: ");
			if (scanf("%lf", &x2) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите шаг табулирования: ");
			if (scanf("%lf", &step) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}

			puts("Выберите тип интервала:");
			puts("1 - отрезок [x1, x2]");
			puts("2 - интервал (x1, x2)");
			puts("3 - полуинтервал [x1, x2)");
			puts("4 - полуинтервал (x1, x2]");
			printf("Тип: ");
			if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
				puts("Ошибка: неверный тип интервала.");
				if (!clear_input()) break;
				continue;
			}

			int err = check_range(x1, x2, step);
			if (err) {
				if (err == 1) puts("Ошибка: шаг должен быть положительным.");
				else if (err == 2) puts("Ошибка: x1 должно быть не больше x2.");
				else puts("Ошибка: слишком много точек (максимум 1000).");
				continue;
			}

			int count;
			int flag = tabulate(f, x1, x2, step, type, x_arr, y_arr, def_arr, &count);

			FILE* file = fopen(OUTPUT_FILE, "w");
			if (!file) {
				printf("Ошибка: не удалось открыть файл %s для записи.\n", OUTPUT_FILE);
				continue;
			}
			printf("Табулирование F%d(x) на ", num1);
			switch (type) {
			case 1: printf("[%.4lf, %.4lf]\n", x1, x2); break;
			case 2: printf("(%.4lf, %.4lf)\n", x1, x2); break;
			case 3: printf("[%.4lf, %.4lf)\n", x1, x2); break;
			case 4: printf("(%.4lf, %.4lf]\n", x1, x2); break;
			}
			fprintf(file, "+------------+----------------+\n");
			fprintf(file, "|      x     |      F(x)      |\n");
			fprintf(file, "+------------+----------------+\n");
			for (int i = 0; i < count; i++) {
				if (def_arr[i]) {
					fprintf(file, "| %10.4lf | %14.6lf |\n", x_arr[i], y_arr[i]);
				}
				else {
					fprintf(file, "| %10.4lf | %-14s |\n", x_arr[i], "undefined");
				}
			}
			fprintf(file, "+------------+----------------+\n");
			fclose(file);
			if (!flag) {
				puts("Функция не определена ни в одной точке интервала.");
			}
		}
		else if (menu == 11) {
			int num2;
			printf("Выберите функцию для поиска максимального значения (1 - F1, 2 - F2): ");
			if (scanf("%d", &num2) != 1 || (num2 != 1 && num2 != 2)) {
				puts("Ошибка: недопустимый номер функции.");
				if (!clear_input()) break;
				continue;
			}
			Function f = (num2 == 1) ? Y : V;
			double x1, x2, step;
			int type;
			printf("Введите начальное значение x1: ");
			if (scanf("%lf", &x1) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите конечное значение x2: ");
			if (scanf("%lf", &x2) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите шаг табулирования: ");
			if (scanf("%lf", &step) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			puts("Выберите тип интервала:");
			puts("1 - отрезок [x1, x2]");
			puts("2 - интервал (x1, x2)");
			puts("3 - полуинтервал [x1, x2)");
			puts("4 - полуинтервал (x1, x2]");
			printf("Тип: ");
			if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
				puts("Ошибка: неверный тип интервала.");
				if (!clear_input()) break;
				continue;
			}
			int err = check_range(x1, x2, step);
			if (err) {
				if (err == 1) puts("Ошибка: шаг должен быть положительным.");
				else if (err == 2) puts("Ошибка: x1 должно быть не больше x2.");
				else puts("Ошибка: слишком много точек (максимум 1000).");
				continue;
			}
			double max_value;
			if (find_max(f, x1, x2, step, type, &max_value)) {
				printf("Максимальное значение F%d(x) на интервале: %lf\n", num2, max_value);
			}
			else {
				puts("Функция не определена ни в одной точке интервала.");
			}
		}
		else if (menu == 12) {
			int num3;
			printf("Выберите функцию для поиска x по значению F(X) (1 - F1, 2 - F2): ");
			if (scanf("%d", &num3) != 1 || (num3 != 1 && num3 != 2)) {
				puts("Ошибка: недопустимый номер функции.");
				if (!clear_input()) break;
				continue;
			}
			Function f = (num3 == 1) ? Y : V;
			double x1, x2, step, target_y, epsilon;
			int type;
			printf("Введите начальное значение x1: ");
			if (scanf("%lf", &x1) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите конечное значение x2: ");
			if (scanf("%lf", &x2) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите шаг табулирования: ");
			if (scanf("%lf", &step) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			int err = check_range(x1, x2, step);
			if (err) {
				if (err == 1) puts("Ошибка: шаг должен быть положительным.");
				else if (err == 2) puts("Ошибка: x1 должно быть не больше x2.");
				else puts("Ошибка: слишком много точек (максимум 1000).");
				continue;
			}
			puts("Выберите тип интервала:");
			puts("1 - отрезок [x1, x2]");
			puts("2 - интервал (x1, x2)");
			puts("3 - полуинтервал [x1, x2)");
			puts("4 - полуинтервал (x1, x2]");
			printf("Тип: ");
			if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
				puts("Ошибка: неверный тип интервала.");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите целевое значение F(X): ");
			if (scanf("%lf", &target_y) != 1) {
				puts("Ошибка ввода");
				if (!clear_input()) break;
				continue;
			}
			printf("Введите допустимую погрешность epsilon: ");
			if (scanf("%lf", &epsilon) != 1 || epsilon <= 0) {
				puts("Ошибка: погрешность должна быть положительной.");
				if (!clear_input()) break;
				continue;
			}

			int count;
			int found = find_x_by_y(f, x1, x2, step, type, target_y, epsilon, x_arr, y_arr, &count);
			printf("Поиск x, при которых F%d(x) = %lf (точность %lf):\n", num3, target_y, epsilon);
			if (!found) {
				printf("Решение не найдено (на интервале нет x, при которых F%d(x) = %lf с точностью %lf).\n", num3, target_y, epsilon);
			}
			for (int i = 0; i < count; i++) {
				printf("Найдено: x = %lf, F(x) = %lf\n", x_arr[i], y_arr[i]);
			}
		}
		else if (menu == 13) {
			int num;
			double x1, x2, step;
			int type;

			printf("Выберите функцию (1 - F1, 2 - F2): ");
			if (scanf("%d", &num) != 1 || (num != 1 && num != 2)) {
				puts("Ошибка: недопустимый номер функции.");
				if (!clear_input()) break;
				continue;
			}
			Function f = (num == 1) ? Y : V;

			printf("Введите начальное значение x1: ");
			if (scanf("%lf", &x1) != 1) { puts("Ошибка ввода"); if (!clear_input()) break; continue; }

			printf("Введите конечное значение x2: ");
			if (scanf("%lf", &x2) != 1) { puts("Ошибка ввода"); if (!clear_input()) break; continue; }

			printf("Введите шаг табулирования: ");
			if (scanf("%lf", &step) != 1) { puts("Ошибка ввода"); if (!clear_input()) break; continue; }

			puts("Выберите тип интервала:");
			puts("1 - отрезок [x1, x2]");
			puts("2 - интервал (x1, x2)");
			puts("3 - полуинтервал [x1, x2)");
			puts("4 - полуинтервал (x1, x2]");
			printf("Тип: ");
			if (scanf("%d", &type) != 1 || type < 1 || type > 4) {
				puts("Ошибка: неверный тип интервала.");
				if (!clear_input()) break;
				continue;
			}

			int err = check_range(x1, x2, step);
			if (err) {
				if (err == 1) puts("Ошибка: шаг должен быть положительным.");
				else if (err == 2) puts("Ошибка: x1 должно быть не больше x2.");
				else puts("Ошибка: слишком много точек (максимум 1000).");
				continue;
			}

			int total;
			tabulate(f, x1, x2, step, type, x_arr, y_arr, def_arr, &total);

			// оставляем только точки, где функция определена
			int count = 0;
			for (int i = 0; i < total; i++) {
				if (def_arr[i]) {
					x_arr[count] = x_arr[i];
					y_arr[count] = y_arr[i];
					count++;
				}
			}

			if (count == 0) {
				puts("Функция не определена ни в одной точке интервала (массив пуст).");
				continue;
			}

			printf("\nИсходный массив значений F%d(x):\n", num);
			for (int i = 0; i < count; i++) {
				printf("%2d: x = %8.4lf, y = %10.6lf\n", i, x_arr[i], y_arr[i]);
			}

			insertion_sort_pairs(x_arr, y_arr, count, 0, 2);
			insertion_sort_pairs(x_arr, y_arr, count, 1, 2);

			printf("\nОтсортированный массив (по возрастанию Y):\n");
			for (int i = 0; i < count; i++) {
				printf("%2d: x = %8.4lf, y = %10.6lf\n", i, x_arr[i], y_arr[i]);
			}

		}
		else if (menu == 14) {
			puts("Выход из программы.");
			break;
		}
		else {
			puts("Неверный пункт меню. Попробуйте снова.");
		}
	}
	return 0;
}

// 0 - всё хорошо, 1 - шаг <= 0, 2 - x1 > x2, 3 - слишком много точек
int check_range(double x1, double x2, double step) {
	if (step <= 0) {
		return 1;
	}
	if (x1 > x2) {
		return 2;
	}
	double c = floor((x2 - x1) / step + 1e-9) + 1;
	if (!(c <= MAX_G)) {
		return 3;
	}
	return 0;
}

int clear_input() {
	int c;
	while ((c = getchar()) != '\n' && c != EOF);
	return c != EOF;
}

double Y(double x) {
	return atan(PARAM_B * x) / (1 + pow(sin(x), 2));
}

// вне ОДЗ возвращает NAN
double V(double x) {
	if (x <= 0) {
		return NAN;
	}
	if (x <= 5) {
		double arg = fabs(sin(x));
		if (arg <= 0 || log(arg) < 0) {
			return NAN;
		}
		return sin(pow(x, 3)) - sqrt(log(arg));
	}
	if (x < 10) {
		return 0.75 * exp(x);
	}
	return 3 * pow(sin(x), 3) + cos(x);
}

// заполняет массивы, в *count - число точек; возвращает 1, если есть определённые точки, иначе 0
int tabulate(Function f, double x1, double x2, double step, int type, double* x_arr, double* y_arr, int* def_arr, int* count) {
	int flag = 0;
	*count = 0;

	int n = (int)floor((x2 - x1) / step + 1e-9);
	double EPS = 1e-9;

	for (int i = 0; i <= n; i++) {
		double x = x1 + i * step;

		if (x > x2 + EPS) break;

		int is_left_bound = fabs(x - x1) < EPS;
		int is_right_bound = fabs(x - x2) < EPS;

		if (type == 2 && (is_left_bound || is_right_bound)) continue;   // (x1, x2)
		if (type == 3 && is_right_bound) continue;                      // [x1, x2)
		if (type == 4 && is_left_bound) continue;                       // (x1, x2]

		double y = f(x);
		x_arr[*count] = x;
		def_arr[*count] = !isnan(y);
		y_arr[*count] = def_arr[*count] ? y : 0;
		if (def_arr[*count]) flag = 1;
		(*count)++;
	}
	return flag;
}

// 0 - не определена нигде, 1 - успех, 2 - успех, но точки обрезаны до MAX_POINTS
int graphic(Function f, double x1, double x2, double step, double* y_values, int* def, int* count, double* ymin, double* ymax) {
	int found = 0;
	double x;
	*ymin = 0;
	*ymax = 0;

	int n = (int)floor((x2 - x1) / step + 1e-9);
	*count = n + 1;
	if (*count > MAX_POINTS) *count = MAX_POINTS;
	for (int i = 0; i < *count; i++) {
		x = x1 + i * step;
		double y = f(x);
		def[i] = !isnan(y);
		if (!def[i]) continue;
		y_values[i] = y;
		if (!found || y < *ymin) *ymin = y;
		if (!found || y > *ymax) *ymax = y;
		found = 1;
	}

	if (found == 0) {
		return 0;
	}
	return (n + 1 > MAX_POINTS) ? 2 : 1;
}

int find_max(Function f, double x1, double x2, double step, int type, double* max_value) {
	int found = 0;
	int n = (int)floor((x2 - x1) / step + pow(10, -9));
	for (int i = 0; i <= n; i++) {
		double x = x1 + i * step;
		if (x > x2 + 1e-9) break;
		int is_left = fabs(x - x1) < 1e-9;
		int is_right = fabs(x - x2) < 1e-9;
		if (type == 2 && (is_left || is_right)) continue;
		if (type == 3 && is_right)             continue;
		if (type == 4 && is_left)              continue;
		double fx = f(x);
		if (!isnan(fx)) {
			if (!found || fx > *max_value) {
				*max_value = fx;
				found = 1;
			}
		}
	}
	return found;
}

// найденные пары кладёт в res_x/res_y, в *count - их число; возвращает 1, если нашлась хотя бы одна
int find_x_by_y(Function f, double x1, double x2, double step, int type, double target_y, double epsilon, double* res_x, double* res_y, int* count) {
	int found = 0;
	*count = 0;
	const double EPS = 1e-9;
	int n = (int)floor((x2 - x1) / step + EPS);

	for (int i = 0; i <= n; i++) {
		double x = x1 + i * step;
		if (x > x2 + EPS) break;

		int is_left = fabs(x - x1) < EPS;
		int is_right = fabs(x - x2) < EPS;

		if (type == 2 && (is_left || is_right)) continue;
		if (type == 3 && is_right)             continue;
		if (type == 4 && is_left)              continue;

		double fx = f(x);
		if (!isnan(fx) && fabs(fx - target_y) <= epsilon) {
			res_x[*count] = x;
			res_y[*count] = fx;
			(*count)++;
			found = 1;
		}
	}
	return found;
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
	return 1;
}