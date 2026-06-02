#ifndef __SEQ_STACK_H__
#define __SEQ_STACK_H__

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

typedef int DATA;

typedef struct
{
    int max_size;
    int top;
    DATA *p;
}SeqStack;

//初始化
int init_stack(SeqStack *s, int capacity);
//入栈
int push(SeqStack *s, DATA data);
//出栈
void pop(SeqStack *s);
//获取栈顶元素
DATA get_top(SeqStack *s);

#endif