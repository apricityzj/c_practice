#ifndef __SINGLELIST_H
#define __SINGLELIST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//单向链表节点的结构体
typedef struct student
{
    char name[20];
    int age;

} Stu;

typedef int DATA;

struct node
{
    //数据域
    DATA data;
    //指针域
    struct node* next;
};

//类型重命名
typedef struct node NODE;

//1.初始化头节点
NODE* slist_create(DATA data);
//1-2: 初始化头节点
int slist_create2(DATA data, NODE** node);

//2.新增数据---头插法
int slist_addHead(NODE** head, DATA newData);

//3.遍历链表中节点上的数据
void slist_showAll(NODE* head);

//4.新增数据---尾插法
int slist_addTail(NODE* head, DATA newData);

//5.使用 "指针尾随" 思想实现尾部插入数据--稍微难
int slist_addTail2(NODE* head, DATA newData);

//6.新增数据---使用指针尾随思想实现中间插入数据--难
//在找到数据的前方插入新数据节点
int slist_addMiddle2(NODE** head,DATA data,  DATA newData);

//6-2:在找到数据的后方插入新数据节点
int slist_addMiddle(NODE* head,DATA data,  DATA newData);

//7.查询数据---查询指定数据所在节点的地址
NODE* slist_findNode(NODE* head, DATA posData);

//8.更新数据---修改指定数据节点上的数据如果找不到给用户提示
int slist_updateNode(NODE* head, DATA posData, DATA newData);

//9.删除数据---删除指定数据的节点
int slist_deleteNode(NODE** head, DATA delData);

//10.清空链表中所有节点
void slist_clear(NODE** head);

/*
1. 预习循环链表的创建，增删改查节点，销毁
2. 预习双向链表的创建，增删改查节点，销毁
*/

#endif