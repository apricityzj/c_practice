//函数指针变量的定义和初始化
#include <stdio.h>

double fun1(double a, int b)
{
	return a+b;
}

int fun2()
{
	
	return 10;
}

int test1()
{
	//定义了函数指针变量p
	//double (*p)(double a, int b);	
	double (*p)(double, int);
	p = fun1;

	int (*w)();
	//w = fun1;  编译报警告，因为fun1的返回值类型和w的返回值类型不同，并且fun1的形式参数列表和w的形式参数列表不同；
	w = fun2;

	//定义的同时赋值
	double (*z)(double, int) = fun1;

	//数据类型对应的两个变量可以互相赋值
	z = p;

	return 0;
}

int main()
{
	test1();
	return 0;
}
