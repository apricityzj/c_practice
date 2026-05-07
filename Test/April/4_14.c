#include <stdio.h>
#include <stdlib.h>


// // 判断100-200之间的素数
// int main()
// {
//     int i, j;
//     int x;

//     for (i = 100; i < 200; i++) {
//         x = 1;
//         for (j = 2; j * j <= i; j++) {
//             if (i % j == 0)x = 0;
                  
//         }

//         if (x) {
//             printf("%d ", i);
//         }
//     }


//     return 0;
// }

// int main()
// {
//     for(int i = 1; i <=10; i++){
//         if(i % 3 == 0)
//         {
//             exit(0);
//             printf("hello world\n");
//         }
//         printf("%d ", i);

//     }
//     return 0;
// float a = 22.2F;

// printf("%.1000f", a);

// }


int main(){

    float a[10];
    float max = 0;
    for(int i = 0; i < 10; i++){
        scanf("%f", &a[i]);

    }
    for(int j = 0; j < 10; j++){
        if(max < a[j]){
            max = a[j];
        }
        printf("%f ", a[j]);
    }
    printf("\nMax: %f\n", max); 

}