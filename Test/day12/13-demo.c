//指针数组的定义和初始化
#include <stdio.h>


int test1()
{
	int* a, *b, *c, *d;
	int x=1, y=2, z=3, w=4;
	a=&x, b=&y, c=&z, d=&w;

	//int arr[2] = {11, 22};
	//定义数组---指针数组 
	int* arr[4] = {&x, b, c, d};

	/*
	//指针数组中存储的数据是地址，这个地址和其他元素的地址可以不连续 
	int q = 40;
	c =&q;
	arr[1] = c;
	*/
	printf("&w=%p, arr[3]: %p, &d: %p\n", &w, arr[3], &d);

	for(int i = 0; i<4; i++)
	{
		int* p = arr[i];
		printf("%p, %d\n", p, *p);
		printf("&arr[i]: %p\n", &arr[i]);
	}
	return 0;
}

int main()
{
	test1();
	return 0;
}
