#include <stdio.h>

// 计算n的阶乘
int fun(int n);


int main()
{
    double x;
    scanf("%lf",&x);
    double y = fun(x);
    printf("%lf",y);
    return 0;
}


int fun(int n){
    if (n == 1 || n == 0)
        return 1;
    else
        return fun(n-1) * n;
}