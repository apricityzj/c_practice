/*
 * ============================================================================
 * memset, memcpy, memmove 详细讲解与演示
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>

/* 打印内存内容的辅助函数 */
void print_memory(const char *label, uint8_t *mem, int size)
{
    printf("%s: ", label);
    for (int i = 0; i < size; i++) {
        printf("%02X ", mem[i]);
    }
    printf("\n");
}

/* ============================================================================
 * 1. memset - 内存填充函数
 * 
 * 函数签名：void *memset(void *s, int c, size_t n);
 * 
 * 功能：将内存区域的前n个字节都设置为字符c的值
 * 参数：
 *   s - 要填充的内存地址
 *   c - 要填充的字节值（会被转换为unsigned char）
 *   n - 要填充的字节数
 * 返回：返回指向s的指针
 * 
 * 工作原理：从左到右，将内存中每个字节都设置为相同的值
 * ============================================================================ */

void demo_memset(void)
{
    printf("\n================================================================================\n");
    printf("【演示1】memset - 内存填充\n");
    printf("================================================================================\n");
    
    /* 例1.1：清零数组 */
    printf("\n【例1.1】清零数组\n");
    uint8_t array[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    print_memory("清零前", array, 10);
    
    memset(array, 0, 10);  // 将10个字节都设置为0
    print_memory("清零后", array, 10);
    
    /* 例1.2：初始化为特定值 */
    printf("\n【例1.2】初始化为特定值\n");
    uint8_t buffer[8];
    
    memset(buffer, 0xFF, 8);  // 全部设置为0xFF
    print_memory("初始化为0xFF", buffer, 8);
    
    memset(buffer, 0xAA, 8);  // 全部设置为0xAA
    print_memory("初始化为0xAA", buffer, 8);
    
    /* 例1.3：初始化结构体 */
    printf("\n【例1.3】初始化结构体\n");
    typedef struct {
        uint32_t id;
        uint8_t status;
        uint16_t value;
    } MyData;
    
    MyData data;
    printf("结构体大小: %zu 字节\n", sizeof(MyData));
    
    memset(&data, 0, sizeof(MyData));
    printf("id=%d, status=%d, value=%d (全部初始化为0)\n", 
           data.id, data.status, data.value);
    
    /* 例1.4：部分填充 */
    printf("\n【例1.4】部分填充内存\n");
    uint8_t buf[16] = {0};
    print_memory("初始状态    ", buf, 16);
    
    memset(buf, 0xBB, 5);  // 只填充前5个字节
    print_memory("填充前5字节 ", buf, 16);
    
    memset(buf + 8, 0xCC, 4);  // 从索引8开始填充4个字节
    print_memory("填充[8..11] ", buf, 16);
    
    /* 例1.5：memset在嵌入式中的应用 */
    printf("\n【例1.5】嵌入式应用：初始化UART接收缓冲区\n");
    #define RX_BUFFER_SIZE 64
    uint8_t uart_buffer[RX_BUFFER_SIZE];
    
    printf("初始化%d字节的UART缓冲区...\n", RX_BUFFER_SIZE);
    memset(uart_buffer, 0, RX_BUFFER_SIZE);
    
    printf("首16字节: ");
    for (int i = 0; i < 16; i++) {
        if (uart_buffer[i] != 0) {
            printf("ERROR! ");
            break;
        }
    }
    printf("全部清零 ✓\n");
}

/* ============================================================================
 * 2. memcpy - 内存复制函数（不处理重叠）
 * 
 * 函数签名：void *memcpy(void *dest, const void *src, size_t n);
 * 
 * 功能：从src复制n个字节到dest，不处理重叠情况
 * 参数：
 *   dest - 目标内存地址
 *   src  - 源内存地址
 *   n    - 要复制的字节数
 * 返回：返回指向dest的指针
 * 
 * ⚠️  重要：src和dest的内存区域不能重叠！否则行为未定义
 * 
 * 工作原理：字节对字节地从src复制到dest，可能从左向右或从右向左
 * ============================================================================ */

void demo_memcpy(void)
{
    printf("\n================================================================================\n");
    printf("【演示2】memcpy - 内存复制（不处理重叠）\n");
    printf("================================================================================\n");
    
    /* 例2.1：数组复制 */
    printf("\n【例2.1】复制数组\n");
    uint8_t source[5] = {0x11, 0x22, 0x33, 0x44, 0x55};
    uint8_t dest[5];
    
    print_memory("源数据", source, 5);
    printf("目标数据(复制前): 未初始化(垃圾数据)\n");
    
    memcpy(dest, source, 5);
    print_memory("目标数据(复制后)", dest, 5);
    
    /* 例2.2：部分复制 */
    printf("\n【例2.2】部分复制\n");
    uint8_t src[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    uint8_t dst[10];
    memset(dst, 0xFF, 10);
    
    print_memory("源数据      ", src, 10);
    print_memory("目标(复制前)", dst, 10);
    
    memcpy(dst, src, 5);  // 只复制前5个字节
    print_memory("目标(复制后)", dst, 10);
    printf("只复制了[0..4]，[5..9]保持0xFF\n");
    
    /* 例2.3：带偏移的复制 */
    printf("\n【例2.3】带偏移的复制\n");
    uint8_t src2[10] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x11, 0x22, 0x33, 0x44};
    uint8_t dst2[10];
    memset(dst2, 0, 10);
    
    print_memory("源数据", src2, 10);
    print_memory("目标(复制前)", dst2, 10);
    
    // 从源的[2..4]复制3个字节到目标的[5..7]
    memcpy(dst2 + 5, src2 + 2, 3);
    print_memory("目标(复制后)", dst2, 10);
    printf("复制了src[2..4] → dst[5..7]\n");
    
    /* 例2.4：结构体复制 */
    printf("\n【例2.4】结构体复制\n");
    typedef struct {
        uint16_t id;
        uint8_t type;
        uint32_t value;
    } Message;
    
    Message msg1 = {0x1234, 0xAB, 0xDEADBEEF};
    Message msg2;
    
    printf("msg1: id=0x%04X, type=0x%02X, value=0x%08X\n",
           msg1.id, msg1.type, msg1.value);
    
    memcpy(&msg2, &msg1, sizeof(Message));
    
    printf("msg2: id=0x%04X, type=0x%02X, value=0x%08X (通过memcpy复制)\n",
           msg2.id, msg2.type, msg2.value);
    
    /* 例2.5：协议数据解析 */
    printf("\n【例2.5】协议数据解析\n");
    uint8_t packet[12] = {
        0xAA,                    // [0] 帧头
        0x01, 0x02,              // [1-2] ID
        0x11, 0x22, 0x33, 0x44,  // [3-6] 数据
        0x55, 0x66,              // [7-8] 校验
        0xFF, 0xFF, 0xFF         // [9-11] 填充
    };
    
    printf("原始报文: ");
    print_memory("", packet, 12);
    
    // 提取各字段
    uint8_t header = packet[0];
    uint16_t id;
    memcpy(&id, packet + 1, 2);
    uint8_t data[4];
    memcpy(data, packet + 3, 4);
    uint16_t checksum;
    memcpy(&checksum, packet + 7, 2);
    
    printf("解析结果:\n");
    printf("  header = 0x%02X\n", header);
    printf("  id = 0x%04X\n", id);
    printf("  data = [0x%02X, 0x%02X, 0x%02X, 0x%02X]\n", 
           data[0], data[1], data[2], data[3]);
    printf("  checksum = 0x%04X\n", checksum);
}

/* ============================================================================
 * 3. memmove - 内存移动函数（处理重叠）
 * 
 * 函数签名：void *memmove(void *dest, const void *src, size_t n);
 * 
 * 功能：从src复制n个字节到dest，能够正确处理重叠情况
 * 参数：
 *   dest - 目标内存地址
 *   src  - 源内存地址
 *   n    - 要复制的字节数
 * 返回：返回指向dest的指针
 * 
 * ✅  特点：能安全处理src和dest重叠的内存
 * 
 * 工作原理：自动检测重叠，决定是从前向后或从后向前复制
 * ============================================================================ */

void demo_memmove(void)
{
    printf("\n================================================================================\n");
    printf("【演示3】memmove - 内存移动（处理重叠）\n");
    printf("================================================================================\n");
    
    /* 例3.1：memmove vs memcpy - 重叠问题 */
    printf("\n【例3.1】memmove vs memcpy - 处理重叠\n");
    
    // 测试memcpy处理重叠（不推荐）
    printf("使用memcpy处理重叠(不推荐):\n");
    uint8_t buf1[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    print_memory("  原始", buf1, 16);
    
    memcpy(buf1 + 3, buf1, 6);  // 将[0..5]复制到[3..8]，产生重叠
    print_memory("  复制后", buf1, 16);
    
    // 测试memmove处理重叠（推荐）
    printf("\n使用memmove处理重叠(推荐):\n");
    uint8_t buf2[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    print_memory("  原始", buf2, 16);
    
    memmove(buf2 + 3, buf2, 6);  // 同样的操作，用memmove处理
    print_memory("  移动后", buf2, 16);
    printf("memmove正确处理了重叠！\n");
    
    /* 例3.2：数组左移（删除元素） */
    printf("\n【例3.2】数组左移（删除元素）\n");
    uint8_t array[10] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x11, 0x22, 0x33, 0x44};
    print_memory("原始数组", array, 10);
    
    printf("删除索引2处的元素(0xCC)...\n");
    // 将[3..9]左移到[2..8]
    memmove(array + 2, array + 3, 7);
    print_memory("删除后  ", array, 10);
    printf("现在有效数据为[0..8]，共9个元素\n");
    
    /* 例3.3：数组右移（插入元素） */
    printf("\n【例3.3】数组右移（插入元素）\n");
    uint8_t array2[10] = {0x11, 0x22, 0x33, 0x44, 0x55, 0, 0, 0, 0, 0};
    print_memory("原始数组", array2, 10);
    
    printf("在索引2处插入新元素...\n");
    // 先右移[2..4]到[3..5]，空出位置2
    memmove(array2 + 3, array2 + 2, 3);
    print_memory("右移后  ", array2, 10);
    
    array2[2] = 0x99;  // 插入新数据
    print_memory("插入后  ", array2, 10);
    
    /* 例3.4：圆形缓冲区数据整理 */
    printf("\n【例3.4】圆形缓冲区整理\n");
    uint8_t circular[16] = {
        0, 0, 0, 0,              // [0..3] 未使用（回卷）
        0xAA, 0xBB, 0xCC, 0xDD,  // [4..7] 有效数据
        0xEE, 0xFF, 0x11, 0x22,  // [8..11] 有效数据
        0x33, 0x44, 0x55, 0x66   // [12..15] 未使用
    };
    
    printf("回卷前: ");
    print_memory("", circular, 16);
    printf("  数据从索引4开始，共8个字节\n");
    
    // 将有效数据(从索引4)整理到缓冲区开始
    memmove(circular, circular + 4, 8);
    printf("整理后: ");
    print_memory("", circular, 16);
    printf("  数据已移到缓冲区开始\n");
    
    /* 例3.5：数据压缩 */
    printf("\n【例3.5】删除数据中的空隙\n");
    uint8_t data[16] = {
        0xAA, 0xBB, 0xCC,  // Block1
        0, 0,              // 空隙
        0xDD, 0xEE,        // Block2
        0, 0, 0, 0,        // 空隙
        0xFF, 0x11, 0x22, 0x33  // Block3
    };
    
    printf("原始数据: ");
    print_memory("", data, 16);
    
    printf("删除空隙...\n");
    // 删除第一个空隙（2字节）
    memmove(data + 3, data + 5, 11);  // 将[5..15]移到[3..13]
    
    printf("压缩后  : ");
    print_memory("", data, 16);
    printf("有效数据现在是连续的\n");
}

/* ============================================================================
 * 三个函数的对比
 * ============================================================================ */

void demo_comparison(void)
{
    printf("\n================================================================================\n");
    printf("【对比】memset vs memcpy vs memmove\n");
    printf("================================================================================\n");
    
    printf("\n┌────────────┬─────────────────────────┬────────────────────┬──────────────────┐\n");
    printf("│   函数     │       功能              │       参数         │    重叠处理      │\n");
    printf("├────────────┼─────────────────────────┼────────────────────┼──────────────────┤\n");
    printf("│ memset     │ 填充内存为固定值        │ (ptr, value, size) │ 无（自身无重叠）│\n");
    printf("├────────────┼─────────────────────────┼────────────────────┼──────────────────┤\n");
    printf("│ memcpy     │ 复制内存（速度快）      │ (dest, src, size)  │ ✗ 不安全        │\n");
    printf("├────────────┼─────────────────────────┼────────────────────┼──────────────────┤\n");
    printf("│ memmove    │ 移动内存（安全）        │ (dest, src, size)  │ ✓ 安全          │\n");
    printf("└────────────┴─────────────────────────┴────────────────────┴──────────────────┘\n");
    
    printf("\n使用指南：\n");
    printf("  • memset   → 清零、初始化、填充内存\n");
    printf("  • memcpy   → 复制不重叠的数据（速度快）\n");
    printf("  • memmove  → 移动可能重叠的数据（数据会被正确处理）\n");
}

int main(void)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║          C语言内存操作函数详解：memset, memcpy, memmove                  ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════╝\n");
    
    demo_memset();
    demo_memcpy();
    demo_memmove();
    demo_comparison();
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                           演示完成！                                      ║\n");
    printf("╚════════════════════════════════════════════════════════════════════════════╝\n\n");
    
    return 0;
}
