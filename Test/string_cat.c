#include <stdio.h>

// 实现和strcat相同的功能
char *my_strcat(char *dest, const char *src) {
    char *temp = dest;
    while (*temp != '\0') {
        temp++;
    }
    while (*src != '\0') {
        *temp++ = *src++;
    }
    *temp = '\0';
    return dest;
}

int main() {
    char dest[100] = "Hello, "; 

    return 0;
}
