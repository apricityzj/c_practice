//二级指针的使用 
#include <stdio.h>

int test1()
{
	int a = 10;
	int* p = &a;
	int** x;
	x = &p;

	printf("*x: %p, p: %p\n", *x, p);
	//二级指针的使用
	**x = 20;
	printf("**x: %d, a: %d\n", **x, a);

	int** y = x; 
	**y = 40;
	printf("**y: %d, a: %d\n", **y, a);
	int b = 33;
	int c = 44;
	int* arr[3] = {&a, &b, &c};
	//二级指针变量指向指针数组 
	y = arr;

	**y = 60;
	printf("**y: %d, a: %d\n", **y, a);
	//指向数组的指针可以指针运算 
	y++;
	**y = 70;
	printf("**y: %d, b: %d\n", **y, b);

}
int test2(int** a)
{
	**a = 345;
	return 0;
}

//函数的形式参数写成指针数组形式，在系统看来他仍然是二级指针类型
//等效于：int test3(int** arr)
int test3(int* arr[])
{
	**arr = 567;
}

int test4(int** a)
{
	a+=2;
	**a = 678;
}

int main()
{

	//test1();
	
	int x = 100;
	int* p = &x;
	test2(&p);
	printf("*p: %d, x: %d\n", *p, x);

	test3(&p);
	printf("*p: %d, x: %d\n", *p, x);

	int y = 200;
	int z = 300;
	int* arr[3] = {&x, &y, &z};

	test4(arr);
	printf("**arr: %d, x: %d\n", **arr, x);
	printf("**(arr+2): %d, z: %d\n", **(arr+2), z);

	//test3(x); 编译报错，函数的形式参数类型是int**, 实际参数是int, 类型不对应； 
	return 0;
}
