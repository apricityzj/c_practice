//多维数组---三维数组 (了解)
#include <stdio.h>

int test1()
{
	int arr[2][2][3] = {{{1,2,3}, {4,5,6}}, {{7,8,9}, {10,11,12}}}; 
	for(int i = 0; i<2; i++)
	{
		for(int j = 0; j<2; j++)
		{
			for(int w=0; w<3; w++)
			{
				printf("%d, ", arr[i][j][w]);
			}
			printf("\n");
		}
		printf("\n");
	}
	printf("\n");

//将三维数组转换成二维数组的指针，维数降低了(降维)
	int (*p)[2][3] = arr;
	for(int i = 0; i<2; i++)
	{
		for(int j=0; j<2; j++)
		{
			for(int w = 0; w<3; w++)
			{
				printf("%d, ", *(*(*(p+i)+j)+w));
			}
		}
		printf("\n");
	}
	return 0;
}

int main()
{
	test1();
	return 0;
}

