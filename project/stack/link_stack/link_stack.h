#ifndef __LINK_STACK_H
#define __LINK_STACK_H

#include <stdio.h>
#include <stdlib.h>
typedef int DATA;

typedef struct node
{
    DATA data;
    struct node *next;
} NODE;

typedef struct 
{
    int size;

    int capacity;

    NODE *top;
}LinkedStack;

int initStack(LinkedStack *stack);  

int push(LinkedStack *stack, DATA data);    

void pop(LinkedStack *stack, DATA *data);

DATA peek(LinkedStack *stack);

void destroy(LinkedStack *stack);

#endif