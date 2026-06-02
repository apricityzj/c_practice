#include <stdio.h>
#include <string.h>
#include <locale.h>



int main()
{
    setlocale(LC_ALL, "zh_CN.UTF-8");
    test();
    return 0;
}


//test；基本类型如何转字符串，字符串如何转基本类型
