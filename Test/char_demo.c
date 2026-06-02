#include <stdio.h>
#include <ctype.h>

int main(){
    // 演示各种字符的分类
    printf("=== 字符分类演示 ===\n\n");
    
    // 示例1：字母
    printf("字母 'A':\n");
    printf("  isalpha('A') = %d (是字母)\n", isalpha('A'));
    printf("  isupper('A') = %d (是大写)\n\n", isupper('A'));
    
    // 示例2：小写字母
    printf("字母 'a':\n");
    printf("  isalpha('a') = %d (是字母)\n", isalpha('a'));
    printf("  islower('a') = %d (是小写)\n\n", islower('a'));
    
    // 示例3：数字
    printf("数字 '5':\n");
    printf("  isdigit('5') = %d (是数字)\n", isdigit('5'));
    printf("  isalnum('5') = %d (是字母或数字)\n\n", isalnum('5'));
    
    // 示例4：空白字符
    printf("空白字符 ' ' (空格):\n");
    printf("  isspace(' ') = %d (是空白字符)\n", isspace(' '));
    printf("  isprint(' ') = %d (是可打印字符)\n\n", isprint(' '));
    
    // 示例5：制表符
    printf("制表符 '\\t':\n");
    printf("  isspace('\\t') = %d (是空白字符)\n", isspace('\t'));
    printf("  iscntrl('\\t') = %d (是控制字符)\n", iscntrl('\t'));
    printf("  isprint('\\t') = %d (是可打印字符)\n\n", isprint('\t'));
    
    // 示例6：特殊字符
    printf("特殊字符 '@':\n");
    printf("  ispunct('@') = %d (是标点符号)\n", ispunct('@'));
    printf("  isprint('@') = %d (是可打印字符)\n\n", isprint('@'));
    
    // 示例7：ASCII值对应的字符
    printf("=== ASCII值演示 ===\n");
    printf("'a' 的 ASCII 值: %d\n", 'a');
    printf("'A' 的 ASCII 值: %d\n", 'A');
    printf("'0' 的 ASCII 值: %d\n", '0');
    printf("空格的 ASCII 值: %d\n", ' ');
    
    return 0;
}
