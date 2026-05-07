//指针变量所占内存空间的大小
//指针变量和他所属数据类型所占内存空间大小一致，在64位操作系统下占8个字节，在32位系统下占4个字节

#include <stdio.h>

int test1()
{
	int* a;
	double* b;
	long long* c;
	unsigned long* d;
	char* e;
	printf("%lu, %lu\n", sizeof(a), sizeof(int*));
	printf("%lu, %lu\n", sizeof(b), sizeof(double*));
	printf("%lu, %lu\n", sizeof(c), sizeof(long long*));
	printf("%lu, %lu\n", sizeof(d), sizeof(unsigned long*));
	printf("%lu, %lu\n", sizeof(e), sizeof(char*));

	//指针变量在定义后，不初始化，他的值不确定，如果用这个不确定的地址解引用访问数据编译不报错，运行可能会段错误 
	printf("%p\n", a);
	printf("%p\n", b);
	printf("%p\n", c); 

	//*c = 100; 
	//*b = 23.45; 
	
	//指针变量在定义时一定要初始化，否则地址不确定，这样的地址称为野指针；野指针很危险，不确定啥时候都报错，所以要避免 
	//指针变量在定义时可以用NULL为他初始化，这个地址是确定的，在解引用是一定会报错(段错误)；所以在解引用前最好要非空判断 
	//野指针导致的错误称为野指针异常，空指针导致的错误称为空指针异常  
	int* f = NULL;
	//printf("%p, %d\n", f, f);
	if(f)
	{
		printf("hahaha\n");
	}
	else
	{
		printf("heiheihei\n");
	}
	//if(!f)
	if(f!=NULL)
		printf("%d\n", *f);

	int x = 10;
	f = &x;
	if(f!=NULL)
		printf("%d\n", *f);
	
	//指针变量初始化常见方式 
	int arr[3] = {0};
	a = &arr[1];
	
	double y = 45.67;
	b = &y;

	double  array[3] = {3};   
	b = array;

	long long z = 5464;
	c = &z;

	char* h = "fdsfsd";
	char str[] = "fsdfsd";
	e=h;
	e=str;
	e = "fsdf";

	return 0;
}


int main()
{
	test1();
	return 0;
}
