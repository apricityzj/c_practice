#include <stdio.h>


char *my_strcpy(char *dest,char *src) {
    char *temp = dest;
    while (*src != '\0') {
        *temp++ = *src++;
    }
    *temp = '\0';
    return dest;
}

int main() {

    
    char dest1[100];
    my_strcpy(dest1, "helloworld");
    printf("%s\n", dest1);
    
    
    return 0;
}