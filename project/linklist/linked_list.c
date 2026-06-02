#include "linked_list.h"

#include <stdio.h>
#include <stdlib.h>

// 初始化链表：head、tail 置空，size 置 0
void list_init(LinkedList *list)
{
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

// 尾插：链表为空时，新节点同时成为 head 和 tail；
// 否则挂到 tail->next，再更新 tail。O(1)
bool list_push_back(LinkedList *list, int value)
{
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        return false;
    }
    node->value = value;
    node->next = NULL;

    if (list->tail == NULL) {
        list->head = node;
        list->tail = node;
    } else {
        list->tail->next = node;
        list->tail = node;
    }

    list->size++;
    return true;
}

// 头插：新节点的 next 指向当前 head，head 前移。
// 链表为空时 tail 也指向该节点
bool list_push_front(LinkedList *list, int value)
{
    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        return false;
    }

    node->value = value;
    node->next = list->head;
    list->head = node;
    if (list->tail == NULL) {
        list->tail = node;
    }

    list->size++;
    return true;
}

// 按索引插入：index=0 转 push_front，index=size 转 push_back，
// 中间位置遍历到 index-1，插入到 prev 和 prev->next 之间
bool list_insert_at(LinkedList *list, size_t index, int value)
{
    if (index > list->size) {
        return false;
    }
    if (index == 0) {
        return list_push_front(list, value);
    }
    if (index == list->size) {
        return list_push_back(list, value);
    }

    Node *prev = list->head;
    for (size_t i = 0; i < index - 1; ++i) {
        prev = prev->next;
    }

    Node *node = (Node *)malloc(sizeof(Node));
    if (node == NULL) {
        return false;
    }

    node->value = value;
    node->next = prev->next;
    prev->next = node;
    list->size++;
    return true;
}

// 按值删除：双指针 prev/curr 遍历，找到后重连指针并 free。
// 分三种情况：删 head（无 prev）、删 tail（更新 tail）、中间节点
bool list_remove_value(LinkedList *list, int value)
{
    Node *prev = NULL;
    Node *curr = list->head;

    while (curr != NULL) {
        if (curr->value == value) {
            if (prev == NULL) {
                list->head = curr->next;
            } else {
                prev->next = curr->next;
            }

            if (curr == list->tail) {
                list->tail = prev;
            }

            free(curr);
            list->size--;
            return true;
        }

        prev = curr;
        curr = curr->next;
    }

    return false;
}

// 按值查找：遍历链表，匹配返回节点指针，否则返回 NULL。
// 注意：返回的是内部节点指针，调用方不应 free
Node *list_find(const LinkedList *list, int value)
{
    Node *curr = list->head;
    while (curr != NULL) {
        if (curr->value == value) {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

// 打印链表到标准输出，格式：[1, 2, 3] size=3
void list_print(const LinkedList *list)
{
    Node *curr = list->head;
    printf("[");
    while (curr != NULL) {
        printf("%d", curr->value);
        if (curr->next != NULL) {
            printf(", ");
        }
        curr = curr->next;
    }
    printf("] size=%zu\n", list->size);
}

// 清空链表：遍历逐个 free，先保存 next 再 free 当前节点，
// 最后重置为初始状态
void list_clear(LinkedList *list)
{
    Node *curr = list->head;
    while (curr != NULL) {
        Node *next = curr->next;
        free(curr);
        curr = next;
    }

    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}



