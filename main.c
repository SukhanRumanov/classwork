#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define PARAM_B 1.0       // параметр b в Y(x)
#define MAX_POINTS 60     // максимум столбцов графика (умещается в консоль 80 символов)
#define GRAPH_HEIGHT 20
#define MAX_G 1000        // максимум точек сетки (размер массивов)
#define EPS 1e-9          // допуск при сравнении границ и подсчёте узлов сетки

// Функции Y и V: 1 и *res = значение, если x входит в ОДЗ; 0, если не входит
int Y(double x, double* res);
int V(double x, double* res);
int skip_point(double x, double x1, double x2, int type);
int validate_range(double x1, double x2, double step);
int build_points(int (*f)(double, double*), double x1, double x2, double step, int type,
	int keep_undef, double* x_arr, double* y_arr, int* def_arr, int* count);
int insertion_sort_pairs(double* x, double* y, int n, int start, int step);

int main() {
	setlocale(LC_ALL, "Russian");
	srand((unsigned int)time(NULL)); // иначе rand() повторяется от запуска к запуску

	int (*f)(double, double*) = Y;  // выбранная функция
	const char* range_err[] = {
		"",
		"Ошибка: шаг должен быть положительным.",
		"Ошибка: x1 должно быть не больше x2.",
		"Ошибка: слишком много точек (максимум 1000)."
	};
	double x_arr[MAX_G], y_arr[MAX_G];
	int def_arr[MAX_G];
	int menu = 0, submenu = 0, num = 0, type = 1, count = 0, defined = 0, e = 0;
	double x = 0, y = 0, x1 = 0, x2 = 0, step = 0;
	int i, j;

	while (menu != 3) {
		puts("\nМеню:");
		puts("1. Работа с функцией");
		puts("2. Работа с массивом");
		puts("3. Завершение работы");
		while (printf("Выберите раздел: "), scanf("%d", &menu) != 1) {
			puts("Ошибка ввода");
			while (getchar() != '\n');
		}

		if (menu == 1) {
			submenu = 0;
			while (submenu != 4) {
				puts("\nРабота с функцией:");
				puts("1. Найти значение F(x) в точке");
				puts("2. Табулировать F(x) на интервале");
				puts("3. Построить график функции");
				puts("4. Назад");
				while (printf("Выберите действие: "), scanf("%d", &submenu) != 1) {
					puts("Ошибка ввода");
					while (getchar() != '\n');
				}
				if (submenu == 4) break;

				if (submenu >= 1 && submenu <= 3) {
					while (printf("Выберите функцию (1 - F1, 2 - F2): "), scanf("%d", &num) != 1 || num < 1 || num > 2) {
						puts("Ошибка ввода (нужно 1 или 2)");
						while (getchar() != '\n');
					}
					f = (num == 1) ? Y : V;
				}

				if (submenu == 1) {
					while (printf("Введите значение x: "), scanf("%lf", &x) != 1) {
						puts("Ошибка ввода");
						while (getchar() != '\n');
					}
					if (f(x, &y)) printf("F%d(%lf) = %lf\n", num, x, y);
					else puts("Ошибка: недопустимое значение x (не входит в ОДЗ).");
				}
				else if (submenu == 2 || submenu == 3) {
					while (printf("Введите начальное значение x1: "), scanf("%lf", &x1) != 1) {
						puts("Ошибка ввода");
						while (getchar() != '\n');
					}
					while (printf("Введите конечное значение x2: "), scanf("%lf", &x2) != 1) {
						puts("Ошибка ввода");
						while (getchar() != '\n');
					}
					while (printf("Введите шаг: "), scanf("%lf", &step) != 1) {
						puts("Ошибка ввода");
						while (getchar() != '\n');
					}
					type = 1; // для графика всегда отрезок [x1, x2]
					if (submenu == 2) {
						puts("Выберите тип интервала:");
						puts("1 - отрезок [x1, x2]");
						puts("2 - интервал (x1, x2)");
						puts("3 - полуинтервал [x1, x2)");
						puts("4 - полуинтервал (x1, x2]");
						while (printf("Тип: "), scanf("%d", &type) != 1 || type < 1 || type > 4) {
							puts("Ошибка ввода (нужно от 1 до 4)");
							while (getchar() != '\n');
						}
					}

					e = validate_range(x1, x2, step);
					if (e) { puts(range_err[e]); continue; }
					defined = build_points(f, x1, x2, step, type, 1, x_arr, y_arr, def_arr, &count);

					if (submenu == 2) {
						printf("Табулирование F%d(x) на %s%.4lf, %.4lf%s\n", num,
							(type == 1 || type == 3) ? "[" : "(", x1, x2,
							(type == 1 || type == 4) ? "]" : ")");
						puts("+------------+----------------+");
						puts("|      x     |      F(x)      |");
						puts("+------------+----------------+");
						for (i = 0; i < count; i++) {
							if (def_arr[i]) printf("| %10.4lf | %14.6lf |\n", x_arr[i], y_arr[i]);
							else printf("| %10.4lf | не определена  |\n", x_arr[i]);
						}
						puts("+------------+----------------+");
						if (defined == 0) puts("Функция не определена ни в одной точке интервала.");
					}
					else {
						// столбцы графика равномерно распределяются по всей сетке
						int cols = (count < MAX_POINTS) ? count : MAX_POINTS;
						int col_idx[MAX_POINTS];
						double ymin = 0, ymax = 0, dy;
						int found = 0;

						for (j = 0; j < cols; j++) {
							col_idx[j] = (cols > 1) ? j * (count - 1) / (cols - 1) : 0;
							if (!def_arr[col_idx[j]]) continue;
							y = y_arr[col_idx[j]];
							if (!found || y < ymin) ymin = y;
							if (!found || y > ymax) ymax = y;
							found = 1;
						}

						if (!found) {
							puts("Функция не определена ни в одной точке интервала.");
						}
						else {
							if (ymax - ymin < 0.000001) ymax = ymin + 1; // вырожденный диапазон, dy = 0
							dy = (ymax - ymin) / (GRAPH_HEIGHT - 1);
							for (i = 0; i < GRAPH_HEIGHT; i++) {
								printf("%9.3lf |", ymax - i * dy);
								for (j = 0; j < cols; j++) {
									// +0.5 — округление к ближайшей строке
									putchar((def_arr[col_idx[j]] &&
										(int)((ymax - y_arr[col_idx[j]]) / dy + 0.5) == i) ? '*' : ' ');
								}
								putchar('\n');
							}
							printf("          +");
							for (j = 0; j < cols; j++) putchar('-');
							printf("\n           x от %.3lf до %.3lf\n", x_arr[0], x_arr[count - 1]);
							if (count > MAX_POINTS) {
								printf("Точек %d, показано %d (равномерно по всему диапазону).\n", count, cols);
							}
						}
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
				while (printf("Выберите действие: "), scanf("%d", &submenu) != 1) {
					puts("Ошибка ввода");
					while (getchar() != '\n');
				}
				if (submenu == 5) break;

				if (submenu >= 1 && submenu <= 4) {
					while (printf("Выберите функцию (1 - F1, 2 - F2): "), scanf("%d", &num) != 1 || num < 1 || num > 2) {
						puts("Ошибка ввода (нужно 1 или 2)");
						while (getchar() != '\n');
					}
					f = (num == 1) ? Y : V;
				}

				if (submenu == 1) {
					int k;
					while (printf("Введите количество точек: "), scanf("%d", &k) != 1 || k < 1 || k > MAX_POINTS) {
						printf("Ошибка ввода (нужно от 1 до %d)\n", MAX_POINTS);
						while (getchar() != '\n');
					}
					for (i = 0; i < k; i++) {
						while (printf("Введите x[%d]: ", i + 1), scanf("%lf", &x) != 1) {
							puts("Ошибка ввода");
							while (getchar() != '\n');
						}
						if (f(x, &y)) printf("F%d(%lf) = %lf\n", num, x, y);
						else printf("F%d(%lf) не определена (не входит в ОДЗ).\n", num, x);
					}
				}
				else if (submenu == 2) {
					while (printf("Введите начальное значение x: "), scanf("%lf", &x1) != 1) {
						puts("Ошибка ввода");
						while (getchar() != '\n');
					}
					while (printf("Введите шаг dx: "), scanf("%lf", &step) != 1 || !(step > 0)) {
						puts("Ошибка ввода (шаг должен быть числом больше 0)");
						while (getchar() != '\n');
					}
					for (i = 0; i < 10; i++) {
						x = x1 + i * step;
						if (f(x, &y)) printf("F%d(%lf) = %lf\n", num, x, y);
						else printf("F%d(%lf) не определена (не входит в ОДЗ).\n", num, x);
					}
				}
				else if (submenu == 3) {
					double xmin, xmax;
					int N;
					while (printf("Введите xmin: "), scanf("%lf", &xmin) != 1) {
						puts("Ошибка ввода");
						while (getchar() != '\n');
					}
					while (printf("Введите xmax: "), scanf("%lf", &xmax) != 1 || !(xmin < xmax)) {
						puts("Ошибка ввода (xmax должно быть числом больше xmin)");
						while (getchar() != '\n');
					}
					while (printf("Введите N: "), scanf("%d", &N) != 1 || N < 1) {
						puts("Ошибка ввода (N должно быть целым числом не меньше 1)");
						while (getchar() != '\n');
					}
					for (i = 0; i < N; i++) {
						// (rand()+1)/(RAND_MAX+2) — строго (0,1), без деления на 0 и без «прилипания» к краям
						x = ((rand() + 1.0) / ((double)RAND_MAX + 2.0)) * (xmax - xmin) + xmin;
						if (f(x, &y)) printf("F%d(%lf) = %lf\n", num, x, y);
						else printf("F%d(%lf) не определена (не входит в ОДЗ).\n", num, x);
					}
				}
				else if (submenu == 4) {
					while (printf("Введите начальное значение x1: "), scanf("%lf", &x1) != 1) {
						puts("Ошибка ввода");
						while (getchar() != '\n');
					}
					while (printf("Введите конечное значение x2: "), scanf("%lf", &x2) != 1) {
						puts("Ошибка ввода");
						while (getchar() != '\n');
					}
					while (printf("Введите шаг табулирования: "), scanf("%lf", &step) != 1) {
						puts("Ошибка ввода");
						while (getchar() != '\n');
					}
					puts("Выберите тип интервала:");
					puts("1 - отрезок [x1, x2]");
					puts("2 - интервал (x1, x2)");
					puts("3 - полуинтервал [x1, x2)");
					puts("4 - полуинтервал (x1, x2]");
					while (printf("Тип: "), scanf("%d", &type) != 1 || type < 1 || type > 4) {
						puts("Ошибка ввода (нужно от 1 до 4)");
						while (getchar() != '\n');
					}

					e = validate_range(x1, x2, step);
					if (e) { puts(range_err[e]); continue; }
					defined = build_points(f, x1, x2, step, type, 0, x_arr, y_arr, def_arr, &count);
					if (defined == 0) {
						puts("Функция не определена ни в одной точке интервала (массив пуст).");
						continue;
					}

					printf("\nИсходный массив значений F%d(x):\n", num);
					for (i = 0; i < count; i++) printf("%2d: x = %8.4lf, y = %10.6lf\n", i, x_arr[i], y_arr[i]);

					insertion_sort_pairs(x_arr, y_arr, count, 0, 2); // чётные позиции
					insertion_sort_pairs(x_arr, y_arr, count, 1, 2); // нечётные позиции

					printf("\nОтсортированный массив (по возрастанию Y):\n");
					for (i = 0; i < count; i++) printf("%2d: x = %8.4lf, y = %10.6lf\n", i, x_arr[i], y_arr[i]);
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

// Y(x) = atan(b*x) / (1 + sin^2(x)); знаменатель >= 1, ОДЗ — вся ось
int Y(double x, double* res) {
	*res = atan(PARAM_B * x) / (1 + pow(sin(x), 2));
	return 1;
}

/*
 * V(x):
 *   0 < x <= 5 : sin(x^3) - sqrt(ln|sin x|); ОДЗ: ln|sin x| >= 0, т.е. |sin x| = 1
 *   5 < x < 10 : 0.75 * e^x
 *   иначе      : 3*sin^3(x) + cos(x)
 */
int V(double x, double* res) {
	if (x > 0 && x <= 5) {
		double s = fabs(sin(x));
		if (s <= 0 || log(s) < 0) return 0;
		*res = sin(pow(x, 3)) - sqrt(log(s));
	}
	else if (x > 5 && x < 10) {
		*res = 0.75 * exp(x);
	}
	else {
		*res = 3 * pow(sin(x), 3) + cos(x);
	}
	return 1;
}

// 1 — точку нужно пропустить из-за типа интервала (1 [], 2 (), 3 [), 4 (])
int skip_point(double x, double x1, double x2, int type) {
	int is_left = fabs(x - x1) < EPS;
	int is_right = fabs(x - x2) < EPS;
	return (type == 2 && (is_left || is_right)) || (type == 3 && is_right) || (type == 4 && is_left);
}

// 0 — параметры верны; 1 — шаг <= 0; 2 — x1 > x2; 3 — точек больше MAX_G
int validate_range(double x1, double x2, double step) {
	if (!(step > 0)) return 1;
	if (!(x1 <= x2)) return 2;
	if (!(floor((x2 - x1) / step + EPS) + 1 <= MAX_G)) return 3;
	return 0;
}

/*
 * Общая сетка точек для таблицы, графика и сортировки.
 * keep_undef = 1 — точки вне ОДЗ тоже попадают в массивы (def_arr[i] = 0), 0 — они отбрасываются.
 * В *count — число записанных точек. Возвращает число точек, где функция определена.
 */
int build_points(int (*f)(double, double*), double x1, double x2, double step, int type,
	int keep_undef, double* x_arr, double* y_arr, int* def_arr, int* count) {
	int n = (int)floor((x2 - x1) / step + EPS);
	int defined = 0;
	*count = 0;
	for (int i = 0; i <= n; i++) {
		double x = x1 + i * step;
		if (x > x2 + EPS) break;
		if (skip_point(x, x1, x2, type)) continue;

		int ok = f(x, &y_arr[*count]);
		if (!ok && !keep_undef) continue;
		x_arr[*count] = x;
		def_arr[*count] = ok;
		defined += ok;
		(*count)++;
	}
	return defined;
}

// Сортировка вставками по y внутри подпоследовательности с шагом step (start = 0 или 1).
// x переносится вместе с y, чтобы пара (x, y) не рассогласовалась.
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