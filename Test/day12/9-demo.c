//数组指针的定义和初始化
#include <stdio.h>

void test1()
{
	int arr[4] = {11, 22, 33, 44};
	//定义数组指针 
	int (*p)[4];
	//给数组指针变量p赋值  
	p = &arr;
	//p = &arr[0]; //错误

	int array[2][3] = {{11, 22, 33}, {44, 55, 66}};
	//定义数组指针 
	int (*p2)[3];
	//给数组指针变量p2赋值 
	p2 = array;	
	p2 = &array[0];

	short arr2[5] = {1, 2,3,4,5};
	//定义的同时赋值 
    short (*p3)[5] = &arr2;
	
	double array2[3][2]  = {{11.1, 22.2}, {33.3, 44.4}, {55.5, 66.6}};
	//定义的同时赋值
	double (*p4)[2] = array2;
	p4 = &array2[1];  // &array2[0]

}


int main()
{
	test1();
	return 0;
}

