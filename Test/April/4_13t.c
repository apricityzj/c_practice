#include <stdio.h>

int main(void) {
    int i = 0;
    int x;
    int a;
    int x2 = 0;

    printf("不是7的倍数数\n");
    for (int x = 1; x <= 100; x++) {
        if (x % 7 != 0) {
            printf("%d ", x);
            i++;
        }
    }
    printf("共%d\n", i);

    printf("乘法表\n");
    for (int i = 1; i <= 9; i++) {
        for (int j = 1; j <= i; j++) {
            printf("%d*%d=%d\t", j, i, i * j);
        }
        printf("\n");
    }
    printf("\n");

    for (int x = 0; x <= 20; x++) {
        for (int y = 0; y <= 33; y++) {
            int z = 100 - x - y;
            if (z % 3 == 0 && x * 5 + y * 3 + z / 3 == 100) {
                printf("公鸡%d, 母鸡%d, 小鸡%d\n", x, y, z);
            }
        }
    }
    printf("\n");

    printf("水仙花\n");
    for (int x = 100; x <= 999; x++) {
        int a = x % 10;
        int b = x / 10 % 10;
        int c = x / 100;
        if (a * a * a + b * b * b + c * c * c == x) {
            printf("%d ", x);
        }
    }


    printf("\n判断回文数\n");
    scanf("%d", &x);

    a = x;
    while (a != 0) {
        x2 = x2 * 10 + a % 10;
        a = a / 10;
    }

    if (x == x2) {
        printf("是回文数\n");
    } else {
        printf("不是回文数\n");
    }

    return 0;
}
