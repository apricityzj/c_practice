#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include <stdbool.h>
#include <stddef.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct LinkedList {
    Node *head;
    Node *tail;
    size_t size;
} LinkedList;

void list_init(LinkedList *list);
bool list_push_back(LinkedList *list, int value);
bool list_push_front(LinkedList *list, int value);
bool list_insert_at(LinkedList *list, size_t index, int value);
bool list_remove_value(LinkedList *list, int value);
Node *list_find(const LinkedList *list, int value);
void list_print(const LinkedList *list);
void list_clear(LinkedList *list);

#endif
