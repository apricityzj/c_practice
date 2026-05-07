#include <stdio.h> 
#include <math.h>

int is_podd(int a){

    if(a % 2 == 0 && a > 0){
        return 1;
    }else{
        return 0;
    }

}

// //奇数和
// int main(void){

//     int a;
//     int t = 0;
//     int i;
//     scanf("%d", &a);

//     for(i = 0; i <= a; i++){
//         if(is_podd(i)){
//             t = t + i;
//         }
//     }

//     printf("%d\n", t);
// }   



// //输入十个数求和
// int main(){

//     int a,i;
//     int j = 0;
//     int t = 0;
//     float e;

//     for(i = 0; i < 10; i++){
//         scanf("%d",&a);

//         if(a > 0){
//             t = t +a;
//             j++;
//         }
//     }
//     e = t;
//     printf("%d\n%f",t,e/j);

// }

// //100以内偶数乘积
// int main(){

// int i;
// double t = 1;

//     for(i = 1; i <= 100; i++){
//         if(is_podd(i) == 1){
//             t = i * t;

//         }
//     }

// printf("%f\n", t);
// return 0;

// }

// //计算π的近似值
// int main(){
//     double pi, f, d;
//     int i;
//     pi = 0;
//     f = 1;
//     for(i = 1; ; i++){
//         d = f / (2 * i - 1);
//         pi += d;
//         f = -f;
//         if (fabs(d) < 1.0e-6) {
//             break;
//         }
//     }

//     printf("%f\n",pi*4);
//     return 0;
// }   


// //珠穆朗玛峰折纸
// int main(){

//     double p =0.002;
//     int i = 0;

//     while(p <= 8848){
//         p = p * 2;
//         i++;

//     }

//     printf("%d\n", i);
//     return 0;

// }


// //斐波拉契数列
// int main(){

//     int n1 = 1;
//     int n2 =1;
//     int a = 22;
//     int num;

//     while(a>2){

//         printf("%d ", n2);
//         num = n1;
//         n1 = n1 + n2;
//         n2 = num;
//         a--;
//     }
// }

// int main(){
//     int a = 0;
//     while(1){
//         printf("%d\n",a++);
//     }
// }

// int main(){
//     int a;

//     scanf("%d", &a);

//     if(a)
//         if(a > 0)
//             printf("a is positive\n");
//         else
//             printf("a is negative\n");
//     else
//         printf("a is zero\n");
//     else
//         if(a=5)
//         if(a=6)
//             printf("a is 5\n");
//         else
//             printf("a is 6\n");

// }

