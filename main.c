#define _CRT_SECURE_NO_WARNINGS

#include "stack.h"
#include <locale.h>
#include <stdio.h>
#include <string.h>
#include "queue.h"

#define NMAX_OP 100
typedef struct { int top; int data[NMAX_OP]; } intstack;
typedef struct { int top; char data[NMAX_OP]; } charstack;

void parse_expr(const char* expr, stack* opers, stack* ops);

int main() {
    setlocale(LC_ALL, "Russian");

    puts("Задание 1");
    stack s;
    s.top = 0;

    char str[256];
    printf("Введите строку: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';

    for (int i = 0; str[i] != '\0'; i++) {
        if (!push(&s, str[i])) {
            puts("Стек переполнен");
            break;
        }
    }

    printf("Содержимое стека: ");
    display(&s);
    printf("\n");

    puts("Задание 2");

    queue_list q;
    q.queue = q.front = q.back = NULL;

    char str2[256];
    printf("Введите строку: ");
    fgets(str2, sizeof(str2), stdin);
    str2[strcspn(str2, "\n")] = '\0';

    for (int i = 0; str2[i] != '\0'; i++)
        enQueue(&q, str2[i]);

    printf("Содержимое очереди: ");
    display_queue(&q);
    printf("\n");

    while (q.front != NULL)
        deQueue(&q);

    puts("Задание 3");

    stack opers, ops;
    opers.top = 0;
    ops.top = 0;

    char expr[256];
    printf("Введите выражение (например 5+3-9=): ");
    fgets(expr, sizeof(expr), stdin);
    expr[strcspn(expr, "\n")] = '\0';

    parse_expr(expr, &opers, &ops);

    int result = pop(&ops) - '0';
    while (!isempty(&opers)) {
        char op = pop(&opers);
        int left = pop(&ops) - '0';
        if (op == '+') result = left + result;
        else           result = left - result;
    }

    printf("Результат: %d\n", result);

    return 0;
}
void parse_expr(const char* expr, stack* opers, stack* ops) {
    for (int i = 0; expr[i] != '\0' && expr[i] != '='; i++) {
        char c = expr[i];
        if (c >= '0' && c <= '9') {
            if (!isfull(ops)) push(ops, c);
        }
        else if (c == '+' || c == '-') {
            if (!isfull(opers)) push(opers, c);
        }
    }
}