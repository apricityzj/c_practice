#ifndef __LINK_QUEUE_H
#define __LINK_QUEUE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int DATA;

typedef struct node
{
    DATA data;
    struct node *next;
}NODE;

typedef struct
{
    NODE* front;
    NODE* back;
}LinkQueue;

//初始化
int queueInit(LinkQueue* queue);

void queuePush(LinkQueue* queue, DATA data);

void queuePop(LinkQueue* queue, DATA* data);

void queueDestroy(LinkQueue* queue);

int queueIsEmpty(LinkQueue* queue);

NODE* queuePeek(LinkQueue* queue);



#endif