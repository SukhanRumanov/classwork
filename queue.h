#ifndef QUEUE_H
#define QUEUE_H

#define TYPE char
#define FTYPE "%3c,"

struct Node {
    TYPE data;
    struct Node* next;
};

typedef struct {
    struct Node* queue;
    struct Node* front;
    struct Node* back;
} queue_list;

void enQueue(queue_list* que, TYPE element);
TYPE deQueue(queue_list* que);
void display_queue(queue_list* que);

#endif /* QUEUE_H */