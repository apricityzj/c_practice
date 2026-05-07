#include <stdio.h>
#include "node.h"


// typedef struct _node{
//     int data;
//     struct _node *next;
// }Node;


int main()
{

    while(pcurrent != NULL)
    {
        pnode_init();
        printf("%d ", pcurrent->data);
        pcurrent = pcurrent->next;
    }
     
}