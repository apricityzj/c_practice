#include <stdio.h>
#include <string.h>
#include <stdlib.h>


int main()
{

    char a[] = "hello world";
    char *p = strchr(a , 'l');
    // char *t = (char*)malloc(strlen(p) + 1);
    *p = '\0';
    // strcpy(t, p);
    printf("%s",a);
    // free(t);



}