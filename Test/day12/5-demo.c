#include <stdio.h>
//数组作为形式参数，本质是指针类型作为形式参数 
//指针访问数组中元素也可以写成下标法，类似数组元素的引用形式
//int fun1(double arr[], int len)
int fun1(double* arr, int len)
{
   //用指针实现偶数项元素的加倍   11.1,44.4,33.3,88.8, 55.5}
	for(int i = 0; i<len; i++)
	{
		if(i%2==1)
		{
			/*
			double* p = &arr[i];
			*p *= 2; 
			*/
			arr[i] = arr[i] * 2; // 指针访问数据的下标法----通过指针间接访问数据
		}
	}
}
int main()
{
	double arr[5] = {11.1,22.2,33.3,44.4,55.5};
	fun1(arr, 5);
	//遍历数组 
	for(int i = 0; i<5; i++)
		printf("%.1lf, ", arr[i]);
	printf("\n");
}
