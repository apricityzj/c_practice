//实现动态数组的增，删，改查相关函数的声明

#ifndef __DYNAMIC_ARRAY_H
#define __DYNAMIC_ARRAY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//定义动态数组结构体
typedef struct
{
    //指向堆内存的首地址，存储数据
    int* data;
    //数组的总容量
    int capacity;
    //数组中实际存储元素的个数
    int size;
} DynamicArray;

//1.初始化动态数组
extern DynamicArray* DA_init(int capacity);

void fun(int** w);

//1-2.初始化动态数组
int DA_init2(int capacity,  DynamicArray** x);

//2.动态数组扩容
static int DA_extand(DynamicArray* arr);

//3.给数组中添加数据
int DA_add(DynamicArray* arr, int value);

//4.在指定下标处添加数据
int DA_insert(DynamicArray* arr, int value, int index);

//5.删除指定下标处的数据
int DA_delete(DynamicArray* arr, int index);

//6.修改指定下标处的元素
int DA_update(DynamicArray* arr, int newValue, int index);

//7.根据给定的数据查找数组中该数据的下标，如果没有找到返回-1
int DA_find_index(DynamicArray* arr, int value, int* index);

//8.根据给定的下标返回查找到的数据
int DA_find_data(DynamicArray* arr, int* value, int index);

//9.遍历数组中的元素
void  DA_print(DynamicArray* arr);

//10.释放内存
void DA_free(DynamicArray* arr);

#endif