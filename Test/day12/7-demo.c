//指针变量指向数组，指针变量的运算 
#include <stdio.h>

//定义函数，指针变量作为形式参数，在函数内遍历数组 
void printArray(double* arr, int len)
{
	printf("arr: ");
	for(int i = 0; i<len; i++)
	{
		//printf("%.1lf, ", arr[i]);
		printf("%.1lf, ", *(arr+i));
	}
	printf("\n");
}

//不借助循环变量i,遍历数组
void printArr2(double* arr, int len)
{
	printf("arr2: ");
	double* p;
	for(p=arr; p<arr+len; p++)
	{
		printf("%.1lf, ", *p);
	}
	printf("\n");
}


int main()
{
	double arr[5] = {11.1,22.2,33.3,44.4,55.5};
	//元素引用遍历数组
	for(int i = 0; i<5; i++)
	{
		printf("%.1lf, ", arr[i]);
	}
	printf("\n");

	//指向数组的指针运算，遍历数组 
	double* p ;
	p = arr;
	for(int i =0; i<5; i++)
	{
		printf("%.1lf, ", *p);
		p++; //p=p+1;
	}
	printf("\n");

	//指向数组的指针运算，遍历数组 
	double* p2 = arr;
	for(int i = 0; i<5; i++)
	{
		printf("%.1lf, ", *(p2+i));
	}
	printf("\n");

	//数组名也可以看作指针，参与运算后遍历数组
	for(int i = 0; i<5; i++)
	{
		printf("%.1lf, ", *(arr+i));
	}
	printf("\n");

	//调用函数
	printArray(arr, 5);

	printArr2(arr, 5);
	return 0;
}
