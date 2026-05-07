#include <stdio.h>

int test1()
{
	int a = 10;
	int b = 20;

	int* p1 = &a;
	int* p2 = &b;
	

	//间接访问：交换变量a,b的值 
	int temp;
	temp = *p1;
	*p1 = *p2;
	*p2 = temp;
	printf("%d, %d\n", a, b);
	

	/*
	int* temp;
	temp = p1;
	p1 = p2;
	p2 = temp;
	printf("%d, %d\n", *p1, *p2);  //20, 10
	printf("%d, %d\n", a, b);//10, 20
	*/
	return 0;
}

//函数的形式参数是指针类型，在函数内使用解引用会修改实际参数指向的空间上的数据；不解引用不修改
int test2(int* x, int* y)  //int* x = &a,  int* y = &b;
{
	//补全代码实现main函数中a,b值的交换
/*	int temp;
	temp = *x;
	*x = *y;
	*y = temp;
	*/
	
	int *temp;
	temp = x;
	x = y;
	y = temp;

	return 0;
}


int main()
{
	test1();

	int a = 10;
	int b = 20;
	test2(&a, &b);
	printf("%d, %d\n", a, b); //20, 10
	return 0;
}
