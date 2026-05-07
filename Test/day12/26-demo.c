//动态内存分配函数malloc
#include <stdio.h>
#include <stdlib.h>

int test1()
{
	//malloc函数在堆内存申请了2个字节的内存空间，并将首内存地址返回 
	void* p = malloc(2);
	printf("p: %p\n", p);

	char* x = (char*)p;
	*x = 'A';
	x++;
	*x = 'B';
	printf("%s, %s\n", x, (char*)p);


	short* y = (short*)p;
	*y = 34;
	printf("%hd, %p\n", *y, y);
	//y++; //?
	*(y+1) = 100;
	printf("%hd, %p\n", *y, y);

	/*
	// typedef unsigned long size_t;
	size_t  a;
	printf("%p\n", a);
	*/

	//回收堆内存---free
	//free(p);
	free(y);
	return 0;
}

int test2()
{
	int* p = (int*)malloc(sizeof(int) * 10);
	//if(p == NULL)
	if(!p)
	{
		puts("内存申请失败");
		return -1;
	}
	printf("%p\n", p);
	*p = 10;
	p[1] = 20;
	p[2] = 30;
	
	for(int i = 0; i<10;  i++)
	{
		printf("%p, %d, %d\n", p+i, *(p+i), p[i]);
	}
	return 0;
}

int main()
{
//	test1();
	test2();
	return 0;
}
