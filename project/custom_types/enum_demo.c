#include <stdio.h>
#include "enum_demo.h"


enum Color {
    RED, GREEN, BLUE, WHITE, BLACK
};


enum Status {
    IDLE = 0,
    RUNNING = 10,
    PAUSED = 20,
    STOPPED = 30,
    ERROR = 40
};

/* ========== 1. 枚举基本使用 ========== */

void demo_enum_basic(void) {
    printf("===== 枚举基本使用 =====\n");

    // 定义同时赋值
    enum Color c1 = RED;
    printf("c1 = RED = %d\n", c1);

    // 先定义后赋值
    enum Color c2;
    c2 = BLUE;
    printf("c2 = BLUE = %d\n", c2);

    // 枚举变量互赋值
    c1 = c2;
    printf("c1 = c2 = %d\n", c1);

    // 未初始化的枚举变量（值不确定）
    enum Color c3;
    printf("c3(未初始化): %d (不确定)\n", c3);
}

/* ========== 2. 枚举自定义值 ========== */

void demo_enum_custom_value(void) {
    printf("\n===== 枚举自定义值 =====\n");

    // GREEN=11, 后续递增; WHITE=20, 后续递增
    enum CustomColor {
        RED2,        // 0 (默认从0开始)
        GREEN2 = 11, // 11
        BLUE2,       // 12
        WHITE2 = 20, // 20
        BLACK2,      // 21
        YELLOW2      // 22
    };

    printf("RED2=%d, GREEN2=%d, BLUE2=%d, WHITE2=%d, BLACK2=%d, YELLOW2=%d\n",
           RED2, GREEN2, BLUE2, WHITE2, BLACK2, YELLOW2);
}

/* ========== 3. 枚举指针与数组 ========== */

void demo_enum_pointer_array(void) {
    printf("\n===== 枚举指针与数组 =====\n");

    enum Color c = BLUE;
    enum Color* cp = &c;
    printf("*cp = %d (BLUE)\n", *cp);

    // 枚举数组
    enum Color arr[4] = {RED, BLUE, WHITE, BLACK};
    for (int i = 0; i < 4; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    arr[0] = GREEN;
    printf("修改后 arr[0]=%d, *(arr+0)=%d\n", arr[0], *(arr + 0));
}

/* ========== 4. 枚举作为函数参数/返回值 ========== */

// 枚举作为参数和返回指针
enum Color* get_color_ptr(enum Color c1, enum Color* cp) {
    printf("  参数 c1 = %d\n", c1);
    printf("  参数 *cp = %d\n", *cp);

    enum Color arr[4] = {RED, BLUE, WHITE, BLACK};
    arr[0] = WHITE;
    printf("  arr[0]=%d, *(arr+0)=%d\n", arr[0], *(arr + 0));
    return cp;  // 返回指针
}

void demo_enum_as_param(void) {
    printf("\n===== 枚举作为函数参数和返回值 =====\n");

    enum Color c = RED;
    enum Color* p = get_color_ptr(c, &c);
    printf("返回 *p = %d, c = %d\n", *p, c);
}

/* ========== 5. 枚举在switch中使用 ========== */

void print_color(enum Color c) {
    switch (c) {
        case RED:    printf("  红色 (RED)\n");     break;
        case GREEN:  printf("  绿色 (GREEN)\n");   break;
        case BLUE:   printf("  蓝色 (BLUE)\n");    break;
        case WHITE:  printf("  白色 (WHITE)\n");   break;
        case BLACK:  printf("  黑色 (BLACK)\n");   break;
        default:     printf("  未知颜色\n");        break;
    }
}

void demo_enum_switch(void) {
    printf("\n===== 枚举在switch中的使用 =====\n");

    enum Color c = RED;
    print_color(c);        // 用变量
    print_color(GREEN);    // 直接用枚举常量
    print_color(BLACK);
    print_color(999);      // 超出枚举范围
}
