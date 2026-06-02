#include <stdio.h>    // printf()
#include <time.h>     // clock(), time(), ctime(), difftime()
#include <unistd.h>   // sleep()
#include <stdlib.h>   // atexit()
#include <ctype.h>    // toupper(), tolower()


// 示例 1: atexit() - 程序退出回调
void work1() {
    printf("work1\n");
}

void work2() {
    printf("work2\n");
}

void work3() {
    printf("work3\n");
}


//函数：         int atexit(void (*func)(void));  // 返回值：0=成功，非0=失败
//头文件：       #include <stdlib.h>
// 实际应用场景：嵌入式开发：在程序退出前，确保 PWM 输出关闭、电机停止或传感器断电，避免硬件损坏或安全隐患。
void demo_atexit() {

    printf("\n注册三个回调函数，程序结束时按后进先出顺序执行\n");
    
    atexit(work3);      // 第3个注册，最后执行
    atexit(work2);   // 第2个注册，第2执行
    atexit(work1); // 第1个注册，第1执行
    
    printf("\n主程序运行\n");
}
// 示例 2: clock() - 获取当前 CPU 时间
void demo_clock() {
    printf("\n===== clock() =====\n");
    printf("测试CPU处理时间（不包含sleep）\n\n");
    
    clock_t start = clock(); //clock_t	时间类型（整数）
    printf("开始计时...\n");
    // 模拟 CPU 密集操作
    long sum = 0;
    for (long i = 0; i < 10000000; i++) {
        sum ++;
    }
    clock_t end = clock();

    double cpu_time = (double)(end - start) / CLOCKS_PER_SEC;
    
    printf("CPU计算完成，计算次数: %ld\n", sum);
    printf("CPU 处理时间: %.6f 秒\n", cpu_time);
    printf("(注: 此时间不包含后续的 sleep)\n");
}

// 示例 3: difftime() - 计算时间差  time() - 获取墙钟（真实）时间
void demo_difftime() {
    printf("\n===== difftime() =====\n");
    printf("测试墙钟时间（从开始到结束的实际经过时间，包括所有等待）\n\n");
    
    time_t start = time(NULL);
    //ctime(&start)将时间转换为可读字符串如 "Mon May 12 14:30:45 2026"）
    printf("开始时间: %s", ctime(&start));

    printf("程序暂停 2 秒...\n");
    sleep(2);  // 墙钟时间会计入
    
    time_t end = time(NULL);
    printf("结束时间: %s", ctime(&end));
    
    double elapsed = difftime(end, start);
    printf("经过时间: %.0f 秒\n", elapsed);

}


int main() {


    // 运行各个函数的示例

    demo_atexit();
    demo_clock();
    demo_difftime();



    /*   * 4. toupper() - 转大写字母
 *    头文件: <ctype.h>
 *    用途: 将单个字符转换为大写
 *    返回: int 类型，需强制转换为 char
 *    特点: 对数字和符号无影响，只转换小写字母
 * 
 * 5. tolower() - 转小写字母
 *    头文件: <ctype.h>
 *    用途: 将单个字符转换为小写
 *    返回: int 类型，需强制转换为 char
 *    特点: 对数字和符号无影响，只转换大写字母
 * 
 *    💡 大小写转换原理:
 *       ASCII 中大小写字母相差 32
 *       'A'=65, 'a'=97, 97-65=32
 *       所以: 大写+32=小写, 小写-32=大写*/
    char lower = 'a';
    char upper = 'Z';

    printf("\n'%c' 转换为大写: %c\n", lower, toupper(lower));
    printf("'%c' 转换为小写: %c\n", upper, tolower(upper));

    return 0;
}

/*
 * ========== 库函数讲解 ==========
 * 
 * 1. atexit() - 程序退出回调
 *    头文件: <stdlib.h>
 *    用途: 注册程序正常退出时要执行的函数
 *    特点: 多个 atexit() 按后进先出(LIFO)顺序执行
 *    示例: cleanup() 和 print_goodbye() 在 main() 结束时自动调用
 * 
 * 2. clock() - 获取 CPU 处理时间
 *    头文件: <time.h>
 *    用途: 测量程序的 CPU 消耗时间（不包括 sleep/IO 等待）
 *    返回: clock_t 类型，需除以 CLOCKS_PER_SEC 转换为秒
 *    特点: 精度高（微秒级），用于性能测试
 * 
 * 3. difftime() - 计算两个时间的差
 *    头文件: <time.h>
 *    用途: 计算两个 time_t 时间点之间的秒数差
 *    返回: double 类型，直接表示秒数
 *    特点: 用于统计程序总运行时间（包括所有等待）
 * 
 *    ⚠️ clock() vs difftime() 的区别:
 *       - clock(): 测 CPU 时间（不含 sleep）
 *       - difftime(): 测墙钟时间（包含 sleep）
 * 
 * 4. toupper() - 转大写字母
 *    头文件: <ctype.h>
 *    用途: 将单个字符转换为大写
 *    返回: int 类型，需强制转换为 char
 *    特点: 对数字和符号无影响，只转换小写字母
 * 
 * 5. tolower() - 转小写字母
 *    头文件: <ctype.h>
 *    用途: 将单个字符转换为小写
 *    返回: int 类型，需强制转换为 char
 *    特点: 对数字和符号无影响，只转换大写字母
 * 
 *    💡 大小写转换原理:
 *       ASCII 中大小写字母相差 32
 *       'A'=65, 'a'=97, 97-65=32
 *       所以: 大写+32=小写, 小写-32=大写
 * 
 * ========== 应用场景 ==========
 * 
 * atexit():    资源清理、关闭文件、释放内存
 * clock():     性能分析、算法计时
 * difftime():  程序总耗时统计、日期差计算
 * toupper():   字符串格式转换、密码处理
 * tolower():   大小写不敏感比较、用户输入规范化
 */



































 // // 示例 4: toupper() - 转大写字母
// void demo_toupper() {
//     printf("\n===== toupper() 示例 =====\n");
    
//     // 4.1 单个字符
//     printf("单个字符转换:\n");
//     printf("  'h' -> '%c'\n", (char)toupper('h'));
//     printf("  'Z' -> '%c' (已是大写)\n", (char)toupper('Z'));
//     printf("  '5' -> '%c' (数字不变)\n\n", (char)toupper('5'));
    
//     // 4.2 字符串转换
//     printf("字符串转换:\n");
//     char str[] = "hello world 123!";
//     printf("  原始: %s\n", str);
//     printf("  大写: ");
//     for (int i = 0; str[i]; i++) {
//         printf("%c", toupper(str[i]));
//     }
//     printf("\n");
// }

// // 示例 5: tolower() - 转小写字母
// void demo_tolower() {
//     printf("\n===== tolower() 示例 =====\n");
    
//     // 5.1 单个字符
//     printf("单个字符转换:\n");
//     printf("  'H' -> '%c'\n", (char)tolower('H'));
//     printf("  'z' -> '%c' (已是小写)\n", (char)tolower('z'));
//     printf("  '5' -> '%c' (数字不变)\n\n", (char)tolower('5'));
    
//     // 5.2 字符串转换
//     printf("字符串转换:\n");
//     char str[] = "HELLO WORLD 123!";
//     printf("  原始: %s\n", str);
//     printf("  小写: ");
//     for (int i = 0; str[i]; i++) {
//         printf("%c", tolower(str[i]));
//     }
//     printf("\n");
    
//     // 5.3 对比转换
//     printf("\n大小写切换:\n");
//     char test = 'A';
//     printf("  原字符: %c\n", test);
//     test = tolower(test);
//     printf("  转小写: %c\n", test);
//     test = toupper(test);
//     printf("  转大写: %c\n", test);
// }

// // 示例 6: clock() 与 difftime() 对比
// void demo_comparison() {
//     printf("\n===== clock() vs difftime() 对比 =====\n");
//     printf("在相同的 sleep(2) 操作中观察两者的区别\n\n");
    
//     clock_t cpu_start = clock();
//     time_t wall_start = time(NULL);
    
//     printf("执行 CPU 计算和 sleep 操作...\n");
    
//     // CPU 计算
//     long sum = 0;
//     for (long i = 0; i < 50000000; i++) {
//         sum += i;
//     }
    
//     sleep(2);  // 暂停 2 秒
    
//     clock_t cpu_end = clock();
//     time_t wall_end = time(NULL);
    
//     double cpu_time = (double)(cpu_end - cpu_start) / CLOCKS_PER_SEC;
//     double wall_time = difftime(wall_end, wall_start);
    
//     printf("\n结果对比:\n");
//     printf("  clock() 结果:    %.2f 秒 (仅 CPU 工作时间)\n", cpu_time);
//     printf("  difftime() 结果: %.0f 秒 (包含 sleep 时间)\n", wall_time);
//     printf("\n💡 说明: difftime 包含了 sleep(2) 的 2 秒\n");
// }