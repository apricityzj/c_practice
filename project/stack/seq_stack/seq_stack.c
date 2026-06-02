#include "seq_stack.h"

int init_stack(SeqStack *stack, int capacity)
{
    stack->p = (DATA *)malloc(capacity * sizeof(DATA));
    if (stack->p == NULL)
    {
        perror("memory apply failed");
        return -1;
    }
    stack->max_size = capacity;
    stack->top = 0;
    return 0;
}

//判断栈是否满 返回1满 0不满
static int isFull(SeqStack *stack)
{
    return stack->top == stack->max_size;
}

//入栈  返回入栈后元素个数
int push(SeqStack* stack, DATA data)
{
    if(isFull(stack))
    {
        puts("stack is full");
        return -1;
    }
    //入栈
    stack->p[stack->top] = data;
    stack->top++;
    return stack->top;
}

int isempty(SeqStack *stack)
{
    return stack->top == 0;
}   

int pop(SeqStack *stack, DATA *data)
{
    if(isempty(stack))
    {
        puts("stack is empty");
        *data = DBL_MAX
        return -1;
    }
    stack->top--;
    *data = stack->p[stack->top];
}
    
DATA* get_top(SeqStack *stack)
{
    if(isempty(stack))
    {
        puts("stack is empty");
        return NULL;
    }
    return &stack->p[stack->top - 1];
}

// 销毁栈
int destroy_stack(SeqStack *stack)
{
    if(stack->p == NULL)
    {
        puts("stack is empty");
        return -1;
    }
    free(stack->p);
    stack->p = NULL;
    stack->max_size = 0;
    stack->top = 0;
    return 0;
}