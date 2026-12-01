#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>


#define N 100
#define R 7


double fillCell(int n, int i, int j);
int randomValue(void);
void transpose(int src[R][R], int dst[R][R]);
int countPairsRow(int arr[R][R]);
int countPairsBoth(int arr[R][R]);
int countPairsCol(int arr[R][R]);
double avgsalary(double salary[18][12], int month);



int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));
    puts("задание 1");

    double arr[N][N];
    printf("Введите количество строк: ");
    int rows;
    if (scanf("%d", &rows) != 1 || rows <= 0 || rows > N) {
        printf("Ошибка: введите положительное число не больше %d.\n", N);
        return 1;
    }
    printf("\nВведите количество столбцов: ");
    int cols;
    if (scanf("%d", &cols) != 1 || cols <= 0 || cols > N) {
        printf("Ошибка: введите положительное число не больше %d.\n", N);
        return 1;
    }

    int n;
    printf("\nВведите номер задания (1-6): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 6) {
        printf("Ошибка: номер задания должен быть 1..6.\n");
        return 1;
    }

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            arr[i][j] = fillCell(n, i, j);

    printf("\nМассив:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (n == 3)
                printf("%10g ", arr[i][j]);
            else if (n == 5)
                printf("%10.3f ", arr[i][j]);
            else
                printf("%10.0f ", arr[i][j]);
        }
        printf("\n");
    }

    puts("\nзадание 1.3");
    int n1;
    printf("Введите номер задания (1-6): ");
    if (scanf("%d", &n1) != 1 || n1 < 1 || n1 > 6) {
        printf("Ошибка: номер задания должен быть 1..6.\n");
        return 1;
    }

    switch (n1)
    {
    case 1:
        printf("Правый верхний угол: [%d][%d] = ", 0, cols - 1);
        if (n == 3 || n == 5) printf("%.3f\n", arr[0][cols - 1]);
        else                  printf("%.0f\n", arr[0][cols - 1]);
        break;

    case 2:
        printf("Левый нижний угол: [%d][%d] = ", rows - 1, 0);
        if (n == 3 || n == 5) printf("%.3f\n", arr[rows - 1][0]);
        else                  printf("%.0f\n", arr[rows - 1][0]);
        break;

    case 3:
        printf("Правый нижний угол: [%d][%d] = ", rows - 1, cols - 1);
        if (n == 3 || n == 5) printf("%.3f\n", arr[rows - 1][cols - 1]);
        else                  printf("%.0f\n", arr[rows - 1][cols - 1]);
        break;

    case 4:
        printf("Левый верхний угол: [%d][%d] = ", 0, 0);
        if (n == 3 || n == 5) printf("%.3f\n", arr[0][0]);
        else                  printf("%.0f\n", arr[0][0]);
        break;

    case 5:
    {
        if (rows < 2) {
            printf("Ошибка: для второй строки нужно rows >= 2.\n");
            break;
        }
        int j_rand = rand() % cols;
        printf("Вторая строка: [%d][%d] = ", 1, j_rand);
        if (n == 3 || n == 5) printf("%.3f\n", arr[1][j_rand]);
        else                  printf("%.0f\n", arr[1][j_rand]);
        break;
    }

    case 6:
    {
        if (cols < 2) {
            printf("Ошибка: для предпоследнего столбца нужно cols >= 2.\n");
            break;
        }
        int i_rand = rand() % rows;
        printf("Предпоследний столбец: [%d][%d] = ", i_rand, cols - 2);
        if (n == 3 || n == 5) printf("%.3f\n", arr[i_rand][cols - 2]);
        else                  printf("%.0f\n", arr[i_rand][cols - 2]);
        break;
    }

    default:
        printf("Неизвестное задание.\n");
        break;
    }

    int row;
	printf("\nВведите номер строки для поиска минимума (0-%d): ", rows - 1);
    if (scanf("%d", &row) != 1 || row < 0 || row >= rows) {
        printf("Ошибка: номер строки должен быть в диапазоне 0..%d.\n", rows - 1);
        return 1;
	}
    
	double minVal = arr[row][0];
    for (int j = 1; j < cols; j++) {
        if (arr[row][j] < minVal) {
            minVal = arr[row][j];
        }
	}
	printf("Минимальное значение в строке %lf: ", minVal);

    int colm;
	printf("\nВведите номер столбца для поиска максимума (0-%d): ", cols - 1);
	double maxVal;
    if (scanf("%d", &colm) != 1 || colm < 0 || colm >= cols) {
        printf("Ошибка: номер столбца должен быть в диапазоне 0..%d.\n", cols - 1);
        return 1;
    }

	maxVal = arr[0][colm];
    for (int i = 1; i < rows; i++) {
        if (arr[i][colm] > maxVal) {
            maxVal = arr[i][colm];
		}
    }
    printf("Максимальное значение в столбце %lf: ", maxVal);

    double target;
	printf("\nВведите число для поиска в массиве на диагонале: ");
    int found = 0;
	if (scanf("%lf", &target) != 1) {
        printf("Ошибка: введите корректное число.\n");
        return 1;
	}

    for (int i = 0; i < rows && i < cols; i++) {
        if (arr[i][i] == target) {
            printf("Число %lf найдено на диагонали в позиции [%d][%d].\n", target, i, i);
            found = 1;
            break;
        }
	}

    if (!found) {
        printf("Число %lf не найдено на диагонали.\n", target);
	}

    puts("\nЗадание 2");

    int arr2[R][R];
    for (int i = 0; i < R; i++)
        for (int j = 0; j < R; j++)
            arr2[i][j] = randomValue();

    printf("\nИсходный массив:\n");
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < R; j++)
            printf("%5d", arr2[i][j]);
        printf("\n");
    }

    int transposed[R][R];
    transpose(arr2, transposed);

    printf("\nТранспонированный массив:\n");
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < R; j++)
            printf("%5d", transposed[i][j]);
        printf("\n");
    }


    puts("\nЗадание 2.2");

    int sum1 = 0;
    for (int i = 0; i < R; i++)
        if (arr2[i][1] > 10)
            sum1 += arr2[i][1];
    printf("1) Сумма элементов 2-го столбца, больших 10: %d\n", sum1);

    int sum2 = 0;
    for (int j = 0; j < R; j++)
        if (arr2[2][j] <= 25)
            sum2 += arr2[2][j];
    printf("2) Сумма элементов 3-й строки, не превышающих 25: %d\n", sum2);

    int cnt3 = 0;
    for (int j = 0; j < R; j++)
        if (arr2[0][j] != 0)
            cnt3++;
    printf("3) Количество ненулевых элементов 1-й строки: %d\n", cnt3);

    int cnt4 = 0;
    for (int i = 0; i < R; i++)
        if (arr2[i][1] < -5)
            cnt4++;
    printf("4) Количество элементов 2-го столбца, меньших -5: %d\n", cnt4);

    int sum5 = 0, cnt5 = 0;
    for (int i = 0; i < R; i++) {
        if (arr2[i][2] % 2 == 0) {
            sum5 += arr2[i][2];
            cnt5++;
        }
    }
    if (cnt5 > 0)
        printf("5) Среднее арифметическое чётных элементов 3-го столбца: %.3f\n",
            (double)sum5 / cnt5);
    else
        printf("5) В 3-м столбце нет чётных элементов.\n");

    int sum6 = 0, cnt6 = 0;
    for (int j = 0; j < R; j++) {
        if (arr2[3][j] % 3 == 0) {
            sum6 += arr2[3][j];
            cnt6++;
        }
    }
    if (cnt6 > 0)
        printf("6) Среднее арифметическое элементов 4-й строки, кратных 3: %.3f\n",
            (double)sum6 / cnt6);
    else
        printf("6) В 4-й строке нет элементов, кратных 3.\n");

    int sumR = 0;
    for (int j = 0; j < R; j++)
        if (arr2[4][j] < 0)
            sumR += arr2[4][j];
    printf("R) Сумма отрицательных элементов 5-й строки: %d\n", sumR);

    puts("\nЗадание 2.3");

	int pairsRow = countPairsRow(arr2);
    printf("2.3.1) Пар одинаковых соседей по строке: %d\n", pairsRow);

	int pairsCol = countPairsCol(arr2);
    printf("2.3.2) Пар одинаковых соседей по столбцу: %d\n", pairsCol);

    int pairsBoth = pairsRow + pairsCol;
    printf("2.3.3) Пар одинаковых соседей по строке и столбцу: %d\n", pairsBoth);

    for (int j = 0; j < R; j++) {
        int maxI = 0;
        for (int i = 1; i < R; i++)
            if (arr2[i][j] >= arr2[maxI][j])
                maxI = i;
        printf("Столбец %d: максимум = %d, координаты [%d][%d]\n", j, arr2[maxI][j], maxI, j);
    }

    puts("ДЗ");

	double salary[18][12];
    const char * months[12] = { "Январь", "Февраль", "Март", "Апрель", "Май", "Июнь",
						"Июль", "Август", "Сентябрь", "Октябрь", "Ноябрь", "Декабрь" };
    printf("\nВведите зарплаты сотрудников (18 сотрудников, 12 месяцев):\n");
    for (int i = 0; i < 18; i++) {
        printf("Сотрудник %d:\n", i + 1);
        for (int j = 0; j < 12; j++) {
            printf("  %s: ", months[j]);
            if (scanf("%lf", &salary[i][j]) != 1) {
                printf("Ошибка: введите корректное число.\n");
                return 1;
            }
        }
	}

	int mounth;
	printf("\nВведите номер месяца для расчета средней зарплаты (1-12): ");
    if (scanf("%d", &mounth) != 1 || mounth < 1 || mounth > 12) {
        printf("Ошибка: номер месяца должен быть в диапазоне 1..12.\n");
        return 1;
	}

	double avg = avgsalary(salary, mounth - 1);
	printf("Средняя зарплата за %s: %.2f\n", months[mounth - 1], avg);

    
    return 0;
}      

double fillCell(int n, int i, int j){

    switch (n)
    {
    case 1:
        return (double)(i + j);

    case 2:
        return (double)('A' + j);

    case 3:
    {
        int d = 10, tmp = j;
        while (tmp >= 10) { tmp /= 10; d *= 10; }
        return (double)i + (double)j / d;
    }

    case 4:
        return (j == 0) ? 0.0 : (double)(i + 1) / (j + 1);

    case 5:
    {
        double lo = (double)i;
        double hi = (double)(j + 1);
        return lo + ((double)rand() / RAND_MAX) * (hi - lo);
    }

    case 6:
        return (double)((j + 1) * 1000 + (i % 10));

    default:
        return 0.0;
    }
}

int randomValue()
{
    return rand() % 21 - 10;   
}

void transpose(int src[R][R], int dst[R][R]) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < R; j++) {
            dst[j][i] = src[i][j];
        }
    }
}

int countPairsRow(int arr[R][R])
{
    int cnt = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < 6; j++)
            if (arr[i][j] == arr[i][j + 1])
                cnt++;
    return cnt;
}

int countPairsCol(int arr[R][R])
{
    int cnt = 0;
    for (int i = 0; i < 6; i++)
        for (int j = 0; j < R; j++)
            if (arr[i][j] == arr[i + 1][j])
                cnt++;
    return cnt;
}

int countPairsBoth(int arr[R][R])
{
    return countPairsRow(arr) + countPairsCol(arr);
}

double avgsalary(double salary[18][12], int month) {
    double sum = 0.0;
    for (int i = 0; i < 18; i++) {
        sum += salary[i][month];
    }
    double avg = sum / 18.0;
    return avg;
}