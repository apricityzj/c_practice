#include <stdio.h>
#include <stdlib.h>
#include "node.h"

int main()
{
    List list;
    list.head = NULL;

    int number;

    printf("请输入数字（-1 结束）：\n");
    do {
        scanf("%d", &number);
        if (number != -1) {
            add(&list, number);
        }
    } while (number != -1);

    printf("链表内容：\n");
    print(&list);

    printf("请输入要查找的数字：");
    scanf("%d", &number);
    found(&list, number);

    printf("请输入要删除的数字：");
    scanf("%d", &number);
    delete(&list, number);
    printf("删除后的链表：\n");
    print(&list);

    clear(&list);
    printf("链表已清除。\n");

    return 0;
}
