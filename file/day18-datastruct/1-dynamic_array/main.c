//测试程序
#include "dynamic_array.h"

int main(int argc, char const *argv[])
{
    //1.初始化动态数组
    // DynamicArray* p =  DA_init(5);

    // int* z = NULL;
    // fun(&z);
    // printf("z: %p\n", z);

    DynamicArray* p = NULL;
    int r = 0;
    //1-2.初始化动态数组
    r = DA_init2(2,  &p);
    if(r==-1)
        return -1;


   //3.给数组中添加数据
    r = DA_add(p, 11);
    r = DA_add(p, 110);
    // r = DA_add(p, 1100);

    // r = DA_insert(p, 2, 1);
     DA_print(p);

    //5.删除指定下标处的数据
    //int DA_delete(DynamicArray* arr, int index)
    // r = DA_delete(p, 2);

    //6.修改指定下标处的元素
// int DA_update(DynamicArray* arr, int newValue, int index)
    // r = DA_update(p, 20, 2);
    //7.根据给定的数据查找数组中该数据的下标，如果没有找到返回-1
// int DA_find_index(DynamicArray* arr, int value, int* index)
    // int index = -1;
    // r = DA_find_index(p, 1100, &index);
    // printf("index: %d\n", index);

    //8.根据给定的下标返回查找到的数据
// int DA_find_data(DynamicArray* arr, int* value, int index)
    int value = 0;
    r = DA_find_data(p, &value, 2);
    printf("value: %d\n", value);

    printf("r: %d\n", r);
    // 9.遍历数组中的元素
// void DA_print(DynamicArray *arr)
    DA_print(p);

    free(p->data);
    //free谁，一般需要将谁置为空，防止野指针；
    p->data = NULL;
    free(p);
    p=NULL;

    
    


    return 0;
}
