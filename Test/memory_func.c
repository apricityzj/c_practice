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
    
    memset(array, 0, 10);
    print_memory("清零后", array, 10);
    
    /* 例1.2：初始化为特定值 */
    printf("\n【例1.2】初始化为特定值\n");
    uint8_t buffer[8];
    
    memset(buffer, 0xFF, 8);
    print_memory("初始化为0xFF", buffer, 8);
    
    memset(buffer, 0xAA, 8);
    print_memory("初始化为0xAA", buffer, 8);
    
    /* 例1.3：初始化结构体 */
    printf("\n【例1.3】初始化结构体\n");
    typedef struct {
        uint32_t id;
        uint8_t status;
        uint16_t value;
    } MyData;
    
    MyData data;
    memset(&data, 0, sizeof(MyData));
    printf("id=%d, status=%d, value=%d (全部初始化为0)\n", 
           data.id, data.status, data.value);
    
    /* 例1.4：部分填充 */
    printf("\n【例1.4】部分填充内存\n");
    uint8_t buf[16] = {0};
    print_memory("初始状态    ", buf, 16);
    
    memset(buf, 0xBB, 5);
    print_memory("填充前5字节 ", buf, 16);
    
    memset(buf + 8, 0xCC, 4);
    print_memory("填充[8..11] ", buf, 16);
}

/* ============================================================================
 * 2. memcpy - 内存复制函数（不处理重叠）
 * ============================================================================ */

void demo_memcpy(void)
{
    printf("\n================================================================================\n");
    printf("【演示2】memcpy - 内存复制（不处理重叠）\n");
    printf("================================================================================\n");
    
    /* 例2.1：数组复制 */
    printf("\n【例2.1】复制数组\n");
    uint8_t source[5] = {0x11, 0x22, 0x33, 0x44, 0x55};
    uint8_t dest[5] = {0};
    
    print_memory("源数据", source, 5);
    print_memory("目标(复制前)", dest, 5);
    
    memcpy(dest, source, 5);
    print_memory("目标(复制后)", dest, 5);
    
    /* 例2.2：部分复制 */
    printf("\n【例2.2】部分复制\n");
    uint8_t src[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    uint8_t dst[10];
    memset(dst, 0xFF, 10);
    
    print_memory("源数据      ", src, 10);
    print_memory("目标(复制前)", dst, 10);
    
    memcpy(dst, src, 5);
    print_memory("目标(复制后)", dst, 10);
    
    /* 例2.3：带偏移的复制 */
    printf("\n【例2.3】带偏移的复制\n");
    uint8_t src2[10] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x11, 0x22, 0x33, 0x44};
    uint8_t dst2[10];
    memset(dst2, 0, 10);
    
    print_memory("源数据", src2, 10);
    print_memory("目标(复制前)", dst2, 10);
    
    memcpy(dst2 + 5, src2 + 2, 3);
    print_memory("目标(复制后)", dst2, 10);
    printf("复制了src[2..4] -> dst[5..7]\n");
    
    /* 例2.4：结构体复制 */
    printf("\n【例2.4】结构体复制\n");
    typedef struct {
        uint16_t id;
        uint8_t type;
        uint32_t value;
    } Message;
    
    Message msg1 = {0x1234, 0xAB, 0xDEADBEEF};
    Message msg2 = {0};
    
    printf("msg1: id=0x%04X, type=0x%02X, value=0x%08X\n",
           msg1.id, msg1.type, msg1.value);
    
    memcpy(&msg2, &msg1, sizeof(Message));
    
    printf("msg2: id=0x%04X, type=0x%02X, value=0x%08X (通过memcpy复制)\n",
           msg2.id, msg2.type, msg2.value);
}

/* ============================================================================
 * 3. memmove - 内存移动函数（处理重叠）
 * ============================================================================ */

void demo_memmove(void)
{
    printf("\n================================================================================\n");
    printf("【演示3】memmove - 内存移动（处理重叠）\n");
    printf("================================================================================\n");
    
    /* 例3.1：memmove vs memcpy - 重叠问题 */
    printf("\n【例3.1】memmove vs memcpy - 处理重叠\n");
    
    printf("使用memcpy处理重叠(不推荐):\n");
    uint8_t buf1[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    print_memory("  原始", buf1, 16);
    
    memcpy(buf1 + 3, buf1, 6);
    print_memory("  复制后", buf1, 16);
    printf("  ⚠️ 结果可能不符合预期\n");
    
    printf("\n使用memmove处理重叠(推荐):\n");
    uint8_t buf2[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    print_memory("  原始", buf2, 16);
    
    memmove(buf2 + 3, buf2, 6);
    print_memory("  移动后", buf2, 16);
    printf("  ✓ memmove正确处理了重叠\n");
    
    /* 例3.2：数组左移（删除元素） */
    printf("\n【例3.2】数组左移（删除元素）\n");
    uint8_t array[10] = {0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, 0x11, 0x22, 0x33, 0x44};
    print_memory("原始数组", array, 10);
    
    printf("删除索引2处的元素(0xCC)...\n");
    memmove(array + 2, array + 3, 7);
    print_memory("删除后  ", array, 10);
    
    /* 例3.3：数组右移（插入元素） */
    printf("\n【例3.3】数组右移（插入元素）\n");
    uint8_t array2[10] = {0x11, 0x22, 0x33, 0x44, 0x55, 0, 0, 0, 0, 0};
    print_memory("原始数组", array2, 10);
    
    printf("在索引2处插入新元素...\n");
    memmove(array2 + 3, array2 + 2, 3);
    print_memory("右移后  ", array2, 10);
    
    array2[2] = 0x99;
    print_memory("插入后  ", array2, 10);
    
    /* 例3.4：圆形缓冲区整理 */
    printf("\n【例3.4】圆形缓冲区整理\n");
    uint8_t circular[16] = {
        0, 0, 0, 0,
        0xAA, 0xBB, 0xCC, 0xDD,
        0xEE, 0xFF, 0x11, 0x22,
        0x33, 0x44, 0x55, 0x66
    };
    
    printf("回卷前: ");
    print_memory("", circular, 16);
    
    memmove(circular, circular + 4, 8);
    printf("整理后: ");
    print_memory("", circular, 16);
}

/* ============================================================================
 * 对比三个函数
 * ============================================================================ */

void demo_comparison(void)
{
    printf("\n================================================================================\n");
    printf("【对比】memset vs memcpy vs memmove\n");
    printf("================================================================================\n");
    
    printf("\n┌────────────┬──────────────────────┬──────────────────┬──────────────────┐\n");
    printf("│   函数     │      功能            │      参数        │    重叠处理      │\n");
    printf("├────────────┼──────────────────────┼──────────────────┼──────────────────┤\n");
    printf("│ memset     │ 填充内存为固定值     │(ptr,val,size)    │ 无关             │\n");
    printf("│ memcpy     │ 复制内存（速度快）   │(dest,src,size)   │ ✗ 不安全         │\n");
    printf("│ memmove    │ 移动内存（安全）     │(dest,src,size)   │ ✓ 安全           │\n");
    printf("└────────────┴──────────────────────┴──────────────────┴──────────────────┘\n");
    
    printf("\n使用指南：\n");
    printf("  • memset   → 初始化、清零、填充内存\n");
    printf("  • memcpy   → 复制不重叠的数据\n");
    printf("  • memmove  → 移动可能重叠的数据\n");
}

int main(void)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║      C语言内存操作函数详解：memset, memcpy, memmove          ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    demo_memset();
    demo_memcpy();
    demo_memmove();
    demo_comparison();
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║                       演示完成！                              ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n\n");
    
    return 0;
}
