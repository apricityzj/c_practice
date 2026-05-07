#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int login() {
	char user[20], pass[20];
	printf("输入账号:");
	scanf("%s", user);
	printf("输入密码:");
	scanf("%s", pass);
	if (strcmp(user, "apri") == 0 && strcmp(pass, "666") == 0) {
		printf("登录成功！\n");
		return 1;
	} else {
		printf("密码错误\n");
		return 0;
	}
}

void game() {
	int num, guess;
    srand((unsigned)time(NULL));//设置随机种子
    num = rand() % 100;
	printf("猜数字\n");
	while (guess != num)
    {
		printf("输入");scanf("%d", &guess);
		int cmp = (guess > num) ? 1 : (guess < num ? -1 : 0);
		switch (cmp) {
			case 1:
				printf("大了\n");break;
			case -1:
				printf("小了\n");break;
			case 0:
				printf("猜对了\n");break;
		}
	}
}

//计算器
int add(int a, int b) { return a + b; }
int min(int a, int b) { return a - b; }
int mul(int a, int b) { return a * b; }
int divi(int a, int b) { return b ? a / b : 0; }

void calculate() {
	int num1, num2, result;
	char sign;
	int (*f[4])(int, int) = {add, min, mul, divi};
	printf("计算");
	scanf("%d %c %d", &num1, &sign, &num2);

	switch(sign) {
		case '+': result = f[0](num1, num2); break;
		case '-': result = f[1](num1, num2); break;
		case '*': result = f[2](num1, num2); break;
		case '/': result = f[3](num1, num2); break;
		default: break;
	}
	printf("结果%d\n", result);
}

void printInt(void* arr, int len) {
	int* p = (int*)arr;
	for (int i = 0; i < len; i++) printf("%d ", p[i]);
	printf("\n");
}
void printChar(void* arr, int len) {
	char* p = (char*)arr;
	for (int i = 0; i < len; i++) printf("%c ", p[i]);
	printf("\n");
}

void printArray(void* arr, int len, void (*p)(void*, int)) {
	if (p == printInt) {
		p((int*)arr, len);
	} else (p == printChar); {
		p((char*)arr, len);
	}
	
}



int main() {
	if (!login()) return 0;
	game();

	calculate();

	int a[5] = {5, 2, 9, 1, 7};
	char b[6] = "hello";
    printArray(a, 5, printInt);
    printArray(b, 5, printChar);

	return 0;
}
