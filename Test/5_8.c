#include <stdio.h>
#include <signal.h>
#include <unistd.h>

void test1(const char* path);
void test3(const char* path);
void test4(const char* path, const char* text);
void test5(const char* src, const char* dest);
int test6(const char* path);
int test7(const double* src, int src_len, double* dest, int dest_len);


// volatile sig_atomic_t stop = 0;


// void handle_sigint(int sig) {

//     printf("\n捕获信号%d \n", sig);
//     stop = 1; 
// }

// int main() {




//      * signal(SIGINT, handle_sigint);
//      */


//      */
//     struct sigaction sa;
//     sa.sa_handler = handle_sigint;  // 设置处理函数
//     sigemptyset(&sa.sa_mask);       // 在处理期间不阻塞其他信号
//     sa.sa_flags = 0;                // 默认配置
    
//     if (sigaction(SIGINT, &sa, NULL) == -1) {
//         perror("sigaction 失败");
//         return 1;
//     }


//     while (!stop) {
//         printf("Ctrl+C 停止\n");
        

//         sleep(1); 
//     }



//     printf("程序安全退出。\n");

//     return 0;
// }

// void test(){
//     FILE* fp = fopen("file/a.txt", "r");
//     printf("%p\n", fp);
//     if(fp == NULL) {
//         puts("失败");
//         return;
//     }
//     fclose(fp);
// }

// void test1(const char* path){
//     FILE* fp = fopen(path, "r");
//     if (fp == NULL) {
//         puts("打开失败");
//         return;
//     }

//     printf("打开成功: %p\n", fp);
//     fclose(fp);
// }


// void test_readfile(char* src){
//     FILE* fp = fopen(src, "r");
//     if(fp == NULL) {
//         puts("失败");
//         return;
//     }
//     int ch;
//     while((ch = fgetc(fp)) != -1) {
//         printf("ch: %d, %c\n", ch, ch);
//     }
//     printf("%p\n", fp);
//     fclose(fp);
// }

// void test3(const char* path){
//     FILE* fp = fopen(path, "r");
//     if (fp == NULL) {
//         puts("读取失败");
//         return;
//     }

//     int ch;
//     while ((ch = fgetc(fp)) != EOF) {
//         putchar(ch);
//     }
//     putchar('\n');
//     fclose(fp);
// }
// void test_writefile(char* dest){
//     FILE* p = fopen(dest, "w");
//     int a = 100;
//     fputs("hello", p);
//     fclose(p);
// }

// void test4(const char* path, const char* text){
//     FILE* fp = fopen(path, "w");
//     if (fp == NULL) {
//         puts("写入失败");
//         return;
//     }

//     fputs(text, fp);
//     fclose(fp);
// }


// void test_fgets(){
//     FILE* fp = fopen("file.txt", "r");
//     if(fp == NULL) {
//         puts("失败");
//         return;
//     }
//     char str[60];
//     if(fgets(str, 60, fp) != NULL) {

//         puts(str);
//     }
//     fclose(fp);
// }

// void test_fputs(){
//     FILE* fp = fopen("file.txt", "w+");
//     fputs("这是 C 语言。", fp);
//     fputs("这是程序设计语言", fp);
//     fclose(fp);
// }

// void test_fgetc_feof(){
//     FILE* fp = fopen("file.txt", "r");
//     if(fp == NULL) {
//         puts("失败");
//         return;
//     }
//     int c;
//     while(1) {
//         c = fgetc(fp);
//         if(feof(fp))
//             break;
//         printf("%c", c);
//     }
//     fclose(fp);
// }

void test5(const char* src, const char* dest){
    FILE* fp1 = fopen(src, "r");
    if (fp1 == NULL) {
        puts("源文件打开失败");
        return;
    }

    FILE* fp2 = fopen(dest, "w");
    if (fp2 == NULL) {
        puts("目标文件打开失败");
        fclose(fp1);
        return;
    }

    int ch;
    while ((ch = fgetc(fp1)) != EOF) {
        fputc(ch, fp2);
    }

    fclose(fp1);
    fclose(fp2);
}

void writefile(char* dest){
    FILE *p = fopen(dest, "a+");
    if (p == NULL) {
        return;
    }

    char a =  'H';
    int r = fputc(a, p);
    if(r == EOF)
        printf("写入失败\n");

    
    // fprintf(p, "Helloworld\n");
    fclose(p);
}

void copyfile(char* src, char* dest){
    FILE *p1 = fopen(src, "r");
    FILE *p2 = fopen(dest, "w");

    if (p1 == NULL || p2 == NULL) {
        puts("复制失败");
        if (p1 != NULL) {
            fclose(p1);
        }
        if (p2 != NULL) {
            fclose(p2);
        }
        return;
    }

    int ch; 
    while ((ch = fgetc(p1)) != EOF) {
        fputc(ch, p2);
    }
    fclose(p1);
    fclose(p2);
}


int filecopystr(char* src, char* dest){
    FILE* fp1 = fopen(src, "r"); 
    FILE* fp2 = fopen(dest, "w");
    
    char data[16];
    if (fp1 == NULL || fp2 == NULL) {
        return -1;
    }

    while (fgets(data, sizeof(data), fp1) != NULL) {
        fputs(data, fp2);
    }

    fclose(fp1);
    fclose(fp2);
    return 0;

}


int test7(const double* a1, int len1, double* a2, int len2){

    FILE* fp1 = fopen("a1.txt", "w");
    if (fp1 == NULL) {
        return -1;
    }

    for(int i = 0; i < len1; i++){

        fwrite(&a1[i], sizeof(double), 1, fp1);
    }    
    

    fclose(fp1);

    FILE* fp2 = fopen("a1.txt", "r");
    if (fp2 == NULL) {
        return -1;
    }
    

    for(int i = 0; i < len2; i++){
        // 2.3:将每次读到的内存存到a2中 -- fread
        fread(&a2[i], sizeof(double), 1, fp2);
    }
    

    fclose(fp2);
    
    return 0;
}


typedef struct {
    int id;
    char name[20];
    int age;
} Stu;


int test2() {
    FILE* fp1 = fopen("g.txt", "r");
    if (fp1 == NULL) {
        puts("打开失败");
        return -1;
    }

    

    Stu arr[10] = {0};
    
    while(1) {
        fread(arr, sizeof(Stu), 1, fp1);
        if(feof(fp1))
            break;
    }
    

    fclose(fp1);
    return 0;
}

int test6(const char* path) {
    FILE* fp1 = fopen(path, "r");
    if (fp1 == NULL) {
        puts("打开失败");
        return -1;
    }

    Stu arr[10] = {0};
    while (fread(arr, sizeof(Stu), 1, fp1) == 1) {
        ;
    }

    fclose(fp1);
    return 0;
}

int main() {

    double a1[5] = {1.1, 2.2, 3.3, 4.4, 5.5};
    double a2[5] = {0};
    test4("file.txt", "test\n");
    test1("file.txt");
    test3("file.txt");
    test5("file.txt", "file_copy.txt");
    test7(a1, 5, a2, 5);
    for(int i = 0; i < 5; i++){
        printf("%.1f ", a2[i]);
    }
    

    printf("\n");
    test6("g.txt");
    
    return 0;
}




