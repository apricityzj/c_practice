#include "sclist.h"

int main(int argc, char const *argv[])
{
    int r = 0;
    NODE *head = NULL;
    // 1.初始化头节点
    // int sclist_create(NODE** head,  DATA data)
    r = sclist_create(&head, 10);

   
    printf("head: %p\n", head);

    //  r = sclist_create(&head, 10);
    //  printf("r: %d\n", r);

    // 4.新增数据---因为是循环链表，所以不分头插还是尾插
    // int sclist_insert(NODE** head, DATA newData)
    // r = sclist_insert(&head, 15);
    // sclist_showAll(head);
    // r = sclist_insert(&head, 20);
    // sclist_showAll(head);

    // 6.新增数据---使用指针尾随思想实现中间插入数据--难
// 在找到数据的前方插入新数据节点
// int sclist_addMiddle2(NODE **head, DATA data, DATA newData)
    // r = sclist_addMiddle2(&head, 120, 1000);

    // 9.删除数据---删除指定数据的节点
// int sclist_deleteNode(NODE **head, DATA delData)
    r = sclist_deleteNode(&head, 10);

    // 3.遍历链表中节点上的数据
    // void sclist_showAll(NODE* head)

     printf("r: %d\n", r);
    sclist_showAll(head);


    return 0;
}
