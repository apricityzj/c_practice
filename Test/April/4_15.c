#include <stdio.h>
#include <stdlib.h>


//排序
void s(int a[], int len1);


int main(){
    int lenth;
    scanf("%d", &lenth);
    int x[lenth];
    for(int i = 0; i < lenth; i++){
        scanf("%d", &x[i]);
    }
    int len = sizeof(x) / sizeof(x[0]);
    s(x, len);
}


void s(int a[], int len1){
    for(int i = 0; i < len1; i++){
        for(int j = 0; j < len1  - i; j++){
            if(a[j] > a[j + 1]){
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
        printf("%d ", a[i]);   
    }
}