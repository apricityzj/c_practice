#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct {
    char name[100];
    double score;
} Student;

typedef struct {
    char name[100];
    double price;
    int num;
} Product;


void task1(void) {
    Student students[2] = {
        {"一一一", 85.1},
        {"二二二", 92.2}
    };
    
    double ever = (students[0].score + students[1].score)/2;
    printf("学生%s 成绩%f\n", students[0].name, students[0].score);
    printf("学生%s 成绩%f\n", students[1].name, students[1].score);
    printf("平均分%f\n\n", ever);
}

void task2(void) {
    Product apple = {"苹果", 3.5, 10};
    printf("名称%s\n", apple.name);
    printf("价格%.2f 元\n", apple.price);
    printf("数量%d 个\n\n", apple.num);
}


void task3(void) {
    
    int n = 2;
    Product *arr = malloc(sizeof(Product) * n);
    
    strcpy(arr[0].name, "苹果");
    arr[0].price = 3.5;
    arr[0].num = 10;
    
    strcpy(arr[1].name, "橙子");
    arr[1].price = 4.2;
    arr[1].num = 8;

    for (int i = 0; i < n; ++i) {
        printf("%s 价格%f元 数量%d\n", arr[i].name, arr[i].price, arr[i].num);
    }
    
    int idx_max = 0;
    for (int i = 1; i < n; ++i) {
        if (arr[i].price > arr[idx_max].price) {
            idx_max = i;
        }
    }
    printf("最高价%s %f元\n", arr[idx_max].name, arr[idx_max].price);
    
    free(arr);
}


void task4(void) {

    Student students[2];
    strcpy(students[0].name, "王明");
    students[0].score = 88.0;
    
    strcpy(students[1].name, "陈芳");
    students[1].score = 95.5;
    
    printf("学生成绩\n");
    double total = 0;
    for (int i = 0; i < 2; ++i) {
        printf("%s %f\n", students[i].name, students[i].score);
        total += students[i].score;
    }
    
    printf("总分%f\n", total);
    printf("平均分%f\n", total / 2);
}

void task5(void) {

    union{
      int a;  //4b
      char b; //1b
    } data;
    data.a = 1; //0x00000001

    if(1 == data.b){ 
      printf("小端\n");
     } else {
      printf("大端\n");
     }
}


int main(void) {

    task1();
    task2();
    task3();
    task4();
    task5();
    return 0;
}
