#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// ==================== qsort 和 bsearch 演示 ====================

// 1. 整数比较函数（升序）
int cmp_int_asc(const void *a, const void *b) {
    int val_a = *(int *)a;
    int val_b = *(int *)b;
    return val_a - val_b;  // 返回值: <0 a<b, =0 a==b, >0 a>b
}

// 2. 整数比较函数（降序）
int cmp_int_desc(const void *a, const void *b) {
    int val_a = *(int *)a;
    int val_b = *(int *)b;
    return val_b - val_a;  // 反向
}

// 3. 字符串比较函数
int cmp_string(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

// 4. 结构体比较函数
struct Person {
    int id;
    char name[20];
    int age;
};

int cmp_person_by_id(const void *a, const void *b) {
    return ((struct Person *)a)->id - ((struct Person *)b)->id;
}

int cmp_person_by_age(const void *a, const void *b) {
    return ((struct Person *)a)->age - ((struct Person *)b)->age;
}

// 打印整数数组
void print_int_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// 打印字符串数组
void print_string_array(char *arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%s  ", arr[i]);
    }
    printf("\n");
}

// 打印 Person 数组
void print_person_array(struct Person arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("[ID:%d, Name:%s, Age:%d]  ", arr[i].id, arr[i].name, arr[i].age);
    }
    printf("\n");
}

int main() {
    printf("========== qsort 演示 ==========\n\n");

    // 示例 1: 整数排序（升序）
    printf("【示例1】整数排序 - 升序\n");
    int nums[] = {64, 34, 25, 12, 22, 11, 90, 88, 45, 50};
    int n = sizeof(nums) / sizeof(nums[0]);
    printf("排序前: ");
    print_int_array(nums, n);
    
    qsort(nums, n, sizeof(int), cmp_int_asc);
    printf("排序后: ");
    print_int_array(nums, n);
    printf("\n");

    // 示例 2: 整数排序（降序）
    printf("【示例2】整数排序 - 降序\n");
    int nums2[] = {64, 34, 25, 12, 22, 11, 90, 88, 45, 50};
    printf("排序前: ");
    print_int_array(nums2, n);
    
    qsort(nums2, n, sizeof(int), cmp_int_desc);
    printf("排序后: ");
    print_int_array(nums2, n);
    printf("\n");

    // 示例 3: 字符串排序
    printf("【示例3】字符串排序\n");
    char *strings[] = {"banana", "apple", "cherry", "date", "elderberry", "fig"};
    int str_count = sizeof(strings) / sizeof(strings[0]);
    printf("排序前: ");
    print_string_array(strings, str_count);
    
    qsort(strings, str_count, sizeof(char *), cmp_string);
    printf("排序后: ");
    print_string_array(strings, str_count);
    printf("\n");

    // 示例 4: 结构体按 ID 排序
    printf("【示例4】结构体排序 - 按 ID\n");
    struct Person people[] = {
        {5, "Alice", 25},
        {2, "Bob", 30},
        {8, "Charlie", 22},
        {1, "Diana", 28},
        {9, "Eve", 26}
    };
    int people_count = sizeof(people) / sizeof(people[0]);
    printf("排序前: ");
    print_person_array(people, people_count);
    
    qsort(people, people_count, sizeof(struct Person), cmp_person_by_id);
    printf("排序后: ");
    print_person_array(people, people_count);
    printf("\n");

    // 示例 5: 结构体按年龄排序
    printf("【示例5】结构体排序 - 按年龄\n");
    printf("排序前: ");
    print_person_array(people, people_count);
    
    qsort(people, people_count, sizeof(struct Person), cmp_person_by_age);
    printf("排序后: ");
    print_person_array(people, people_count);
    printf("\n");

    // ==================== bsearch 演示 ====================
    printf("\n========== bsearch 演示 ==========\n\n");

    // 注意：bsearch 需要在已排序数组上使用，且使用相同的比较函数！

    // 示例 6: 在整数数组中二分查找
    printf("【示例6】在整数数组中查找\n");
    int sorted_nums[] = {10, 25, 35, 45, 55, 65, 75, 85, 95};
    int sorted_n = sizeof(sorted_nums) / sizeof(sorted_nums[0]);
    printf("数组内容: ");
    print_int_array(sorted_nums, sorted_n);
    
    int search_values[] = {35, 50, 95, 5};
    for (int i = 0; i < 4; i++) {
        int key = search_values[i];
        int *result = (int *)bsearch(&key, sorted_nums, sorted_n, sizeof(int), cmp_int_asc);
        if (result != NULL) {
            printf("✓ 找到 %d (值为 %d)\n", key, *result);
        } else {
            printf("✗ 未找到 %d\n", key);
        }
    }
    printf("\n");

    // 示例 7: 在字符串数组中二分查找
    printf("【示例7】在字符串数组中查找\n");
    char *sorted_strings[] = {"apple", "banana", "cherry", "date", "fig"};
    int sorted_str_count = sizeof(sorted_strings) / sizeof(sorted_strings[0]);
    printf("数组内容: ");
    print_string_array(sorted_strings, sorted_str_count);
    
    const char *search_strings[] = {"cherry", "grape", "date"};
    for (int i = 0; i < 3; i++) {
        char *key = (char *)search_strings[i];
        char **result = (char **)bsearch(&key, sorted_strings, sorted_str_count, 
                                         sizeof(char *), cmp_string);
        if (result != NULL) {
            printf("✓ 找到 \"%s\"\n", *result);
        } else {
            printf("✗ 未找到 \"%s\"\n", key);
        }
    }
    printf("\n");

    // 示例 8: 在结构体数组中二分查找
    printf("【示例8】在结构体数组中查找\n");
    struct Person sorted_people[] = {
        {1, "Diana", 28},
        {2, "Bob", 30},
        {5, "Alice", 25},
        {8, "Charlie", 22},
        {9, "Eve", 26}
    };
    int sorted_people_count = sizeof(sorted_people) / sizeof(sorted_people[0]);
    printf("数组内容: ");
    print_person_array(sorted_people, sorted_people_count);
    
    int search_ids[] = {5, 3, 9};
    for (int i = 0; i < 3; i++) {
        struct Person key = {search_ids[i], "", 0};
        struct Person *result = (struct Person *)bsearch(&key, sorted_people, sorted_people_count,
                                                          sizeof(struct Person), cmp_person_by_id);
        if (result != NULL) {
            printf("✓ 找到 ID=%d: %s, Age=%d\n", result->id, result->name, result->age);
        } else {
            printf("✗ 未找到 ID=%d\n", search_ids[i]);
        }
    }
    printf("\n");

    // ==================== 关键知识点 ====================
    printf("========== 关键知识点 ==========\n");
    printf("1. qsort 原型: void qsort(void *base, size_t nmemb, size_t size,\n"
           "                        int (*compar)(const void *, const void *))\n");
    printf("   - base: 数组起址\n");
    printf("   - nmemb: 元素个数\n");
    printf("   - size: 单个元素大小（字节数）\n");
    printf("   - compar: 比较函数，返回 <0(a<b), 0(a==b), >0(a>b)\n\n");

    printf("2. bsearch 原型: void *bsearch(const void *key, const void *base,\n"
           "                               size_t nmemb, size_t size,\n"
           "                               int (*compar)(const void *, const void *))\n");
    printf("   - 返回值: 找到返回指针，未找到返回 NULL\n");
    printf("   - 前置条件: 数组必须已按相同比较函数排序！\n\n");

    printf("3. 比较函数返回值规则:\n");
    printf("   - 返回负数: 第一个参数 < 第二个参数\n");
    printf("   - 返回零: 两个参数相等\n");
    printf("   - 返回正数: 第一个参数 > 第二个参数\n\n");

    printf("4. 复杂类型的比较:\n");
    printf("   - 需要强制类型转换\n");
    printf("   - 字符串数组是 char** 类型，比较函数参数是 char* 的指针\n");

    return 0;
}
