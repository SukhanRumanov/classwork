#define _CRT_SECURE_NO_WARNINGS
#include "list.h"
#include <string.h>

void initlist(List* l) {
	*l = NULL;
}

List newitem(int number, const char* name) {
	List new_node = (List)malloc(sizeof(struct listitem));
	if (new_node == NULL) {
		return NULL;
	}

	new_node->number = number;
	strncpy(new_node->name, name, sizeof(new_node->name) - 1);
	new_node->name[sizeof(new_node->name) - 1] = '\0'; 
	new_node->next = NULL;
	return new_node;
}

void pushfront(List* l, List new_node) {
	if (new_node == NULL) {
		return;
	}
	new_node->next = *l;
	*l = new_node;
}

void pushback(List* l, List new_node) {
	if (*l == NULL) {
		*l = new_node;
		return;
	}

	List current = *l;
	while (current->next != NULL) {
		current = current->next;
	}
	current->next = new_node;
}

void insertfront_num(List* l, int val) {
	List new_node = newitem(val, "");
	if (new_node == NULL) {
		return;
	}
	pushfront(l, new_node);
}

void insertback_num(List*l, int val) {
	List new_node = newitem(val, "");
	if (new_node == NULL) {
		return;
	}
	pushback(l, new_node);
}
void insertfront_str(List*l, char* str) {
	List new_node = newitem(0, str);
	if (new_node == NULL) {
		return;
	}
	pushfront(l, new_node);
}
void insertback_str(List*l, char* str) {
	List new_node = newitem(0, str);
	if (new_node == NULL) {
		return;
	}
	pushback(l, new_node);
}


bool isempty(List* l) {
	if (*l == NULL) {
		return true;
	}
	return false;
}

int length(List l) {
	int count = 0;
	List current = l;
	while (current != NULL) {
		count++;
		current = current->next;
	}
	return count;
}
void destroyItem(List* l, List node) {
	if (*l == NULL || node == NULL) {
		return;
	}
	if (*l == node) {
		*l = node->next;
		free(node);
		return;
	}

	List current = *l;
	while (current->next != NULL && current->next != node) {
		current = current->next;
	}
	if (current->next == node) {
		current->next = node->next;
		free(node);
	}
}
List getitem_num(List l, int n) {
	for (; l != NULL; l = l->next) {
		if (l->number == n) {
			return l;
		}
	}
	return NULL;
}
List getitem_str(List l, char* str) {
	for (; l != NULL; l = l->next) {
		if (strcmp(l -> name, str) == 0) {
			return l;
		}
	}
	return NULL;
}