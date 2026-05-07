//数组指针的定义和初始化
#include <stdio.h>

void test2()
{
	short a[3][2] = {{11, 22}, {33,44}, {55,66}};
	short(*p)[2];
	p = a;
	/*
	for(int i=0; i<1; i++)
	{
		//int* p = a[i];
		printf("%p, %p, %p, %p\n", a, &a[0], a[0], &a[0][0]);
		printf("%p, %p, %d, %d\n", *a, *&a[0], *a[0], *&a[0][0]);
		printf("%p, %p, %d, %d\n", *(a+0), a[0], *a[0], *&a[0][0]);
		printf("%p, %p\n", *(a+1), a[1]);
		printf("%p, %p\n", (a+1), &a[1]);
		printf("%p, %p, %p\n", *(a+1)+1, a[1]+1, &a[1][1]);
		printf("%hd, %hd, %hd\n", *(*(a+1)+1), *(a[1]+1), a[1][1]);	

	}
	*/
	for(int i = 0; i<3; i++)
	{
		for(int j = 0; j<2; j++)
		{
			//printf("%hd, ", a[i][j]);
		//	printf("%hd--%d,  ", *(*(a+i)+j), *(a[i]+j)); //指针法 
			printf("%hd--%d,  ", *(*(p+i)+j), *(p[i]+j));
		//	printf("%hd, ", p[i][j]); //下标法 
		}
		printf("\n");
	}
}


int main()
{
	test2();
	return 0;
}

