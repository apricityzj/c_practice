#include"seq_queue.h"

int MAX_SIZE = 100;

int init_queue(SeqQueue* queue, int capacity)
{
    queue->data = (DATA*)malloc(sizeof(DATA) * capacity);
    if (queue->data == NULL)
    {
        puts("memory failed");
        return -1;
    }
    queue->front = 0;
    queue->back = 0;
    queue->capacity = capacity;
    return 0;
}

int push_queue(SeqQueue* queue, DATA data)
{
    if ((queue->back + 1) % queue->capacity == queue->front)
    {
        puts("queue is full");
        return -1;
    }
    queue->data[queue->back] = data;
    queue->back = (queue->back + 1) % queue->capacity;
    return 0;
}

int pop_queue(SeqQueue* queue, DATA* data)
{
    if (queue->front == queue->back)
    {
        puts("queue is empty");
        return -1;
    }
    *data = queue->data[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    return 0;
}

void destroy_queue(SeqQueue* queue)
{
    free(queue->data);
    queue->data = NULL;
    queue->front = 0;
    queue->back = 0;
    queue->capacity = 0;
}
