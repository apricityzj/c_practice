#include <stdio.h>
#include <string.h>
#include "struct_demo.h"

/* ========== 1. 结构体定义（三种方式）========== */

// 方式1: 只定义类型（最常用）
struct Cat {
    int age;
    char sex;
    char type[20];
    float weight;
    char name[10];
};

// 方式2: 定义类型的同时定义结构体变量
struct Dog {
    char name[20];
    int age;
    char type[20];
} d1, d2;

// 方式3在demo中（匿名结构体）

void demo_struct_definition(void) {
    printf("===== 结构体定义 =====\n");

    struct Cat cat1;
    cat1.age = 3;
    cat1.sex = 'M';
    cat1.weight = 4.5f;
    strcpy(cat1.type, "波斯猫");
    strcpy(cat1.name, "咪咪");
    printf("Cat: name=%s, age=%d, sex=%c, type=%s, weight=%.1f\n",
           cat1.name, cat1.age, cat1.sex, cat1.type, cat1.weight);

    strcpy(d1.name, "旺财");
    d1.age = 2;
    strcpy(d1.type, "金毛");
    printf("Dog1: name=%s, age=%d, type=%s\n", d1.name, d1.age, d1.type);
}

/* ========== 2. 匿名结构体 ========== */

void demo_struct_anonymous(void) {
    printf("\n===== 匿名结构体 =====\n");

    // 匿名结构体：定义时直接声明变量
    struct {
        char name[20];
        int age;
    } a, b, c;
    (void)c;  // 演示可定义多个变量
    (void)b;

    strcpy(a.name, "匿名A");
    a.age = 10;
    printf("a: name=%s, age=%d\n", a.name, a.age);

    // 匿名结构体每次定义都是不同类型
    struct {
        int a;
        char b;
    } x;

    struct {
        int a;
        char b;
    } y;

    x.a = 10;
    x.b = 'A';
    y.a = 20;
    y.b = 'B';
    printf("x: a=%d, b=%c | y: a=%d, b=%c (不同实例互不影响)\n",
           x.a, x.b, y.a, y.b);
}

/* ========== 3. 结构体嵌套 ========== */

void demo_struct_nested(void) {
    printf("\n===== 结构体嵌套 =====\n");

    struct Person {
        int age;
        char name[20];
        // 匿名结构体作为成员
        struct {
            char name[20];
            int age;
        } animal;
    };

    struct People {
        char name[20];
        int age;
        char sex;
        struct Cat cat;   // 结构体变量作为成员
        struct Dog dog;
        struct Pig {       // 结构体定义作为成员
            int age;
            char name[20];
        } pig;
    };

    struct People p;
    strcpy(p.name, "张三");
    p.age = 25;
    p.sex = 'M';
    p.cat.age = 2;
    strcpy(p.cat.name, "小花");
    p.dog.age = 3;
    strcpy(p.dog.name, "大黄");
    p.pig.age = 1;
    strcpy(p.pig.name, "小猪");

    printf("人物: %s, %d岁, %s\n", p.name, p.age, p.sex == 'M' ? "男" : "女");
    printf("  猫: %s, %d岁\n", p.cat.name, p.cat.age);
    printf("  狗: %s, %d岁\n", p.dog.name, p.dog.age);
    printf("  猪: %s, %d岁\n", p.pig.name, p.pig.age);
}

/* ========== 4. 结构体变量初始化与成员访问 ========== */

struct Stu {
    int id;
    char name[20];
    char sex;
    float scores[3];
};

struct People {
    char name[20];
    int age;
    double scores[2];
};

void demo_struct_init_access(void) {
    printf("\n===== 结构体初始化与成员访问 =====\n");

    // 定义时初始化
    struct Stu s1 = {101, "李四", 'M', {88.5, 92.0, 76.5}};
    struct People p1 = {"王五", 20, {85.5, 90.0}};
    (void)p1;  // 演示定义时初始化

    // 先定义后初始化（逐成员赋值）
    struct Stu s2;
    s2.id = 102;
    strcpy(s2.name, "赵六");
    s2.sex = 'F';
    s2.scores[0] = 95.0f;
    s2.scores[1] = 88.0f;
    s2.scores[2] = 91.5f;

    // 部分初始化（未初始化的成员默认为0）
    struct Stu s3 = {103, {0}};  // id=103, 其余默认0
    struct People p2;
    (void)p2;  // 未初始化（值不确定）

    // . 成员访问符
    printf("s1: id=%d, name=%s, sex=%c, scores=[%.1f, %.1f, %.1f]\n",
           s1.id, s1.name, s1.sex, s1.scores[0], s1.scores[1], s1.scores[2]);
    printf("s2: id=%d, name=%s, sex=%c, scores=[%.1f, %.1f, %.1f]\n",
           s2.id, s2.name, s2.sex, s2.scores[0], s2.scores[1], s2.scores[2]);
    printf("s3(部分初始化): id=%d, name='%s', sex=%d, scores=[%.1f, %.1f, %.1f]\n",
           s3.id, s3.name, s3.sex, s3.scores[0], s3.scores[1], s3.scores[2]);
    printf("p2(未初始化-值不确定)\n");
}

/* ========== 5. 结构体指针 ========== */

void demo_struct_pointer(void) {
    printf("\n===== 结构体指针 =====\n");

    struct Stu s = {201, "孙七", 'F', {78.0, 85.5, 92.0}};
    struct Stu* ps = &s;

    // 方式1: (*指针).成员
    printf("(*ps).name = %s, (*ps).id = %d\n", (*ps).name, (*ps).id);

    // 方式2: 指针->成员（最常用）
    printf("ps->name = %s, ps->id = %d, ps->sex = %c\n",
           ps->name, ps->id, ps->sex);
    printf("ps->scores: %.1f, %.1f, %.1f\n",
           ps->scores[0], ps->scores[1], ps->scores[2]);

    // 通过指针修改
    ps->id = 999;
    strcpy(ps->name, "改名后");
    printf("修改后: id=%d, name=%s\n", s.id, s.name);
}

/* ========== 6. 结构体数组 ========== */

void demo_struct_array(void) {
    printf("\n===== 结构体数组 =====\n");

    struct Cat cats[3] = {
        {1, 'M', "英短", 3.2f, "咪咪"},
        {2, 'F', "布偶", 4.1f, "花花"},
        {0}  // 部分初始化
    };

    // 逐个赋值
    cats[2].age = 3;
    cats[2].sex = 'M';
    strcpy(cats[2].type, "橘猫");
    cats[2].weight = 5.5f;
    strcpy(cats[2].name, "胖胖");

    for (int i = 0; i < 3; i++) {
        printf("Cat[%d]: name=%s, age=%d, sex=%c, type=%s, weight=%.1f\n",
               i, cats[i].name, cats[i].age, cats[i].sex,
               cats[i].type, cats[i].weight);
    }
}

/* ========== 7. 结构体作为函数参数 ========== */

// 值传递（传结构体本身）
void print_stu_by_val(struct Stu s) {
    printf("  值传递: %s, %d岁\n", s.name, s.id);
    s.id = -1;  // 不影响实参
}

// 指针传递（传结构体地址）
void print_stu_by_ptr(const struct Stu* ps) {
    printf("  指针传递: %s, %d岁\n", ps->name, ps->id);
}

// 指针传递修改
void modify_stu(struct Stu* ps, int new_id, const char* new_name) {
    ps->id = new_id;
    strcpy(ps->name, new_name);
}

// 返回结构体
struct Stu create_stu(int id, const char* name, char sex) {
    struct Stu s;
    s.id = id;
    strcpy(s.name, name);
    s.sex = sex;
    s.scores[0] = 0;
    s.scores[1] = 0;
    s.scores[2] = 0;
    return s;
}

void demo_struct_as_param(void) {
    printf("\n===== 结构体作为函数参数 =====\n");

    struct Stu s = {301, "周八", 'M', {80, 85, 90}};
    printf("调用前: id=%d, name=%s\n", s.id, s.name);

    print_stu_by_val(s);
    printf("值传递后(不变): id=%d, name=%s\n", s.id, s.name);

    modify_stu(&s, 999, "被修改");
    printf("指针传递后(已修改): id=%d, name=%s\n", s.id, s.name);

    struct Stu new_s = create_stu(401, "新生", 'F');
    printf("函数返回结构体: id=%d, name=%s\n", new_s.id, new_s.name);
}

/* ========== 8. 结构体内存大小（对齐）========== */

void demo_struct_size(void) {
    printf("\n===== 结构体内存大小（字节对齐）=====\n");

    struct A { char c; int i; };
    struct B { char c; double d; int i; };
    struct C { char a; char b; char c; int d; };
    struct D { char c; int i; char c2; };

    printf("char(1) + int(4):  sizeof=%zu (期望5, 实际>=8)\n", sizeof(struct A));
    printf("char(1) + double(8) + int(4): sizeof=%zu (期望13)\n", sizeof(struct B));
    printf("char*3 + int(4): sizeof=%zu (期望7)\n", sizeof(struct C));
    printf("char(1) + int(4) + char(1): sizeof=%zu (期望6)\n", sizeof(struct D));
    printf("\n原因: 结构体存在字节对齐，成员按自身大小的倍数对齐。\n");
}
