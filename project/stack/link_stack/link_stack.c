#include "link_stack.h"

int initStack(LinkedStack *stack) {
    stack->size = 0;
    stack->capacity = 10;
    stack->top = NULL;
    return 0;
}

int isFull(LinkedStack *stack) {
    return stack->size >= stack->capacity;
}

int push(LinkedStack *stack, DATA data) {
    if (isFull(stack)) {
        puts("stack is full");
        return -1; 
    }
    NODE *pNew = (NODE *)malloc(sizeof(NODE));
    if (pNew == NULL) {
        puts("memory failed");
        return -1; 
    }
    pNew->data = data;
    pNew->next = NULL;
    stack->size++;
    pNew->next = stack->top;
    stack->top = pNew;

    return stack->size;
}

int isEmpty(LinkedStack *stack) {
    return stack->size == 0;
}

void pop(LinkedStack *stack, DATA *data) {
    if (isEmpty(stack)) {
        puts("stack is empty");
        *data = INT_MAX;
        return;
    }
    NODE *popNode = stack->top;
    *data = popNode->data;
    stack->top = popNode->next;
    free(popNode);
    stack->size--;
}

// 获取栈顶元素
DATA peek(LinkedStack *stack) {
    if (isEmpty(stack)) {
        puts("stack is empty");
        return INT_MAX;
    }
    return stack->top->data;
}

void destroy(LinkedStack *stack)
{
    NODE *current = stack->top;

    while(current != NULL)
    {
        NODE *delNode =  current;
        current = current->next;

        printf("%d\n", delNode->data);

        free(delNode);
        delNode = NULL;
    }
    //
    stack->capacity = 0;
    stack->size = 0;
    stack->top = NULL;

}