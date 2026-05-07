//函数回调的应用 
#include <stdio.h>

//加法运算
double add(double a, double b)
{
	return a+b;
}

//减法运算 
double jianFa(double a, double b)
{
	return a-b;
}

//乘法
double chengfa(double a, double b)
{
	return	a*b;
}

//定义回调函数
void test1(double (*p)(double , double),  double m , double n)
{
	double x = (*p)(m, n);
	printf("x: %.1lf\n", x);
}


int main()
{
	//test1(add, 11.1, 22.2);
	//test1(jianFa, 11.1, 22.2);
	test1(chengfa, 11.1, 22.2);
	return 0;
}
