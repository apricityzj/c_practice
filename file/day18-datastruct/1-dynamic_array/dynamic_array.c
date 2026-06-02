// 实现动态数组的增，删，改查相关函数的函数体
#include "dynamic_array.h"

// 1.初始化动态数组
DynamicArray *DA_init(int capacity)
{
    // 在堆内存申请空间
    DynamicArray *arr = (DynamicArray *)malloc(sizeof(DynamicArray));
    if (arr == NULL)
    {
        perror("malloc failed");
        return NULL;
    }
    // 给结构体的成员初始化
    arr->data = (int *)malloc(capacity * sizeof(int));
    arr->capacity = capacity;
    arr->size = 0;
    return arr;
}

// 1-2.初始化动态数组
int DA_init2(int capacity, DynamicArray **x)
{
    // 在堆内存申请空间
    DynamicArray *arr = (DynamicArray *)malloc(sizeof(DynamicArray));
    if (arr == NULL)
    {
        perror("malloc failed");
        return -1;
    }
    // 给结构体的成员初始化
    arr->data = (int *)malloc(capacity * sizeof(int));
    arr->capacity = capacity;
    arr->size = 0;
    *x = arr;
    return 0;
}

/*
//输出型参数的用法
1.形式参数是指针类型
2.函数内需要对形式参数解引用
3.函数的实际参数是取地址形式
*/
void fun(int **w)
{
    int *p = malloc(5 * sizeof(int));
    // return p;
    *w = p;
    printf("p: %p\n", p);
    return;
}

// 2.动态数组扩容
static int DA_extand(DynamicArray *arr)
{
    // 判断是否需要扩容
    if (arr->capacity > arr->size)
        // 如果容量大于实际存储元素的个数size,则无需扩容
        return -1;
    if (arr->capacity <= arr->size)
    {
        // 扩容为原来的2倍
        int *newData = (int *)realloc(arr->data, arr->capacity * 2 * sizeof(int));
        if (newData == NULL)
        {
            perror("realloc failed");
            return -1;
        }
        arr->data = newData;
        arr->capacity *= 2;
        return 0;
    }
}

// 3.给数组中添加数据
int DA_add(DynamicArray *arr, int value)
{
    // 判断容量是否要扩容
    int r = DA_extand(arr);
    if (r == 0)
        puts("扩容成功");
    // else if(r==-1)
    //     puts("空间够用，无需扩容");

    // 将数据存储到数组中
    arr->data[arr->size++] = value;
    return 0;
}

// 4.在指定下标处添加数据
int DA_insert(DynamicArray *arr, int value, int index)
{
    //判断用户指定的下标是否存在
    if(index>=arr->capacity || index < 0)
    {
        puts("invalid argument");
        return -1;
    }
    //判断扩容
    DA_extand(arr);

    //在index位置添加value
    for(int i = arr->size; i>index; i--)
    {
        arr->data[i] = arr->data[i-1];
    }
    arr->data[index] = value;
    arr->size++;
    return 0;
}

//5.删除指定下标处的数据
int DA_delete(DynamicArray* arr, int index)
{
    //判断用户指定的下标是否存在
    if(index>=arr->capacity || index < 0)
    {
        puts("invalid argument");
        return -1;
    }
    //是否考虑缩容

    //从index位置到最后一个元素向前移动
    for(int i = index; i<arr->size; i++)
    {
        arr->data[i] = arr->data[i+1];
    }
    arr->size--;
    return 0;
}

//6.修改指定下标处的元素
int DA_update(DynamicArray* arr, int newValue, int index)
{   
    //判断用户指定的下标是否存在
    if(index>=arr->capacity || index < 0)
    {
        puts("invalid argument");
        return -1;
    }
    //修改原数据为新数据
    arr->data[index] = newValue;
    return 0;
}

//7.根据给定的数据查找数组中该数据的下标，如果没有找到返回-1
int DA_find_index(DynamicArray* arr, int value, int* index)
{
    //遍历数组
    for(int i = 0; i<arr->size; i++)
    {
        if(arr->data[i] == value)
        {
            *index = i;
            return 0;
        }       
    }
    *index = -1;
    return -1;
}

//8.根据给定的下标返回查找到的数据
int DA_find_data(DynamicArray* arr, int* value, int index)
{
    //判断用户指定的下标是否存在
    if(index>=arr->size || index < 0)
    {
        puts("invalid argument");
        return -1;
    }
    //返回index处的数据
    *value = arr->data[index];
    return 0;
}

// 9.遍历数组中的元素
void DA_print(DynamicArray *arr)
{
    //如果数组没有存储数据，无需遍历
    if(arr->size == 0)
    {
        puts("数组为空，无需遍历");
        return;
    }
        
    for(int i = 0; i<arr->size; i++)
    {
        printf("%d, ", arr->data[i]);
    }
    printf("\n");
}

// 10.释放内存
void DA_free(DynamicArray *arr)
{
    free(arr->data);
    // free谁，一般需要将谁置为空，防止野指针；
    arr->data = NULL;
    free(arr);
    arr = NULL;
}
