#include <stdio.h>


void test1()
{   
    char a[] = "hello world";
    char *p = a;
    p += 6;
    *p = '\0';

    printf("%s",p+1);
}

void test3()
{
    int a = 10;
    printf("%p\n\n\n", &a);

    int *p = &a;
    int **pp = &p;
    printf("%p\n%p\n%p", a, p, *(*pp+1));
    
}


int main()
{
    // // test1();
    // char* arr[20] = {"abcd", "123", "ABC"};
    // test3(arr);

    // // 数组指针和指针数组的数据类型不等效；指针数组和二级指针数据类型等效
    // char array[][20] = {"abcd", "123", "ABC"};
    // test4(array);
    // // test3(array); // 二级指针和数组指针不等效

    // char** p;
    // test5(arr);
    // test5(p);
    // test3(p); // 二级指针和指针数组的数据类型等效
    // return 0;
    int * temp;
    int temp2;
    int a = 10;
    //temp = a;
    temp2 = a;
    printf("%d,", temp2);

}

void test4(char* arr[])
{
    printf("%s\n", arr[0]);
    printf("%s\n", arr[1]);
    printf("%s\n", arr[2]);
}