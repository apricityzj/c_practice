//void*的使用和特点

#include <stdio.h>
#include <string.h>
int test1()
{
	int a = 10;
	double b = 20;

	int* x = &a;
	printf("*x: %d\n", *x);

	void* p;
    //void*变量存储int指针
	p = &a;

	//void*变量在解引用间接访问数据前，需要强制类型转换明确他的具体数据类型  
	printf("%d\n", *(int*)p);
	
    //void*变量存储double指针
	p = &b;
	*(double*)p = 22.2;
	printf("%lf\n", *(double*)p);

//	a = 127+10;
	a = 120;
    //void*变量存储int指针
	p = &a;
	//void*变量中真实存的是谁的指针，在强转时建议转换成谁的指针
	char* y = (char*)p;
	printf("%c, %d\n", *y, *y);
    
	int* z = (int*)p;
	printf("%d\n", *z);

	return 0;
}


//void*作为形式参数使用，即可以遍历int数组，也可以遍历double数组，任意类型的数组都可以遍历；提高了函数的通用性
void printArray(void* arr, int len, const char* type)
{
	for(int i =0; i<len; i++)
	{
		if(strcmp(type, "INT") ==0)
		{
			int* p = (int*)arr;
			printf("%d\n", p[i]);
		}
		else if(strcmp(type, "DOUBLE") == 0)
		{
			double* p = (double*)arr;
			printf("%lf\n", p[i]);
		}
	}
	printf("\n");
}


//定义函数遍历int数组，也只能遍历int数组
//void printIntArray(int arr[], int len)
void printIntArray(int* arr, int len)
{

}
//定义函数遍历double数组，也只能遍历double数组
void printDoubleArray(double* arr, int len)
{

}

int main()
{
//	test1();
//
	int a1[3] = {1, 2, 3};
	printIntArray(a1, 3);

	//printDoubleArray(a1, 3); //编译报错，因为数据类型不对应 
	
	//调用形式参数是void*类型的函数，遍历int数组
	printArray(a1, 3, "INT");
	double a2[3] = {11.1, 22.2, 33.3};
    //调用形式参数是void*类型的函数，遍历double数组
	printArray(a2, 3, "DOUBLE");
	return 0;
}
