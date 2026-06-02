#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef int DATA;

typedef struct node {
    DATA data;           
    struct node* next;   
} NODE;



/**
 创个新节点

 返回节点地址
 */
NODE* slist_create_node(DATA newData) {
    NODE* pNew = (NODE*)malloc(sizeof(NODE));
    if (pNew == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }
    pNew->data = newData;
    pNew->next = NULL;
    return pNew;
}

/**
 *  尾部追加数据 
 *  head 指向头指针的地址 (二级指针)
 */
void slist_add_tail(NODE** head, DATA newData) {
    NODE* pNew = slist_create_node(newData);
    if (*head == NULL) {
        *head = pNew; // 链表为空，新节点即为头节点
        return;
    }
    NODE* pTemp = *head;
    // 找到当前链表的最后一个节点
    while (pTemp->next != NULL) {
        pTemp = pTemp->next;
    }
    pTemp->next = pNew;
}

/**
 *  在指定目标数据 之后插入
 * return 0 成功, -1 链表空, -2 未找到目标
 */
int slist_insert_after(NODE* head, DATA target, DATA newData) {
    // 1. 空链表检查
    if (head == NULL) {
        printf("链表为空，插入失败。\n");
        return -1;
    }

    // 2. 遍历查找目标节点
    NODE* pCurrent = head;
    while (pCurrent != NULL && pCurrent->data != target) {
        pCurrent = pCurrent->next;
    }

    // 3. 检查是否找到目标
    if (pCurrent == NULL) {
        printf("未找到目标数据 %d\n", target);
        return -2;
    }

    // 4. 执行插入操作 (先连后，再连前)
    NODE* pNew = slist_create_node(newData);
    pNew->next = pCurrent->next;
    pCurrent->next = pNew;

    return 0;
}

/**
 *  删除指定值的节点
 */
void slist_delete(NODE** head, DATA target) {
    if (*head == NULL) return;

    NODE *pCurrent = *head, *pPrev = NULL;

    // 如果头节点就是要删除的节点
    if (pCurrent->data == target) {
        *head = pCurrent->next;
        free(pCurrent);
        return;
    }

    // 寻找目标节点并记录其前驱节点
    while (pCurrent != NULL && pCurrent->data != target) {
        pPrev = pCurrent;
        pCurrent = pCurrent->next;
    }

    if (pCurrent != NULL) {
        pPrev->next = pCurrent->next;
        free(pCurrent);
    }
}

/**
 *  判空 空链表返回 1, 否则返回 0
 */
int slist_is_empty(NODE* head) {
    return head == NULL;
}

/**
 *  获取链表长度
 */
int slist_length(NODE* head) {
    int len = 0;
    NODE* pCurrent = head;
    while (pCurrent != NULL) {
        len++;
        pCurrent = pCurrent->next;
    }
    return len;
}

/**
 *  按值查找节点, 找到返回节点地址, 否则返回 NULL
 */
NODE* slist_find(NODE* head, DATA target) {
    NODE* pCurrent = head;
    while (pCurrent != NULL) {
        if (pCurrent->data == target) {
            return pCurrent;
        }
        pCurrent = pCurrent->next;
    }
    return NULL;
}

/**
 *  反转
 */
void slist_reverse(NODE** head) {
    NODE* pPrev = NULL;
    NODE* pCurrent = *head;
    NODE* pNext = NULL;

    while (pCurrent != NULL) {
        pNext = pCurrent->next;
        pCurrent->next = pPrev;
        pPrev = pCurrent;
        pCurrent = pNext;
    }

    *head = pPrev;
}

/**
 *  打印链表
 */
void slist_show(NODE* head) {
    NODE* pMove = head;
    printf("链表状态: ");
    while (pMove != NULL) {
        printf("%d -> ", pMove->data);
        pMove = pMove->next;
    }
    printf("NULL\n");
}

/**
 * 释放
 */
void slist_destroy(NODE** head) {
    NODE* pTemp;
    while (*head != NULL) {
        pTemp = *head;
        *head = (*head)->next;
        free(pTemp);
    }
    printf("链表已销毁，内存已释放。\n");
}



int main() {
    NODE* Head = NULL; // 初始

    // 尾加

    slist_add_tail(&Head, 10);
    slist_add_tail(&Head, 20);
    slist_add_tail(&Head, 30);
    slist_show(Head);

    // 中间插入
    slist_insert_after(Head, 20, 99);
    slist_show(Head);



    return 0;
}