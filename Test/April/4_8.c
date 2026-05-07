#include <stdio.h>




// int main(void) {
//     int a;
//     int b;
//     int x;

//     printf("秒数");
//     scanf("%d", &a);

//     b = a / 60;
//     x = a % 60;

//     printf("%d分%d秒\n", b, x);
//     return 0;
// }



// int main(void) {
//     double a;
//     double x;

//     printf("身高");
//     scanf("%lf", &a);

//     x = a / 2.54;

//     printf("%f inch\n", x);
//     return 0;
// }



// int main(void) {
//     double a;
//     double b;
//     double x;

//     printf("身高");
//     scanf("%lf", &a);
//     printf("体重");
//     scanf("%lf", &b);
//     x = b / (a * a);

//     printf("BMI=%lf\n", x);

//     return 0;
// }



// int main(void) {
//     double a;
//     double x;

//     printf("摄氏度");
//     scanf("%lf", &a);

//     x = a * 1.8 + 32;

//     printf("华氏度%lf\n", x);
//     return 0;
// }


int main(void) {
    int a;
    a = (1 || 1 && 0);
    printf("%d\n",a);
    if(a = 1){
        printf("&&");
        
    }
    else{
        printf("||");
    }   
}