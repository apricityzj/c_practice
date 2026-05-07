#include <stdio.h>

//void printArray2(int p[][4], int row)
void printArray2(int (*p)[4], int row)
{
	for(int i = 0; i<row; i++)
	{
		for(int j = 0; j<4; j++)
		{
			printf("%d, ", p[i][j]);
		//	printf("%d, ", *(*(p+i)+j));
		}
		printf("\n");
	}
}

int main()
{
	int arr[][4] = {1,2,3,4,5,6};
	int row = sizeof arr / sizeof arr[0];
	printArray2(arr, row);

	return 0;
}
