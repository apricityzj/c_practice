//const修饰变量的特点 
#include <stdio.h>

void test1()
{
	//const修饰基本类型的变量，该变量只能在定义时赋值一次，不能再次赋值 
	//const int a = 10;
	const int a;
	//a = 20;  const修饰基本类型的变量在定义时赋值，如果没有赋值，再用变量赋值也会被认为是第二次赋值，编译报错
	printf("a: %d\n", a);
}

//const修饰指针变量 ----常量指针 
void test2()
{
	int a = 10, b=20;;
	int* p = &a;
	p = &b;
	printf("*p: %d\n", *p);

	//const修饰指针变量 ： 
	const int* p2 = &a; //p2称为常量指针类型的变量
	p2 = &b;
	printf("*p2=%d\n", *p2);
//	*p2  = 30;  //编译报错，常量指针的地址可以改变，而地址上的数据不能改变(不同间接修改数据)

}

//const修饰指针变量---指针常量
void test3()
{
	int a=10, b=20;
	//指针常量在定义时就要赋值
	int* const p = &a;
	//给指针常量再次赋值，编译报错；指针常量的地址指向不能改变；可以通过解引用间接修改数据 
	//p = &b;  //编译报错
	/*
	int* const p;
	p = &b;  //编译报错
	*/
	printf("*p: %d\n", *p);  // 10;
	*p = 40;
	printf("*p: %d\n", *p);
}

//如果不让函数内修改形式参数指向的数据，这个指针变量可以定义成常量指针
void test4(const char* arr)
{
	char a = 10;
	arr = &a;
	//*arr = 30;
}


//如果不让函数内修改形式参数的指向，这个形式参数可以定义成指针常量
void test5(char * const arr)
{
	char a = 10;
	//arr = &a;
	*arr = 30;
}



int main()
{
//	test1();
	//test2();
	test3();

	test4("fsaf");
	char arr[] = "abcd";
	test4(arr);

	test5(arr);
	test5("fdsafa");
	return 0;
}
