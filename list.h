#ifndef _LIST_H
#define _LIST_H
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

struct listitem {
	int number;
	char name[80];
	struct listitem* next;
};

typedef struct listitem* List;

void initlist(List*l); /* инициализация списка пустым содержимым */
void insertfront_num(List*l, int val); /* вставка в список перед узлом со значением поля number=val */
void insertback_num(List*l , int val); /* вставка в список перед узлом со значением поля number=val */
void insertfront_str(List*l, char* str); /* вставка в список перед узлом со значением str в поле name */
void insertback_str(List*l, char* str); /* вставка в список перед узлом со значением str в поле name */
bool isempty(List* l);/* проверяет, является ли список пустым*/
int length(List l); /* определение длины списка */
void destroyItem(List* l, List node); /* удаление заданного узла node из списка */
List getitem_num(List l, int n); /* нахождение узла со значением n в поле number*/
List getitem_str(List l, char* str); /* нахождение узла со значением str в поле name*/
#endif /* _LIST_H */