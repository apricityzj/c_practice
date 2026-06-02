#include <stdio.h>
#include <stdlib.h> 
#include <time.h>
#include <assert.h>


// // #define add(x, y) ((x) + (y))


// // int main(void)
// // {
// //     while(1) {
// //         int a = 5, b = 10;


// //         srand((int)time(NULL));
// //         int r = rand()%(b - a + 1) + a;
// //         printf("%d\n", r);


// //     }   

// // } 

// #include <stdio.h>
// #include <stdint.h>

// /* 位操作宏定义 */
// #define SET_BIT(reg, bit)     ((reg) |= (1U << (bit)))      /* 设置某位为 1 */
// #define CLEAR_BIT(reg, bit)   ((reg) &= ~(1U << (bit)))    /* 清除某位为 0 */
// #define READ_BIT(reg, bit)    (((reg) >> (bit)) & 1U)      /* 读取某位状态 */

// int main(void) {
//     uint8_t reg = 0x00;

//     printf("=== 位操作演示 ===\n\n");

//     /* SET_BIT 演示 */
//     printf("【SET_BIT - 设置某位为1】\n");
//     printf("初始值: 0x%02X (二进制: %08b)\n", reg, reg);
    
//     SET_BIT(reg, 0);
//     printf("SET_BIT(reg, 0)后: 0x%02X (二进制: %08b)\n", reg, reg);
    
//     SET_BIT(reg, 3);
//     printf("SET_BIT(reg, 3)后: 0x%02X (二进制: %08b)\n", reg, reg);
    
//     SET_BIT(reg, 7);
//     printf("SET_BIT(reg, 7)后: 0x%02X (二进制: %08b)\n\n", reg, reg);

//     /* READ_BIT 演示 */
//     printf("【READ_BIT - 读取某位状态】\n");
//     printf("位0状态: %d (已%s)\n", READ_BIT(reg, 0), READ_BIT(reg, 0) ? "设置" : "清除");
//     printf("位1状态: %d (已%s)\n", READ_BIT(reg, 1), READ_BIT(reg, 1) ? "设置" : "清除");
//     printf("位3状态: %d (已%s)\n", READ_BIT(reg, 3), READ_BIT(reg, 3) ? "设置" : "清除");
//     printf("位7状态: %d (已%s)\n\n", READ_BIT(reg, 7), READ_BIT(reg, 7) ? "设置" : "清除");

//     /* CLEAR_BIT 演示 */
//     printf("【CLEAR_BIT - 清除某位为0】\n");
//     printf("清除前: 0x%02X (二进制: %08b)\n", reg, reg);
    
//     CLEAR_BIT(reg, 3);
//     printf("CLEAR_BIT(reg, 3)后: 0x%02X (二进制: %08b)\n", reg, reg);
    
//     CLEAR_BIT(reg, 7);
//     printf("CLEAR_BIT(reg, 7)后: 0x%02X (二进制: %08b)\n", reg, reg);

//     return 0;
// }


int main(){
    printf("Hello, World!\n");
}

