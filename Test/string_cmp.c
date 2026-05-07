#include <stdio.h>
#include <string.h>

int my_strcmp(char *str1, char *str2) {
    while (*str1 != '\0' && *str2 != '\0') {
        if (*str1 != *str2) {
            return *str1 - *str2;
        }
        str1++;
        str2++;
    }
    return *str1 - *str2;
}

int main() {

    printf("%d\n", my_strcmp("abcdef", "abd"));
    printf("%d\n", strcmp("abc", "abd"));
    return 0;
}
