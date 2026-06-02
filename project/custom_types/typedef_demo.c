#include <stdio.h>
#include <string.h>
#include "typedef_demo.h"

// 对基本类型起别名
typedef int Int_t;

// 对基本类型指针起别名
typedef int* IntP_t;

// 结构体
typedef struct Student {
    char name[20];
    int age;
    double score;
} Stu;

// 结构体指针别名
typedef struct Student* SP;   // SP = struct Student*
typedef Stu* StuP;            // StuP = Stu* = struct Student*

// 定义结构体的同时起别名
typedef struct A {
    int x;
    double y;
} A_t;

// 匿名结构体起别名
typedef struct {
    int w;
    int h;
    int area;
} Rect;


void demo_typedef_basic(void) {
    printf("===== typedef 基本类型 =====\n");

    int a = 10;
    Int_t b = 20;  // 等价于 int b = 20;

    printf("sizeof(int) = %zu, sizeof(Int_t) = %zu\n", sizeof(int), sizeof(Int_t));
    printf("a=%d, b=%d (Int_t 和 int 完全等价)\n", a, b);
}

/* ========== 2. typedef 指针类型 ========== */

void demo_typedef_pointer(void) {
    printf("\n===== typedef 指针类型 =====\n");

    int a = 100;
    IntP_t p = &a;  // 等价于 int* p = &a;

    printf("a = %d, &a = %p\n", a, (void*)&a);
    printf("*p = %d (通过 IntP_t 指针访问)\n", *p);

    *p = 200;
    printf("修改后 a = %d\n", a);
}

/* ========== 3. typedef 结构体 ========== */

void demo_typedef_struct(void) {
    printf("\n===== typedef 结构体 =====\n");

    // Stu 等价于 struct Student
    Stu s;
    strcpy(s.name, "张三");
    s.age = 20;
    s.score = 95.5;
    printf("Stu s: name=%s, age=%d, score=%.1f\n", s.name, s.age, s.score);

    // SP 等价于 struct Student*
    SP sp = &s;   // struct Student* sp = &s;
    printf("SP->name: %s, SP->age: %d\n", sp->name, sp->age);

    // StuP 等价于 Stu* (typedef链)
    StuP p = &s;  // Stu* p = &s;
    printf("StuP->score: %.1f\n", p->score);

    // 结构体数组
    Stu arr[3];   // 等价于 struct Student arr[3];
    arr[0] = (Stu){"李四", 21, 88.0};
    arr[1] = (Stu){"王五", 22, 92.5};
    arr[2] = (Stu){"赵六", 19, 76.0};
    printf("学生数组:\n");
    for (int i = 0; i < 3; i++) {
        printf("  [%d] %s, %d岁, %.1f分\n", i, arr[i].name, arr[i].age, arr[i].score);
    }

    // 指针数组
    SP arr2[3];   // 等价于 struct Student* arr2[3];
    arr2[0] = &s;
    arr2[1] = &arr[0];
    arr2[2] = &arr[1];
    printf("指针数组前两个: %s, %s\n", arr2[1]->name, arr2[2]->name);

    // 含typedef的结构体
    A_t a;
    a.x = 10;
    a.y = 23.4;
    printf("A_t: x=%d, y=%.1f\n", a.x, a.y);
}

/* ========== 4. typedef 匿名结构体 ========== */

void demo_typedef_anonymous(void) {
    printf("\n===== typedef 匿名结构体 =====\n");

    Rect r;
    r.w = 100;
    r.h = 50;
    r.area = r.w * r.h;
    printf("Rect: w=%d, h=%d, area=%d\n", r.w, r.h, r.area);

    Rect r2 = {30, 20, 600};  // 初始化
    printf("Rect2: w=%d, h=%d, area=%d\n", r2.w, r2.h, r2.area);
}
