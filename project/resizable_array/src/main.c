#include <stdio.h>
#include "resizable_array.h"

int main(void) {
    //创建数组
    Array a = array_create(50);
    printf("%d\n",array_size(&a));
    // 赋值
    *array_at(&a, 0) = 10;
    printf("%d\n",*array_at(&a, 0));
    // 扩容
    array_inflate(&a,10);
    printf("%d", array_size(&a));
    
    int num;
    int cnt = 0;
    return 0;
}
