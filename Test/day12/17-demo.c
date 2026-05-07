//二级指针 
#include <stdio.h>

int test1()
{
	int a = 10;
	int* p = &a;
	//先定义后赋值 
	int** w; 
	w = &p;

	//定义的同时赋值 
//	int** x = &(&a);  //编译报错，不能这样写，因为常量不能取地址
	int** x = &p;

	//数据类型一直可以直接赋值
	w = x;

	//因为二级指针和指针数组等效 
	int *t[3] = {&a, &a, &a};

	int** y;
	y = t;

	return 0;
}



int main()
{
	test1();
	return 0;
}
