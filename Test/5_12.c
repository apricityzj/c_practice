#include <stdio.h>



int jiecheng(int n){
    if(n == 0 || n == 1){
        return 1;
    }
    return n * jiecheng(n - 1);
}

int main(){
    int n = 0;
    puts("Enter a number:");
    scanf("%d", &n);
    printf("You entered: %d\n", n);
    int fnl = jiecheng(n);
    printf("Factorial: %d\n", fnl);

    return 0;
    
}
