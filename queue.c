#include "queue.h"
#include <stdlib.h>
#include <stdio.h>

void enQueue(queue_list* que, TYPE element) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->data = element;
    node->next = NULL;

    if (que->back == NULL) {
        que->front = que->back = node;
    }
    else {
        que->back->next = node;
        que->back = node;
    }
    que->queue = que->front;
}

TYPE deQueue(queue_list* que) {
    if (que->front == NULL)
        return 0;

    struct Node* node = que->front;
    TYPE val = node->data;
    que->front = node->next;

    if (que->front == NULL)
        que->back = NULL;

    que->queue = que->front;
    free(node);
    return val;
}

void display_queue(queue_list* que) {
    struct Node* cur = que->front;
    while (cur != NULL) {
        printf(FTYPE, cur->data);
        cur = cur->next;
    }
}