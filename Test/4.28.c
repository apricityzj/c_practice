#include <stdio.h>
#include <string.h>


void test()
{
    int a[2];
    int b = 10;
    a[2] = 5;   
    printf("%d\n%p\n%p\n%p",b,&a[-1],&a[2],&b);
}

void test2()
{
    // char *a = "hi";
    char *b = "hello";
    printf("%10s,%15s\n","a","b");  
}

int verify(int argn, char* argv[])
{
    if(!strcmp(argv[1],"apri") && !strcmp(argv[2],"666")){
        printf("success");
        return 1;
    }
    else{
        printf("failed");
        return 0;
    }
    // goto label;
}

void test3()
{

    char a[20] = "Hello world";
    void* ptr = a;
    printf("%s\n", ((int*)ptr));

}

void test4()
{
   // if(verify(0,argv))
    // {
        
    // }
}


int main(int ,char* argv[])
{
 
    // int a = 10;
    // char *p = (char*)a;
    // printf("%p\n", p); 
    int a = 10;
    int *p = &a;
    printf("%p\n%p",p,&p);
}