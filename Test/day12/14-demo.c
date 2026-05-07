//指针数组最常用的是字符指针数组用字符串初始化
#include <stdio.h>

int test1()
{
	char* x = "abcd";
	char y[] = "ABC";

	//字符指针数组：字符串数组   
	//char* arr[3] = {x, y, "12345"};
	char* arr[3] = {"abcd", "ABC", "12345"};
	int len = sizeof arr / sizeof arr[0];
	for(int i = 0; i<len; i++)
	{
		printf("%s, %p\n ", arr[i], arr[i]);
	}
	printf("\n");
	return 0;
}

int test2()
{
	char arr[3][20] = {"abcd", "ABC", "1234"};
	char* b[20];
	//b = arr; //数组名不能被赋值
}

int test3(char* b[20])
{

}

//形式参数写成二维数组的形式，系统会认为他是数组指针类型；结论：数组指针和二维数组的数据类型等效
int test4(char (*c)[20])
//int test4(char c[][20])
{

}

int test5(char** d)
{

}
int main()
{
	//test1();
	char* arr[20] = {"abcd", "123", "ABC"};
	test3(arr);
	//数组指针和指针数组的数据类型不等效；指针数组和二级指针数据类型等效 
//	test4(arr);  //编译报警告，指针数组和数组指针不等效; 我们代码中函数的形式参数写的是数组指针，报错误信息却把指针数组当作二级指针看待  
	char array[][20] = {"abcd", "123", "ABC"};
	test4(array);
//	test3(array); //编译报警告：二级指针和数组指针不等效；
	char** p;
	test5(arr);
	test5(p);
	test3(p); //二级指针和指针数组的数据类型等效
	return 0;
}
