//字符指针描述字符串和字符数组描述字符串的区别 
#include <stdio.h>

int test1()
{
	char* a = "abcde";
	/*
	a+=2;
	*a = 'S';
	*/
	*(a+2) = 'S';
	//a[2] = 'S';

	//运行报错  因为字符串常量不运行修改 
	printf("%s\n", a); //abSde   S   Sde
	return 0;
}

int test2()
{
	char a[] = "abcde";
	//a+=2; //数组名不能被赋值，编译错误 
	//*a = 'S';
	
	//*(a+2) = 'S';
	a[2] = 'S';

	printf("%s\n", a); //Sde    abSde   运行错误？  编译错误？
	return 0;
}

//字符数组或字符指针作为形式参数使用
//int test3(char arr[])  // char* arr
int test3(char* arr)
{
	arr+=2;  //arr = arr+2;
	*arr = 'S';

	printf("%s\n", arr);  //Sdef   
}

int main()
{
	//test1();
	//test2();
	
	char a[] = "abcdef";
	test3(a);

	char* b = "ABCDE";
	test3(b);

	return 0;
}
