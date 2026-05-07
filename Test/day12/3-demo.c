//指针变量间接访问数据
#include <stdio.h>

int test1()
{
	int x = 10;
	int* a = &x;
	*a = 20;
	printf("*a: %d, x: %d\n", *a, x);

	int arr[2]={1, 2};
	int* b = arr;
	*b = 30;
	printf("*b: %d, arr[0]: %d\n", *b, arr[0]);


	int* c = &arr[1];
	*c = 40;
	printf("*c: %d, arr[1]: %d\n", *c, arr[1]);

	char* d;
	d = "abcd";

//	*d = 'A';  //用字符串常量给字符指针变量初始化， 不能通过解引用间接存数据，可以取数据-----因为常量存储在静态存储区是只读不能修改
	printf("*d: %c\n", *d);
	printf("%s\n", d);

	char arr2[] = "abc";
	d = arr2;
	*d = 'A';
	printf("*d: %c, arr[0]: %c\n", *d, arr2[0]);
	printf("%s\n", d);

	return 0;
}


int main()
{
	test1();
	return 0;
}
