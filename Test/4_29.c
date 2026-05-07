#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// void test1()
// {
//     int a[5][5];
//     int(*p)[4];
//     p = a;
//     printf("%p,%d\n", &p[4][2] - &a[4][2], &p[4][2] - &a[4][2]);

// }

void test2()
{
    // int a = 10, b = 20;
    // int *p1 = &a , *p2 = &b;


    // printf("a = %p, b = %p\n", p1, p2);
    // p2++;
    // printf("a = %p, b = %p\n", p1, p2);

    // *p2 = 30;

    // printf("a = %d, b = %d\n", a, b);
    // printf("a = %p, b = %p\n", p1, p2);
    double b = 20;
    int a = 10;
    double *p3;
    int *p1 = &a;
    double *p2 = &b;
    p2 = p3;
    
    printf("a = %p, b = %p\n", p1, p2);
}

void test3()
{
    char *p = (char *)malloc(100);
    char *str = NULL;
    str = p;
    if (str != NULL) {
        strcpy(str, "hello world");
        printf("%s\n", str);
        free(str); 
        str = NULL; 
    }
}

void test4(char* a)
{
    printf("%d\n", sizeof(a));
}
void test5(char arr[]) {
    printf("%d\n", sizeof(arr));
}

int main()
{
    char arr[] = "abcd";
    char *p = arr;
    printf("%d ", sizeof(arr));
    printf("%d \n", sizeof(p));

    test4(arr);
    test5(arr);
    return 0;
    
}



