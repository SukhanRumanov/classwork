#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

struct point {
    double x;
    double y;
    char name;
};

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

#define Count 2
typedef struct point Point;
void put_point(Point z);
float dist(Point z, Point w);
Point midpoint(Point z, Point w);


int main() {
    setlocale(LC_ALL, "Russian");


    puts("задание 1");
	Point a = (Point){ .x = 3.0, .y = 4.0, .name = 'A' };
	Point b = (Point){ .x = 5.0, .y = 6.0, .name = 'B' };
	put_point(a);
	put_point(b);

	float distance = dist(a, b);
	printf("Расстояние между точками %c и %c: %.2f\n", a.name, b.name, distance);

	Point m = midpoint(a, b);
    put_point(m);

	int quarter_a = quarter(a);
    if (quarter_a != 0) {
        printf("Точка %c находится в %d четверти\n", a.name, quarter_a);
    } else {
        printf("Точка %c находится на оси координат\n", a.name);
	}

	puts("задание 2");

    const char * moths[12] = {
        "Январь", "Февраль", "Март", "Апрель", "Май", "Июнь",
        "Июль", "Август", "Сентябрь", "Октябрь", "Ноябрь", "Декабрь"
	};
    struct tm* mytime;
    time_t t;
    t = time(NULL);
    mytime = localtime(&t);
    char buf[64];   
    sprintf(buf, "%d %s", mytime->tm_mday, moths[mytime->tm_mon]);
    printf("Сегодня: %s\n", buf);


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

    time_t now = time(NULL);
    struct tm* cur = localtime(&now);

    for (int i = 0; i < Count; i++) {
        if (trucks[i].capacity <= 3.0) continue;

        struct tm reg = { 0 };
        reg.tm_mday = trucks[i].date.day;
        reg.tm_mon = trucks[i].date.month - 1;
        reg.tm_year = trucks[i].date.year - 1900;
        reg.tm_isdst = -1;
        time_t reg_time = mktime(&reg);

        struct tm year_ago = *cur;
        year_ago.tm_year -= 1;
        year_ago.tm_isdst = -1;
        time_t year_ago_time = mktime(&year_ago);

        if (reg_time < year_ago_time) {
            printf("\nГрузовик %d:\n", i + 1);
            printf("Марка: %s\n", trucks[i].brand);
            printf("Производитель: %s\n", trucks[i].maker);
            printf("Грузоподъемность: %.2f тонн\n", trucks[i].capacity);
            printf("Год выпуска: %d\n", trucks[i].year);
            printf("Дата регистрации: %02d.%02d.%04d\n",
                trucks[i].date.day, trucks[i].date.month, trucks[i].date.year);
        }
    }

    return 0;
}

void put_point(Point z) {

    printf("point %c (%.1f, %.1f)\n", z.name, z.x, z.y);
}

float dist(Point z, Point w){
    return sqrt(pow(z.x - w.x, 2) + pow(z.y - w.y, 2));
}

Point midpoint(Point z, Point w) {
    Point mid;
    mid.x = (z.x + w.x) / 2;
    mid.y = (z.y + w.y) / 2;
    mid.name = 'M'; 
    return mid;
}

int quarter(Point z) {
    if (z.x > 0 && z.y > 0) {
        return 1;
    } else if (z.x < 0 && z.y > 0) {
        return 2;
    } else if (z.x < 0 && z.y < 0) {
        return 3;
    } else if (z.x > 0 && z.y < 0) {
        return 4;
    } else {
		return 0; 
    }
}