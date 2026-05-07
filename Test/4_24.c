#include <stdio.h>
#include <string.h>
#include <stdlib.h>     


int inited = 10;
int uninit;

void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

void swap2(int *a, int *b){
    int *temp = a;
    a = b;
    b = temp;
}

void strtoktest(){
    char str[] = "he;llo wo;rld";
    char *token = strtok(str, " ;");
    while(token != NULL){
        printf("%s\n", token);
        token = strtok(NULL, " ;");
    }
}


int main(){
    // // char str[] = "hello world";
    // // char a = 'hello';
    // int a = 10, b = 20; 
    // swap(&a, &b);
    // printf("%d %d\n", a, b);
    // swap2(&a, &b);
    // printf("%d %d\n", a, b);

    // int arr[] = {1, 2, 3, 4, 5};

    // arr = arr + 2; // 不能修改数组名的值
    // printf("%d\n", arr); // 输出 2

    printf("%p\n", &inited); // 输出 10
    printf("%p\n", &uninit); // 输出 0

}