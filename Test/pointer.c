#include <stdio.h>
#include <stdlib.h>


//指针应用场景
//函数返回多个值
void swap(int *a, int *b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

//偶数项加倍
void doubleEven(double *arr, int len){
    for(int i = 0; i < len; i++){
        if(i % 2 != 0){
        arr[i] *= 2;
        }
    }
    for(int i = 0; i < len; i++){
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

//
void test1(){   
    int *a;
    int i;
    int num;

    scanf("%d", &num);
    a = malloc(num * sizeof(int));
    for(i = 0; i < num; i++){
        scanf("%d", &a[i]);
    }

    for(i = num - 1; i >= 0; i--){
        printf("%d ", a[i]);
    }

    free(a);

}

void printArray(double *arr, int len){
    printf("arr: ");
    for(int i = 0; i < len; i++){
        printf("%.2f ", arr[i]);
    }
    printf("\n");

}   

int main(){
    double arr[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    doubleEven(arr, 5);

    for(int i = 0; i <5; i++){
        printf("%.1lf ",arr[i]);
    }
    
}

