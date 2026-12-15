#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>

double div(double x);
void bracket_first_last(const char* inname, const char* outname);

int main(void) {
    setlocale(LC_ALL, "Russian");

    puts("задание 1");
    FILE* in;
    char name[100];
    printf("Введите название файла: ");
    if (scanf("%99s", name) != 1) {
        puts("Ошибка");
        return 1;
    }

    if ((in = fopen(name, "r")) == NULL) {
        puts("ошибка в названии файла");
        return 1;
    }

    double sum = 0.0, a;
    int n = 0;

    while (fscanf(in, "%lf", &a) == 1) {
        sum += a;
        n++;
    }
    fclose(in);

    if (n == 0) {
        puts("Файл пустой");
        return 1;
    }
    printf("Среднее число: %.6f\n", sum / n);

    puts("Задание 2");
    char name1[100];
    printf("Введите название файла: ");
    if (scanf("%99s", name1) != 1) {
        puts("Ошибка");
        return 1;
    }
    if ((in = fopen(name1, "r")) == NULL) {
        puts("ошибка в названии файла");
        return 1;
    }

    const char* suffix = "div4";
    char outname[120];
    char* dot = strrchr(name1, '.');
    if (dot != NULL) {
        *dot = '\0';
        snprintf(outname, sizeof(outname), "%s%s.%s", name1, suffix, dot + 1);
        *dot = '.';
    }
    else {
        snprintf(outname, sizeof(outname), "%s%s", name1, suffix);
    }
    printf("Результат будет записан в: %s\n", outname);

    FILE* out;
    if ((out = fopen(outname, "wt")) == NULL) {
        puts("Не удалось создать выходной файл");
        fclose(in);
        return 1;
    }

    double x;
    while (fscanf(in, "%lf", &x) == 1) {
        fprintf(out, "%g\n", div(x));
    }
    fclose(in);
    fclose(out);

    puts("Задание 3");
    char name3[100];
    printf("Введите название файла: ");
    if (scanf("%99s", name3) != 1) {
        puts("Ошибка");
        return 1;
    }

    char outname3[120];
    char* dot3 = strrchr(name3, '.');
    if (dot3 != NULL) {
        *dot3 = '\0';
        snprintf(outname3, sizeof(outname3), "%s_br.%s", name3, dot3 + 1);
        *dot3 = '.';
    }
    else {
        snprintf(outname3, sizeof(outname3), "%s_br", name3);
    }

    bracket_first_last(name3, outname3);
    printf("Результат записан в: %s\n", outname3);

    return 0;
}

double div(double x) {
    if (x > 0) {
        return x / 4;
    }
    else {
        return x;
    }
}

void bracket_first_last(const char* inname, const char* outname) {
    const char* w1 = "Winter1";   
    const char* w2 = "Winter";   
    long l1 = (long)strlen(w1), l2 = (long)strlen(w2);

    FILE* f = fopen(inname, "rb");
    if (f == NULL) {
        puts("ошибка в названии файла");
        return;
    }

    long first = -1, last = -1;
    char line[1024];
    long base = ftell(f);
    while (fgets(line, sizeof(line), f) != NULL) {
        if (first == -1) {
            char* p = strstr(line, w1);
            if (p != NULL)
                first = base + (p - line);
        }
        for (char* p = strstr(line, w2); p != NULL; p = strstr(p + 1, w2))
            last = base + (p - line);
        base = ftell(f);
    }

    FILE* out = fopen(outname, "wb");
    if (out == NULL) {
        puts("Не удалось создать выходной файл");
        fclose(f);
        return;
    }

    if (last == first)
        last = -1;

    rewind(f);
    long pos = 0;
    int c;
    while ((c = fgetc(f)) != EOF) {
        if (pos == first || pos == last)
            fputc('(', out);
        fputc(c, out);
        if (first != -1 && pos == first + l1 - 1)
            fputc(')', out);
        if (last != -1 && pos == last + l2 - 1)
            fputc(')', out);
        pos++;
    }

    fclose(f);
    fclose(out);
}