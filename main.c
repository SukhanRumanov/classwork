#define _CRT_SECURE_NO_WARNINGS

#include "list.h"
#include <locale.h>
#include <stdio.h>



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

typedef struct trucknode {
    Truck data;
    struct trucknode* next;
}TruckNode;

void printlist(List l);
void randstr(char* s);
void print_truck(Truck truck);
int compare_by_brand(const void* a, const void* b);
TruckNode* tr_from_array(Truck* arr, int n);
void tr_print_list(TruckNode* head);
TruckNode* tr_search_brand(TruckNode* head, char* brand);
TruckNode* tr_merge_sort(TruckNode* head, int (*cmp)(const void*, const void*));
void tr_free(TruckNode* head);

#define Count 2

int main() {
    setlocale(LC_ALL, "Russian");
    puts("Задание 1\n");

    List lst;
    initlist(&lst);

    printf("isempty: %d\n", isempty(&lst));
    printf("length: %d\n", length(lst));

    insertback_num(&lst, 10);
    insertback_num(&lst, 20);
    insertback_num(&lst, 30);
    printlist(lst);

    insertfront_num(&lst, 20);
    printlist(lst);

    insertfront_num(&lst, 5);
    printlist(lst);

    insertback_str(&lst, "alpha");
    insertback_str(&lst, "beta");
    printlist(lst);

    insertfront_str(&lst, "beta");
    printlist(lst);

    List p = getitem_num(lst, 30);
    printf("getitem_num(30): %d\n", p ? p->number : -1);

    p = getitem_num(lst, 999);
    printf("getitem_num(999): %p\n", (void*)p);

    p = getitem_str(lst, "alpha");
    printf("getitem_str(alpha): %s\n", p ? p->name : "NULL");

    p = getitem_str(lst, "gamma");
    printf("getitem_str(gamma): %p\n", (void*)p);

    p = getitem_num(lst, 20);
    destroyItem(&lst, p);
    printlist(lst);

    p = lst;
    destroyItem(&lst, p);
    printlist(lst);

    p = lst;
    while (p->next) p = p->next;
    destroyItem(&lst, p);
    printlist(lst);

    while (!isempty(&lst))
        destroyItem(&lst, lst);
    printlist(lst);

    puts("задание 2 простое");

    List lst1;
    initlist(&lst1);
    for (int i = 0; i < 7; i++) {
        insertback_num(&lst1, rand() % 21 - 10);
    }
    if (length(lst1) != 7) {
        puts("Ошибка");
        return 1;
    }
    puts("Исходный список:");
    printlist(lst1);

    List cur = lst1;
    while (cur != NULL) {
        if (cur->number < 0) {
            insertfront_num(&lst1, 10);
            cur = cur->next;
        }
        else {
            cur = cur->next;
        }
    }

    puts("После вставки 10 после каждого отрицательного:");
    printlist(lst1);

    while (!isempty(&lst1))
        destroyItem(&lst1, lst1);

    puts("Задание 2 сложное — Чек-лист покупок\n");

    List lst2;
    initlist(&lst2);
    char buf[80];

    for (int i = 0; i < 10; i++) {
        randstr(buf);
        insertback_str(&lst2, buf);
    }
    if (length(lst2) != 10) {
        puts("Ошибка");
        return 1;
    }
    puts("Исходный список:");
    printlist(lst2);
    puts("Добавляем 2 товара в середину:");
    for (int k = 0; k < 2; k++) {
        randstr(buf);
        List mid = lst2;
        int pos = length(lst2) / 2;
        for (int i = 0; i < pos; i++) mid = mid->next;
        List node = (List)malloc(sizeof(struct listitem));
        node->number = 0;
        strncpy(node->name, buf, 79);
        node->name[79] = '\0';
        node->next = mid->next;
        mid->next = node;
    }
    printlist(lst2);

    puts("\nПронумерованный список:");
    int idx = 1;
    for (List cur = lst2; cur != NULL; cur = cur->next)
        printf("%2d. %s\n", idx++, cur->name);

    puts("\nУдаляем 3 элемента с начала:");
    for (int k = 0; k < 3 && !isempty(&lst2); k++)
        destroyItem(&lst2, lst2);

    puts("\nИтоговый список:");
    printlist(lst2);

    puts("Задание 3");

    Truck trucks[Count];
    for (int i = 0; i < Count; i++) {
        strcpy(trucks[i].brand, "Brand");
        trucks[i].brand[5] = 'A' + i;
        trucks[i].brand[6] = '\0';
        strcpy(trucks[i].maker, "Maker");
        trucks[i].capacity = (float)(i + 1) * 3.5f;
        trucks[i].year = 2000 + i;
        trucks[i].date.day = i + 1;
        trucks[i].date.month = i + 1;
        trucks[i].date.year = 2020 + i;
    }

    TruckNode* list = tr_from_array(trucks, Count);
    puts("Список:");
    tr_print_list(list);

    char brand[50];
    printf("Введите марку для поиска: ");
    scanf("%49s", brand);
    TruckNode* found = tr_search_brand(list, brand);
    if (found) {
        puts("Найдено:");
        print_truck(found->data);
        printf("\n");
    }
    else {
        puts("Не найдено.");
    }

    puts("Сортировка слиянием по марке:");
    list = tr_merge_sort(list, compare_by_brand);
    tr_print_list(list);

    tr_free(list);

    return 0;


    return 0;
}

void printlist(List l) {
    if (l == NULL) {
        puts("(список пуст)");
        return;
    }
    while (l != NULL) {
        printf("[number=%d, name=\"%s\"] -> ", l->number, l->name);
        l = l->next;
    }
    puts("NULL");
}

void randstr(char* s) {
    int len = rand() % (10 - 1 + 1) + 1;
    for (int i = 0; i < len; i++)
        s[i] = 'a' + rand() % 26;
    s[len] = '\0';
}

int compare_by_brand(const void* a, const void* b) {
    return strcmp(((const Truck*)a)->brand, ((const Truck*)b)->brand);
}

TruckNode* tr_from_array(Truck* arr, int n) {
    TruckNode* head = NULL;
    TruckNode* tail = NULL;
    for (int i = 0; i < n; i++) {
        TruckNode* node = (TruckNode*)malloc(sizeof(TruckNode));
        node->data = arr[i];
        node->next = NULL;
        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
    }
    return head;
}

void tr_print_list(TruckNode* head) {
    if (!head) { puts("(список пуст)"); return; }
    int i = 1;
    while (head) {
        printf("%2d. ", i++);
        print_truck(head->data);
        printf("\n");
        head = head->next;
    }
}

TruckNode* tr_search_brand(TruckNode* head, char* brand) {
    while (head) {
        if (strcmp(head->data.brand, brand) == 0)
            return head;
        head = head->next;
    }
    return NULL;
}

static void tr_split(TruckNode* src, TruckNode** a, TruckNode** b) {
    TruckNode* slow = src;
    TruckNode* fast = src->next;
    while (fast) {
        fast = fast->next;
        if (fast) { slow = slow->next; fast = fast->next; }
    }
    *a = src;
    *b = slow->next;
    slow->next = NULL;
}

static TruckNode* tr_merge(TruckNode* a, TruckNode* b,
    int (*cmp)(const void*, const void*)) {
    if (!a) return b;
    if (!b) return a;
    TruckNode* result;
    if (cmp(&a->data, &b->data) <= 0) {
        result = a;
        result->next = tr_merge(a->next, b, cmp);
    }
    else {
        result = b;
        result->next = tr_merge(a, b->next, cmp);
    }
    return result;
}

TruckNode* tr_merge_sort(TruckNode* head, int (*cmp)(const void*, const void*)) {
    if (!head || !head->next) return head;
    TruckNode* a, * b;
    tr_split(head, &a, &b);
    a = tr_merge_sort(a, cmp);
    b = tr_merge_sort(b, cmp);
    return tr_merge(a, b, cmp);
}

void tr_free(TruckNode* head) {
    while (head) {
        TruckNode* nxt = head->next;
        free(head);
        head = nxt;
    }
}

void print_truck(Truck truck) {
    printf("| %s || %s || %.2f || %d || %02d.%02d.%d |",
        truck.brand, truck.maker, truck.capacity,
        truck.year, truck.date.day, truck.date.month, truck.date.year);
}