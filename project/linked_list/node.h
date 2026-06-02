#ifndef _NODE_H_
#define _NODE_H_

typedef struct _node {
    int value;
    struct _node *next;
} Node;

typedef struct _list {
    Node *head;
} List;

void add(List *pList, int number);
void print(List *pList);
int found(List *pList, int number);
void delete(List *pList, int number);
void clear(List *pList);

#endif
