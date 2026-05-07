#include <stdio.h>


int* findMax(int arr[][4], int row, int col) {
	int *max = &arr[0][0];
	for (int i = 0; i < row; i++) {
		for (int j = 0; j < col; j++) {
			if (arr[i][j] > *max) {
				max = &arr[i][j];
			}
		}
	}
	return max;
}



	// int i;
	// int *p;
	// int p_arr[10]; 
	// int *p_ptr_arr[10]; 
	// int (*p_arr_ptr)[10];
	// int p_func() { return 0; }
	// int* p_func_ptr() {int x = 0; return &x; }
	// int (*func_ptr)(); 


/*
指向基本类型的指针（如int *p）
指向数组的指针（如int (*p)[n]）
指向指针的指针（如int **pp）
指向函数的指针（如int (*pf)()）
作为形参
对实参的访问修改
适合传递大数据结构
可实现函数间共享数据
*/

int main() {

	int arr[3][4] = {
		{1, 5, 3, 7},
		{2, 8, 6, 4},
		{0, 9, 2, 3}
	};
	int *maxAddr = findMax(arr, 3, 4);
	printf("%d, %p\n", *maxAddr,maxAddr);
    printf("%p",arr[3][2]);

	return 0;
}
