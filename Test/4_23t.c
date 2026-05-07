#include <stdio.h>

//指针逆输出
void reverse(int *arr, int len) {
	for (int i = len - 1; i >= 0; i--) {
		int *p = &arr[i];
		printf("%d ", *p);
	}
	printf("\n");
}

//下标奇数元素和
int sum_odd(int *arr, int len) {
	int sum = 0;
	for (int i = 0; i < len; i++) {
		int *p = &arr[i];
		if (i % 2 == 1)
			sum += *p;
	}
	return sum;
}

//确认大小
void type_sizes() {
	int *p1;
	char *p2;
	double *p3;
	printf("%d, %d, %d\n", sizeof(p1), sizeof(p2), sizeof(p3));
}

// 指针输出字符
void print_char(const char *arr, int len) {
	const char *p = arr;
	for (int i = 0; i < len; i++) {
		printf("%c ", *(p + i));
	}
	printf("\n");
}

// 求平均值
double ave(int *arr, int len) {
	int sum = 0;
	for (int i = 0; i < len; i++) {
		int *p = &arr[i];
		sum += *p;
	}
	return (double)sum / len;
}


int fun1(const char *p) {
	int count = 0;
	while (p[count] != '\0') {
		count++;
	}
	return count;
}

int fun2(const char *p) {
	       int count = 0;
	       for (int i = 0; p[i] != '\0'; i++) {
		       char c = p[i];
		       if (c >= 'A' && c <= 'Z')
			       count++;
	       }
	       return count;
}

int fun3(const char *p) {
	       int count = 0;
	       for (int i = 0; p[i] != '\0'; i++) {
		       char c = p[i];
		       if (c >= '0' && c <= '9')
			       count++;
	       }
	       return count;
}

int main() {

	int arr1[] = {1, 2, 3, 4, 5};
	int len1 = sizeof(arr1) / sizeof(arr1[0]);
	printf("逆序输出");
	reverse(arr1, len1);
	printf("奇数下标和%d\n", sum_odd(arr1, len1));


	printf("指针大小");
	type_sizes();
	char arr2[] = "abcd";
	int len2 = fun1(arr2); 
	printf("字符数组输出");
	print_char(arr2, len2);

	printf("平均值%.2lf\n", ave(arr1, len1));
	char arr3[] = "aBcDe123";
	printf("字符串长度%d\n", fun1(arr3));
	printf("大写字母个数%d\n", fun2(arr3));
	printf("数字字符个数%d\n", fun3(arr3));

	return 0;
}
