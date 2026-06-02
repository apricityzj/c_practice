#include "singlelist.h"

int main(int argc, char const *argv[])
{
    NODE *head = NULL;
    // 1.初始化头节点
    // NODE* slist_create(DATA data)

    head = slist_create(10);
    // printf("head: %p\n", head);

    // printf("head: %p, %d\n", head, head->data);
    slist_showAll(head);

    // 2.新增数据---头插法
    // int slist_addHead(NODE** head, DATA newData)

    int r;

    r = slist_addHead(&head, 11);

    // printf("head: %p\n", head);
    // printf("head: %p, %d\n", head, head->data);
    // printf("head->next: %p, %d\n", head->next, head->next->data);

    // 3.遍历链表中节点上的数据
    // void slist_showAll(NODE* head)
    slist_showAll(head);

    // 4.新增数据---尾插法
    // int slist_addTail(NODE* head, DATA newData)
    r = slist_addTail(head, 13);

    // 5.使用 "指针尾随" 思想实现尾部插入数据--稍微难
    // int slist_addTail2(NODE* head, DATA newData)
    //  r = slist_addTail2(head, 21);

    // 6.新增数据---使用指针尾随思想实现中间插入数据--难
    // int slist_addMiddle(NODE* head,DATA data,  DATA newData);
    // r = slist_addMiddle(head, 130, 200);
    // int slist_addMiddle2(NODE** head,DATA data,  DATA newData)
    // r = slist_addMiddle2(&head, 130, 220);

    // 7.查询数据---查询指定数据所在节点的地址
    //  NODE* slist_findNode(NODE* head, DATA posData)
    slist_showAll(head);

    // NODE* findNode = NULL;
    // findNode = slist_findNode(head, 130);
    // printf("findNode: %p\n", findNode);
    // 8.更新数据---修改指定数据节点上的数据如果找不到给用户提示
    // int slist_updateNode(NODE* head, DATA posData, DATA newData)
    // r = slist_updateNode(head, 11, 230);

    // 9.删除数据---删除指定数据的节点
    // int slist_deleteNode(NODE** head, DATA delData)
    r = slist_deleteNode(&head, 130);

    // 10.清空链表中所有节点
    // void slist_clear(NODE** head)
    // slist_clear(&head);

    printf("r: %d\n", r);

    slist_showAll(head);

    return 0;
}
