#include "link_queue.h"

// 创建新节点
static NODE* creatNewNode(DATA data)
{
    NODE* pNew = (NODE*)malloc(sizeof(NODE));
    if(pNew == NULL)
    {
        puts("memory failed");
        return NULL;
    }
    pNew->data = data;
    pNew->next = NULL;
    return pNew;
}

// 初始化队列
int queueInit(LinkQueue* queue) {
    queue->front = NULL;
    queue->back = NULL;
    return 0;
}

// 入队
void queuePush(LinkQueue* queue, DATA data)
{
    NODE* pNew = creatNewNode(data);
    if(pNew == NULL)
    {
        return;
    }
    // 如果队列为空，front和back都指向新节点
    if(queue->front == NULL)
    {
        queue->front = pNew;
        queue->back = pNew;
    }
    else
    {
        queue->back->next = pNew;
        queue->back = pNew;
    }
}

// 出队
void queuePop(LinkQueue* queue, DATA* data)
{
    if(queue->front == NULL)
    {
        puts("queue is empty");
        return;
    }
    NODE* pDel = queue->front;
    *data = pDel->data;
    queue->front = pDel->next;
    free(pDel);
    // 如果队列变为空，更新back指针
    if(queue->front == NULL)
    {
        queue->back = NULL;
    }
}

// 销毁队列
void queuedDestroy(LinkQueue* queue)
{
    NODE* pCurrent = queue->front;
    while(pCurrent != NULL)
    {
        NODE* pNext = pCurrent->next;
        free(pCurrent);
        pCurrent = pNext;
    }
    queue->front = NULL;
    queue->back = NULL;
}


NODE* queuePeek(LinkQueue* queue)
{
    if(queue->front == NULL)
    {
        puts("queue is empty");
        return NULL;
    }
    return queue->front;
}