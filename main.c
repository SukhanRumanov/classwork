#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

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
} Truck;

#define Count 5

void fillTrucksArray(Truck* trucks, int size);
void print_array(Truck* trucks, int size);
void print_truck(Truck truck);
Truck* search_brand(Truck* trucks, int size, char* brand);
int compare_truck(const void* a, const void* b);
int input_file(const char* filename, Truck* arr, int max_size);
int output_file(const char* filename, Truck* arr, int n);
int compare_by_brand(const void* a, const void* b);
int compare_by_maker(const void* a, const void* b);
int compare_by_capacity(const void* a, const void* b);
int compare_by_year(const void* a, const void* b);
int compare_by_date(const void* a, const void* b);

int main() {
    setlocale(LC_ALL, "Russian");

    Truck* trucks = (Truck*)malloc(Count * sizeof(Truck));
    int n = 0;
    int loaded = 0;
    int choice;

    while (1) {
        printf("\n========== МЕНЮ ==========\n");
        printf("1. Загрузить данные из файла\n");
        printf("2. Сгенерировать случайные данные\n");
        printf("3. Показать все записи\n");
        printf("4. Изменить запись\n");
        printf("5. Поиск по марке\n");
        printf("6. Сортировка\n");
        printf("7. Сохранить в файл\n");
        printf("0. Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Ошибка ввода.\n");
            continue;
        }

        switch (choice) {
        case 1: {
            char filename[100];
            printf("Введите имя файла для чтения: ");
            scanf("%99s", filename);
            int res = input_file(filename, trucks, Count);
            if (res >= 0) {
                n = res;
                loaded = 1;
                printf("Загружено записей: %d\n", n);
                print_array(trucks, n);
            }
            break;
        }
        case 2: {
            fillTrucksArray(trucks, Count);
            n = Count;
            loaded = 1;
            printf("Сгенерировано %d записей.\n", n);
            print_array(trucks, n);
            break;
        }
        case 3: {
            if (!loaded || n == 0) {
                printf("Данные не загружены.\n");
                break;
            }
            print_array(trucks, n);
            break;
        }
        case 4: {
            if (!loaded || n == 0) {
                printf("Данные не загружены.\n");
                break;
            }
            int num;
            printf("Введите номер записи для изменения (1-%d): ", n);
            if (scanf("%d", &num) != 1 || num < 1 || num > n) {
                printf("Некорректный номер.\n");
                break;
            }
            int idx = num - 1;
            printf("Текущая запись:\n");
            print_truck(trucks[idx]);
            printf("\n");

            printf("Введите марку: ");
            scanf("%49s", trucks[idx].brand);
            printf("Введите производителя: ");
            scanf("%49s", trucks[idx].maker);
            printf("Введите грузоподъемность: ");
            scanf("%f", &trucks[idx].capacity);
            printf("Введите год выпуска: ");
            scanf("%d", &trucks[idx].year);
            printf("Введите дату регистрации (день месяц год): ");
            scanf("%d %d %d", &trucks[idx].date.day, &trucks[idx].date.month, &trucks[idx].date.year);

            printf("Запись изменена.\n");
            break;
        }
        case 5: {
            if (!loaded || n == 0) {
                printf("Данные не загружены.\n");
                break;
            }
            char brand[50];
            printf("Введите марку для поиска: ");
            scanf("%49s", brand);
            Truck* found = search_brand(trucks, n, brand);
            if (found) {
                printf("Найдено:\n");
                print_truck(*found);
                printf("\n");
            }
            else {
                printf("Запись не найдена.\n");
            }
            break;
        }
        case 6: {
            if (!loaded || n == 0) {
                printf("Данные не загружены.\n");
                break;
            }
            int field;
            printf("Выберите поле для сортировки:\n");
            printf("1. Марка\n");
            printf("2. Производитель\n");
            printf("3. Грузоподъемность\n");
            printf("4. Год выпуска\n");
            printf("5. Дата регистрации\n");
            printf("Ваш выбор: ");
            if (scanf("%d", &field) != 1 || field < 1 || field > 5) {
                printf("Некорректный выбор.\n");
                break;
            }
            switch (field) {
            case 1: qsort(trucks, n, sizeof(Truck), compare_by_brand); break;
            case 2: qsort(trucks, n, sizeof(Truck), compare_by_maker); break;
            case 3: qsort(trucks, n, sizeof(Truck), compare_by_capacity); break;
            case 4: qsort(trucks, n, sizeof(Truck), compare_by_year); break;
            case 5: qsort(trucks, n, sizeof(Truck), compare_by_date); break;
            }
            printf("Отсортировано.\n");
            print_array(trucks, n);
            break;
        }
        case 7: {
            if (!loaded || n == 0) {
                printf("Данные не загружены.\n");
                break;
            }
            char filename[100];
            printf("Введите имя файла для записи: ");
            scanf("%99s", filename);
            if (output_file(filename, trucks, n) == 0) {
                printf("Сохранено в файл %s\n", filename);
            }
            break;
        }
        case 0: {
            free(trucks);
            printf("Выход.\n");
            return 0;
        }
        default:
            printf("Неверный пункт меню.\n");
        }
    }
}

int getRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

char* getRandomString(int len) {
    static const char charset[] = "abcdefghijklmnopqrstuvwxyz";
    static char buf[64];
    if (len > 63) len = 63;
    for (int i = 0; i < len; i++) {
        buf[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    buf[len] = '\0';
    return buf;
}

void fillTrucksArray(Truck* trucks, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        strcpy(trucks[i].brand, getRandomString(10));
        strcpy(trucks[i].maker, getRandomString(10));
        trucks[i].capacity = getRandomNumber(1, 20);
        trucks[i].year = getRandomNumber(1990, 2025);
        trucks[i].date.day = getRandomNumber(1, 28);
        trucks[i].date.month = getRandomNumber(1, 12);
        trucks[i].date.year = getRandomNumber(1990, 2025);
    }
}

void print_array(Truck* trucks, int size) {
    for (int i = 0; i < size; i++) {
        printf("\nГрузовик %d:\n", i + 1);
        printf("Марка: %s\n", trucks[i].brand);
        printf("Производитель: %s\n", trucks[i].maker);
        printf("Грузоподъемность: %.2f тонн\n", trucks[i].capacity);
        printf("Год выпуска: %d\n", trucks[i].year);
        printf("Дата регистрации: %02d.%02d.%04d\n", trucks[i].date.day, trucks[i].date.month, trucks[i].date.year);
    }
}

void print_truck(Truck truck) {
    printf("| %s || %s || %.2f || %d || %02d.%02d.%d |",
        truck.brand, truck.maker, truck.capacity,
        truck.year, truck.date.day, truck.date.month, truck.date.year);
}

Truck* search_brand(Truck* trucks, int size, char* brand) {
    for (int i = 0; i < size; i++) {
        if (strcmp(trucks[i].brand, brand) == 0)
            return (trucks + i);
    }
    return NULL;
}

int compare_truck(const void* a, const void* b) {
    const Truck* truckA = (const Truck*)a;
    const Truck* truckB = (const Truck*)b;
    if (truckA->capacity < truckB->capacity) return -1;
    else if (truckA->capacity > truckB->capacity) return 1;
    return 0;
}

int compare_by_brand(const void* a, const void* b) {
    return strcmp(((const Truck*)a)->brand, ((const Truck*)b)->brand);
}

int compare_by_maker(const void* a, const void* b) {
    return strcmp(((const Truck*)a)->maker, ((const Truck*)b)->maker);
}

int compare_by_capacity(const void* a, const void* b) {
    float ca = ((const Truck*)a)->capacity;
    float cb = ((const Truck*)b)->capacity;
    if (ca < cb) return -1;
    if (ca > cb) return 1;
    return 0;
}

int compare_by_year(const void* a, const void* b) {
    int ya = ((const Truck*)a)->year;
    int yb = ((const Truck*)b)->year;
    if (ya < yb) return -1;
    if (ya > yb) return 1;
    return 0;
}

int compare_by_date(const void* a, const void* b) {
    const Date* da = &((const Truck*)a)->date;
    const Date* db = &((const Truck*)b)->date;
    if (da->year != db->year) return da->year - db->year;
    if (da->month != db->month) return da->month - db->month;
    return da->day - db->day;
}

int input_file(const char* filename, Truck* arr, int max_size) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Ошибка открытия файла для чтения: %s\n", filename);
        return -1;
    }
    int count = 0;
    while (count < max_size &&
        fscanf(file, "%49s %49s %f %d %d %d %d",
            arr[count].brand,
            arr[count].maker,
            &arr[count].capacity,
            &arr[count].year,
            &arr[count].date.day,
            &arr[count].date.month,
            &arr[count].date.year) == 7) {
        count++;
    }
    fclose(file);
    return count;
}

int output_file(const char* filename, Truck* arr, int n) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Ошибка открытия файла для записи: %s\n", filename);
        return -1;
    }
    for (int i = 0; i < n; i++) {
        fprintf(file, "%s %s %.2f %d %d %d %d\n",
            arr[i].brand,
            arr[i].maker,
            arr[i].capacity,
            arr[i].year,
            arr[i].date.day,
            arr[i].date.month,
            arr[i].date.year);
    }
    fclose(file);
    return 0;
}