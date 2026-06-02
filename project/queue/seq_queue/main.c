#include"seq_queue.h"


int main(){
SeqQueue queue = {0};

init_queue(&queue, 4);

push_queue(&queue, 1);
push_queue(&queue, 2);
push_queue(&queue, 3);
DATA data;
pop_queue(&queue, &data);
printf("%d\n", data);
pop_queue(&queue, &data);
printf("%d\n", data);
pop_queue(&queue, &data);
printf("%d\n", data);

destroy_queue(&queue);
return 0;

}