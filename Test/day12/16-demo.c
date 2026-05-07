//字符指针描述字符串和字符数组描述字符串的区别 
#include <stdio.h>
/*
 数组指针和二维数组等效
 指针数组和二级指针等效
   */

int test1(char* arr[])
{
	
}

int test2(char** arr)
{

}

int test3(char arr[][20])
{

}
int test4(char (*arr)[20])
{
	/*
	*arr[i] = ?
	arr[i] = ?
	*(arr+i) = ?
	arr[i][j] = ?
	*(*(arr+i)+j) = ?
	*/
}

int main()
{
	//test1(?);
	//test2(?);
	//test3(?);
	//test4(?);
	return 0;
}
