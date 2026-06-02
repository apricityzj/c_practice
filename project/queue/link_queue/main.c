#include "link_queue.h"

int main(){
    LinkQueue queue;
    DATA data;
    queueInit(&queue);
    queuePush(&queue, 1);
    queuePush(&queue, 2);
    queuePush(&queue, 3);

    queuePop(&queue, &data);
    printf("pop data: %d\n", data);
    queuePop(&queue, &data);
    printf("pop data: %d\n", data);
    queuePop(&queue, &data);
    printf("pop data: %d\n", data);
    queuePop(&queue, &data);
    printf("pop data: %d\n", data);

    
    return 0;


}