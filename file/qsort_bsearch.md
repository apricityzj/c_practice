# qsort 和 bsearch 详解

## 1. qsort - 快速排序函数

### 函数原型
```c
#include <stdlib.h>

void qsort(void *base,      // 数组首地址
           size_t nmemb,    // 元素个数
           size_t size,     // 单个元素大小（字节）
           int (*compar)(const void *, const void *));  // 比较函数指针
```

### 工作原理
- 使用快速排序算法实现
- 时间复杂度：O(n log n) 平均，O(n²) 最坏
- 空间复杂度：O(log n)

### 比较函数要求
比较函数返回值规则：
- **返回负数**：第一个参数 < 第二个参数（升序）
- **返回 0**：两个参数相等
- **返回正数**：第一个参数 > 第二个参数

```c
// 升序比较
int compare_asc(const void *a, const void *b) {
    int val_a = *(int *)a;
    int val_b = *(int *)b;
    return val_a - val_b;
}

// 降序比较
int compare_desc(const void *a, const void *b) {
    int val_a = *(int *)a;
    int val_b = *(int *)b;
    return val_b - val_a;  // 反向
}
```

### 使用示例

#### 整数数组排序
```c
int arr[] = {64, 34, 25, 12, 22, 11, 90};
int n = sizeof(arr) / sizeof(arr[0]);

qsort(arr, n, sizeof(int), compare_asc);
```

#### 字符串数组排序
```c
char *strings[] = {"banana", "apple", "cherry", "date"};
int n = 4;

// 对指针数组排序
qsort(strings, n, sizeof(char *), compare_string);

int compare_string(const void *a, const void *b) {
    return strcmp(*(const char **)a, *(const char **)b);
}
```

#### 结构体排序
```c
struct Person {
    int id;
    char name[20];
    int age;
};

struct Person people[] = {
    {5, "Alice", 25},
    {2, "Bob", 30},
    {8, "Charlie", 22}
};
int n = 3;

// 按 ID 排序
qsort(people, n, sizeof(struct Person), compare_person_by_id);

int compare_person_by_id(const void *a, const void *b) {
    return ((struct Person *)a)->id - ((struct Person *)b)->id;
}

// 按年龄排序
qsort(people, n, sizeof(struct Person), compare_person_by_age);

int compare_person_by_age(const void *a, const void *b) {
    return ((struct Person *)a)->age - ((struct Person *)b)->age;
}
```

---

## 2. bsearch - 二分查找函数

### 函数原型
```c
#include <stdlib.h>

void *bsearch(const void *key,   // 查找的键值
              const void *base,  // 数组首地址
              size_t nmemb,      // 元素个数
              size_t size,       // 单个元素大小
              int (*compar)(const void *, const void *));  // 比较函数
```

### 返回值
- **非 NULL**：找到元素，返回指向该元素的指针
- **NULL**：未找到元素

### 时间复杂度
- O(log n)

### 关键前提条件
⚠️ **数组必须已按相同的比较函数排序！** 这是使用 bsearch 的前提。

### 使用示例

#### 在整数数组中查找
```c
int sorted_arr[] = {10, 25, 35, 45, 55, 65, 75, 85, 95};
int n = 9;
int key = 35;

int *result = (int *)bsearch(&key, sorted_arr, n, sizeof(int), compare_int);
if (result != NULL) {
    printf("找到: %d\n", *result);
} else {
    printf("未找到\n");
}
```

#### 在字符串数组中查找
```c
char *sorted_strings[] = {"apple", "banana", "cherry", "date", "fig"};
int n = 5;
const char *key = "cherry";

char **result = (char **)bsearch(&key, sorted_strings, n, sizeof(char *), compare_string);
if (result != NULL) {
    printf("找到: %s\n", *result);
} else {
    printf("未找到\n");
}
```

#### 在结构体数组中查找
```c
struct Person sorted_people[] = {
    {1, "Diana", 28},
    {2, "Bob", 30},
    {5, "Alice", 25},
    {8, "Charlie", 22},
    {9, "Eve", 26}
};
int n = 5;

struct Person key = {5, "", 0};  // 只需要填充查找键（ID）

struct Person *result = (struct Person *)bsearch(&key, sorted_people, n, 
                                                  sizeof(struct Person), 
                                                  compare_person_by_id);
if (result != NULL) {
    printf("找到: ID=%d, Name=%s\n", result->id, result->name);
} else {
    printf("未找到\n");
}
```

---

## 3. 常见陷阱与注意事项

### ⚠️ 陷阱 1：bsearch 前未排序
```c
int arr[] = {64, 34, 25, 12, 22};  // 未排序！
int key = 25;

// ❌ 错误：可能找不到存在的元素
int *result = bsearch(&key, arr, 5, sizeof(int), compare_int);
```

### ✅ 正确做法
```c
int arr[] = {64, 34, 25, 12, 22};
qsort(arr, 5, sizeof(int), compare_int);  // 先排序

int key = 25;
int *result = bsearch(&key, arr, 5, sizeof(int), compare_int);
```

### ⚠️ 陷阱 2：字符串数组的指针问题
```c
// ❌ 错误
char *strings[] = {"banana", "apple", "cherry"};
const char *key = "apple";
// 直接用 &key 是错误的！
bsearch(&key, strings, 3, sizeof(char *), compare_string);

// ✅ 正确
char **result = (char **)bsearch(&key, strings, 3, sizeof(char *), compare_string);
```

### ⚠️ 陷阱 3：比较函数的一致性
```c
int arr[] = {1, 3, 5, 7, 9};
qsort(arr, 5, sizeof(int), compare_asc);   // 升序排序

int key = 5;
// ❌ 错误：混用不同的比较函数
int *result = bsearch(&key, arr, 5, sizeof(int), compare_desc);

// ✅ 正确：使用相同的比较函数
int *result = bsearch(&key, arr, 5, sizeof(int), compare_asc);
```

---

## 4. qsort vs 其他排序方法

| 特性 | qsort | 其他方法 |
|------|-------|---------|
| 时间复杂度 | O(n log n) 平均 | 因算法而异 |
| 空间复杂度 | O(log n) | 因算法而异 |
| 适用范围 | 任意类型、任意大小 | 有限制 |
| 灵活性 | 极高（自定义比较） | 差 |
| 标准库 | ✓ 通用标准 | ✗ |

---

## 5. 性能建议

### 何时使用 qsort
- ✓ 需要排序任意类型的数组
- ✓ 对排序算法没有特殊要求
- ✓ 代码要求通用性和可维护性

### 何时使用 bsearch
- ✓ 频繁在已排序的大数组中查找
- ✓ 需要高效查询（O(log n)）
- ✓ 排序后稳定不变

### 何时不用
- ✗ bsearch：数组未排序或经常改变
- ✗ qsort：对排序稳定性有特殊要求（考虑 mergesort）

---

## 6. 完整示例程序

见 `qsort_bsearch.c` - 包含 8 个详细的演示示例
