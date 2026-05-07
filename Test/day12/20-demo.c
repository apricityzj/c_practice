//函数指针的应用 
#include <stdio.h>

double fun1(double a, double b)
{
	printf("fun1执行了\n");
	return a+b;
}

//void fun2(void)
void fun2()
{
	printf("fun2\n");
}


int test1()
{
	double (*p1)(double , double);
	p1 = fun1;
	//使用函数名直接调用函数
	double a = fun1(11.1, 22.2);
	printf("a: %.1lf\n", a);

	//使用函数指针变量间接调用函数
   double b =(*p1)(22.2, 33.3);
   printf("b: %.1lf\n", b);

   //定义函数指针变量
   void (*p2)() = fun2;
   (*p2)();

   //高级编译器也可以这样写
   double c =  p1(44.4, 55.5);
   printf("c: %.1lf\n", c);

   p2();
	return 0;
}

//函数指针类型作为函数的形式参数使用 
int test3(double (*p)(double, double))  //实际参数给形式参数赋值： p=p1;   p=fun1;
{	
	double x = 10.1, y=20.2;
	//单独调用 
   	//(*p)(x, y);
	
	//赋值调用
	//double z = (*p)(x, y); //30.3
	//return (int)z;  //30
	
	//输出调用 
	printf("test3: %.1lf\n", (*p)(x, y));
	
	return 0;
}

//函数回调：当函数指针变量作为形式参数，在函数内间接调用其他函数的现象成为函数回调   
int main()
{
	/*
	//test1();
	double (*p1)(double, double) = fun1;
	int a = test3(p1);
	//int a = test3(fun1);
	printf("a: %d\n", a);
	*/

	int a = test3(fun1);
	printf("a: %d\n", a);
	return 0;
}
