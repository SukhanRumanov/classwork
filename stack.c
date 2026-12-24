#include "stack.h"

int isempty(stack* s) {
    return s->top == 0 ? 1 : 0;
}

int isfull(stack* s) {
    return s->top == NMAX - 1 ? 1 : 0;
}

int push(stack* s, TYPE a) {
    if (isfull(s))
        return 0;
    s->top = s->top + 1;
    s->data[s->top] = a;
    return 1;
}

TYPE pop(stack* s) {
    if (isempty(s))
        return 0;
    TYPE a = s->data[s->top];
    s->top = s->top - 1;
    return a;
}

TYPE top(stack* s) {
    return s->data[s->top];
}

void display(stack* s) {

    int i = s->top;

    while (i > 0)

        printf(FTYPE, s->data[i--]);
}