#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int lengthOfLongestSubstring(char* s);
void pointertest();
void pointerbind(int **p, int *a);
void pointerbindtest();

int main()
{   
    pointerbindtest();
    return 0;

}


//相同字符
int lengthOfLongestSubstring(char* s) {
    char seen[256] = {0};
    int size1 = strlen(s);
    int count = 0;
    
    for(int i = 0; i < size1; i++){
        unsigned char c = s[i];
        if(!seen[c]){
            seen[c] = 1;
            count++;
        }
    }
    
    for(int i = 0; i < 256; i++) if(seen[i]) putchar(i);
    printf("%d\n", count);
    return count;
}

// //插入排序
// void insertsort(int *arr, int size){
//     int str[] = {1,2,3,4,19,1,3,4};
//     int size = sizeof(str) / sizeof(str[0]);
//     //sertsort(str, size);
    

//     for(int i = 1; i < size; i++){
//         int key = arr[i];
//         int j = i - 1;
//         while(j >= 0 && arr[j] > key){
//             arr[j + 1] = arr[j];
//             j--;
//         }
//         arr[j + 1] = key;
//     }
//     for(int i = 0; i < size; i++) printf("%d ", arr[i]);
//     printf("\n");

// }
//指针
void pointertest(){
    int a = 10;
    int *p = &a;
    printf("1.%d\n", *p);
    *p = 20;
    printf("2.%d\n", a);
}

//二级指针
void pointerbind(int **p, int *a){
    *p = a;
}
void pointerbindtest(){
    int a = 10;
    int b = 20;
    int *p = &a;

    pointerbind(&p, &b);
    *p = 30;

    printf("a: %d\n", a);
    printf("b: %d\n", b);   
}

void swap(int *a){
    int *temp = *a;
    *a = 20;
    printf("swap: %d\n", temp);
}