#ifndef SEQ_QUEUE_H
#define SEQ_QUEUE_H

#include <stdio.h>
#include <stdlib.h>


typedef int DATA;

//全局变量
extern int MAX_SIZE; // 队列容量


typedef struct
{
    DATA* data; // 存储队列元素的数组
    int front;  // 队头索引
    int back;   // 队尾索引
    int capacity; // 队列容量
} SeqQueue;

// 初始化队列
int init_queue(SeqQueue* queue, int capacity);
 // 入队
int push_queue(SeqQueue* queue, DATA data); 
// 出队
int pop_queue(SeqQueue* queue, DATA* data);
// 销毁队列
void destroy_queue(SeqQueue* queue);

#endif 