#include <stdio.h>
#include <string.h>


void getMaxString(char arr[][20], int row)
{
    char max[20];
    strcpy(max, arr[0]);
    for (int i = 0; i < row; i++)
    {
        if (strcmp(arr[i], max) > 0)
            strcpy(max, arr[i]);
    }
    printf("%s最大\n", max);
}
void rungetmaxstring()
{
    char arr[3][20] = {0};
    for (int i = 0; i < 3; i++)
    {
        puts("输入字符串");
        scanf("%s", arr[i]);
    }

    getMaxString(arr, 3);
}




int main()
{
    rungetmaxstring();

    int x = (x = 1,2);
    printf("%d", x);
    return 0;


}

