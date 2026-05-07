#include <stdio.h>
#include <string.h>
#include <stdlib.h>


// 冒泡排序
void bubble_sort(int *arr, int n) {
	for (int i = 0; i < n-1; ++i) {
		for (int j = 0; j < n-1-i; ++j) {
			if (*(arr+j) > *(arr+j+1)) {
				int tmp = *(arr+j);
				*(arr+j) = *(arr+j+1);
				*(arr+j+1) = tmp;
			}
		}
	}
}



// 字符串
int is_upper(char ch) {
	return ch >= 'A' && ch <= 'Z';
}
int is_digit(char ch) {
	return ch >= '0' && ch <= '9';
}
int str_len(const char *p) {
	int len = 0;
	while (*(p++)) len++;
	return len;
}
int count_upper(const char *p) {
	int cnt = 0;
	while (*p) {
		if (is_upper(*p)) cnt++;
		p++;
	}
	return cnt;
}
int count_digit(const char *p) {
	int cnt = 0;
	while (*p) {
		if (is_digit(*p)) cnt++;
		p++;
	}
	return cnt;
}

// 数组转置
void transpose(int *p, int n) {
	for (int i = 0; i < n; ++i) {
		for (int j = i+1; j < n; ++j) {
			int tmp = *(p + i*n + j);
			*(p + i*n + j) = *(p + j*n + i);
			*(p + j*n + i) = tmp;
		}
	}
}

//统计上三角0的数量
int count_upper_zero(int *p, int n) {
	int cnt = 0;
	for (int i = 0; i < n; ++i) {
		for (int j = i; j < n; ++j) {
			if (*(p + i*n + j) == 0) cnt++;
		}
	}
	return cnt;
}

// 数组查找
int array_find(int *arr, int len, int val) {
	for (int i = 0; i < len; ++i) {
		if (*(arr + i) == val) return i;
	}
	return -1;
}

int main() {
	// 冒泡
	int a[5] = {5, 2, 4, 1, 3};
	bubble_sort(a, 5);
	printf("排序后: ");
	for (int i = 0; i < 5; ++i) printf("%d ", a[i]);
	printf("\n");

	// 字符串
	char s[] = "A000bC123XyZ";
	printf("长度%d\n", str_len(s));
	printf("大写%d\n", count_upper(s));
	printf("数字%d\n", count_digit(s));

	// 数组转置
	int b[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
	transpose((int*)b, 3);
	printf("转置后\n");
	for (int i = 0; i < 3; ++i) {
		for (int j = 0; j < 3; ++j) printf("%d ", b[i][j]);
		printf("\n");
	}

	// 上三角0数量
	int c[3][3] = {{0,1,0},
					{0,0,2},
					{0,0,0}};
	printf("上三角0的数量%d\n", count_upper_zero((int*)c, 3));

	//数组查找
	int arr2[5];
	for (int i = 0; i < 5; ++i) arr2[i] = i * 2;
	printf("查找4%d\n", array_find(arr2, 5, 4));
	printf("查找7%d\n", array_find(arr2, 5, 7));

	return 0;
}
