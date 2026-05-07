//指针函数：即返回指针的函数 
/*
 函数内不要返回局部变量的地址，因为函数调用完毕后，局部变量的访问权会被回收，如果再通过指针访问该变量是越界访问不合理

 解决办法：
	1. 使用static修饰局部变量，增加他的生命周期
	2. 返回堆内存地址 
   */
#include <stdio.h>
#include <stdlib.h>

//fun1这个函数就叫指针函数   
int* fun1()
{
	//int a = 10;
	/*
	//这样写虽然可以(编译不报错，运行也不报错)但是不推荐，因为是越界访问
	int* p;
	p = &a;
	printf("&a: %p, p: %p\n", &a, p);
	return p;
	*/
	//函数内不要方法局部变量的地址；因为函数调用完毕后，局部变量会被回收 ； 编译报警告，运行段错误 
	//return &a;
	
	
	//定义静态局部变量
	static int a = 10;
	int b = 20;
	a = b;
	//static int c = b;  //编译报错，静态变量产生的时机比局部变量早，不能在定义静态变量是用局部变量初始化
	return &a;
	

}

//返回堆内存的地址 
int* fun2()
{
	int b = 30;
	//调用malloc函数在堆内存申请空间；堆内存需要程序员自己调用函数释放
	int* p = malloc(sizeof(int)*1);
	*p = b;
	return p;
}


int test1()
{
	int* x = fun1();
	printf("x: %p, *x: %d\n", x, *x);


	int* y = fun2();
	printf("y: %p, *y: %d\n", y, *y);
	//释放堆内存
	free(y);
	return 0;
}


int main()
{
	test1();
	return 0;
}
