#include <stdio.h>
#include <string.h>


// int main() {
// 	int arr[3][4] = {
// 		{1, 2, 3, 4},
// 		{5, 6, 7, 8},
// 		{9, 10, 11, 12}
// 	};
// 	int num, found = 0;
// 	printf("查找");
// 	scanf("%d", &num);
// 	for(int i = 0; i < 3; i++) {
// 		for(int j = 0; j < 4; j++) {
// 			if(arr[i][j] == num) {
// 				printf("%d行%d列\n", i+1, j+1);
// 				found = 1;
// 			}
// 		}
// 	}
// }


//数组统计

#include <stdio.h>


int main() {


	int arr[3][4] = {
		{1, 2, 3, 4},
		{5, 6, 7, 8},
		{9, 10, 11, 12}
	};
	int sum = 0, num = 0;
	
	// 平均值
	for(int i = 0; i < 3; i++)
		for(int j = 0; j < 4; j++) {
			sum += arr[i][j];
			num++;
		}
	printf("平均值%f\n", (float)sum/num);

	// 行最大
	for(int i = 0; i < 3; i++) {
		int max = arr[i][0];
		for(int j = 1; j < 4; j++)
			if(arr[i][j] > max) max = arr[i][j];
		printf("%d行最大值%d\n", i+1, max);
	}

	// 列最小
	for(int j = 0; j < 4; j++) {
		int min = arr[0][j];
		for(int i = 1; i < 3; i++)
			if(arr[i][j] < min) min = arr[i][j];
		printf("%d列最小值%d\n", j+1, min);
	}

}


// 3. 求每行最大值和每列最大值
/*
#include <stdio.h>
#define ROW 3
#define COL 4

int main() {
	int arr[ROW][COL] = {
		{1, 2, 3, 4},
		{5, 6, 7, 8},
		{9, 10, 11, 12}
	};
	// 每行最大值
	for(int i = 0; i < ROW; i++) {
		int max = arr[i][0];
		for(int j = 1; j < COL; j++)
			if(arr[i][j] > max) max = arr[i][j];
		printf("第%d行最大值：%d\n", i+1, max);
	}
	// 每列最大值
	for(int j = 0; j < COL; j++) {
		int max = arr[0][j];
		for(int i = 1; i < ROW; i++)
			if(arr[i][j] > max) max = arr[i][j];
		printf("第%d列最大值：%d\n", j+1, max);
	}
	return 0;
}
*/

// 主对角线元素之和
// int main() {
// 	int arr[3][3] = {
// 		{1, 2, 3},
// 		{4, 5, 6},
// 		{7, 8, 9}
// 	};
// 	int sum = 0;
// 	for(int i = 0; i < 3; i++)
// 		sum += arr[i][i];
// 	printf("主对角线元素之和%d\n", sum);
// 	return 0;
// }


// // 下三角元素之和

// int main() {
// 	int arr[3][3] = {
// 		{1, 2, 3},
// 		{4, 5, 6},
// 		{7, 8, 9}
// 	};
// 	int sum = 0;
// 	for(int i = 0; i < 3; i++)
// 		for(int j = 0; j <= i; j++)
// 			sum += arr[i][j];
// 	printf("下三角元素之和%d\n", sum);
// 	return 0;
// }


// // 字符串反转
// int main() {
// 	char str[20];
// 	printf("输入");
// 	fgets(str, sizeof(str), stdin);
// 	for(int i = strlen(str); i >= 0; i--)
// 	putchar(str[i]);
//     printf("\n");

// 	return 0;
// }


// // 判断回文
// int main() {
// 	char str[20];
// 	fgets(str, sizeof(str), stdin);
// 	int flag = 1;
// 	int len = strlen(str);

// 	for(int i = 0; i < len/2; i++) {
// 		if(str[i] != str[len-2-i]) {
// 			flag = 0;
// 			break;
// 		}
// 	}
// 	if(flag)
// 		puts("是回文");
// 	else
// 		puts("不是回文");
// 	return 0;
// }

