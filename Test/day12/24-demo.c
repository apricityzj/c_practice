//main函数的多种写法---带形式参数的main

//通过main函数的形式参数，可以将命令行的数据作为键盘输入的数据获取存储到argv中，argc就是存储是数量 
#include <stdio.h>

int main(int argc, char* argv[])
{
	for(int i = 0; i<argc; i++)
	{
		printf("%s, ", argv[i]);
	}
	printf("\n");
	
	//应用 
	if(argc<2) return -1;
	//键盘输入字符串，打印字符串的长度 
	for(int i =1; i<argc; i++)
	{
		char* p = argv[i];
		char c;
		int j = 0;
		while((c=p[j++]) != '\0');  // p[j++] ===> *(p+j++) 等效 
		//while((c=*(p+j++)) != '\0');
		/*
		{
			printf("%c--%d\n", c, c);
		};
		*/
		printf("j: %d\n", --j);
	}

	return 0;
}
