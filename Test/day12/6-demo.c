//指针变量指向数组中的元素
/*
 * 指向数组的指针可以和一个整数加减运算，运算特点：
 * int *p = arr; p = p+n; 最终p偏移了n个元素，偏移的字节数是n*sizeof(int);
 *
 * arr = arr+2; ?
 * p - arr = ?
 */
#include <stdio.h>


int main()
{
	/*
	int a, b;
	int* x, *y;  //int* x,y;   y的数据类型是int；   结论：标记必须要和变量一起
	printf("%p, %p\n", x, y);
	*/
	int arr[5] = {1, 2,3,4,5};

	int* p = arr;
	int* p2 = &arr[0];
	int* p3 = &arr[1];
	int* p4 = &arr[2];
	printf("%p, %p, %p, %p\n", p, p2, p3, p4);

	//指针运算：指向数组的指针可以运算；指向基本类型的指针如果运算会越界
	//p=p+1;
	p=p+3;
	printf("p: %p, %d\n", p, *p);  //3*sizeof(int)

//	arr = arr+2; //数组名不能赋值  // arr += 2;
	printf("%p, %d\n", arr+2, *(arr+2));
//两个指针变量相减，结果是：指针的偏移量，跳过了多少个元素。 (0xec-0xe0)/sizeof(int)	
	printf("%ld\n",  p-arr);//3


	short arr2[5]={11, 22, 33, 44, 55};
	short* w = arr2;
	short* w2 = &arr2[0];
	short* w3 = &arr2[1];
	short* w4 = &arr2[2];
	short* w5 = &arr2[3];
	printf("%p, %p, %p, %p, %p\n", w, w2, w3, w4, w5);
	w =  w+4;
	printf("w: %p, %d\n", w, *w); //和数组首地址隔开8个字节(4*sizeof(short))   55;
	return 0;
}
