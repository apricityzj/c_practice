#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// int main(void) {
// 	//查找元素
// 	int a[10];
// 	int dst;
// 	int idx = -1;

// 	printf("输入\n");

// 	for (int i = 0; i < 10; i++) {
// 		scanf("%d", &a[i]);
// 	}
// 	printf("查找");
// 	scanf("%d", &dst);

// 	for (int i = 0; i < 10; i++) {
// 		if (a[i] == dst) {
// 			idx = i;	
// 		}
// 	}
// 	printf("%d\n", idx);
// 	return 0;
// }



/*10个学生成绩统计 */
// int main(void) {
// 	int score[10];
// 	int fail_count = 0;
// 	int max_idx = 0;
// 	int min_idx = 0;
// 	int sum = 0;

// 	printf("输入");
// 	for (int i = 0; i < 10; i++) {
// 		scanf("%d", &score[i]);
// 	}

// 	printf("不及格\n");
// 	for (int i = 0; i < 10; i++) {
// 		if (score[i] < 60) {
// 			printf("成绩=%d号码=%d\n", score[i],i );
// 			fail_count++;
// 		}

// 		if (score[i] > score[max_idx]) {
// 			max_idx = i;
// 		}
// 		if (score[i] < score[min_idx]) {
// 			min_idx = i;
// 		}

// 		sum += score[i];
// 	}

// 	printf("%d\n", fail_count);
// 	printf("最高%d\n", max_idx);
// 	printf("最低	%d\n", min_idx);
// 	printf("总成绩%d\n", sum);
// 	printf("平均%f\n", sum / 10.0);
// 	return 0;
// }

//去重
int main(void) {
	int n = 8, m = 0;
	int a[8] = {1, 3, 6, 2, 3, 3, 4, 4}, b[8] = {0};
	


	for (int i = 0; i < n; i++) {
		int f = 0;
		for (int j = 0; j < m; j++)
			if (a[i] == b[j]) { f = 1; break; }
		if (!f) b[m++] = a[i];
	}
	for (int i = 0; i < m; i++)
		printf("%d ", b[i]);
	return 0;
}

/* main5: 判断回文数组 */
// int main(void) {
// 	int n, a[100], flag = 1;
// 	scanf("%d", &n);
// 	for (int i = 0; i < n; i++)
// 		scanf("%d", &a[i]);
// 	for (int i = 0; i < n / 2; i++)
// 		if (a[i] != a[n - 1 - i]) { flag = 0; break; }
// 	printf(flag ? "yes\n" : "no\n");
// 	return 0;
// }

/* main6: 统计重复数据（有重复的元素个数） */
// int main(void) {
// 	int n, a[100], count = 0;
// 	scanf("%d", &n);
// 	for (int i = 0; i < n; i++)
// 		scanf("%d", &a[i]);
// 	for (int i = 0; i < n; i++)
// 		for (int j = i + 1; j < n; j++)
// 			if (a[i] == a[j]) { count++; break; }
// 	printf("%d\n", count);
// 	return 0;
// }

// //相邻求和
// int main(void) {
// 	int n;
// 	scanf("%d", &n);
// 	int *x = (int *)malloc(n * sizeof(int));

// 		for (int i = 0; i < n; i++)
// 			scanf("%d", &x[i]);
// 		for (int i = 0; i < n - 1; i++)
// 			printf("%d ", x[i] + x[i + 1]);


// 	free(x);

// 	return 0;
// }


