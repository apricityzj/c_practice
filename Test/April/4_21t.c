#include <stdio.h>


double average(const double arr[], int n)
{
    if (n <= 0)
    {
        return 0;
    }

    double sum = 0;
    for (int i = 0; i < n; i++)
    {
        sum += arr[i];
    }
    return sum/n;
}

int find_char(const char *str, char ch)
{
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] == ch)
        {
            return ++i;
        }
    }
}

void int_to_string(int num, char *out, int out_size)
{
    snprintf(out, out_size, "%d", num);
}


int intnum(const char *str)
{
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            count++;
        }
    }
    return count;
}

int my_strcmp(const char *s1, const char *s2)
{
    while (*s1 != '\0' && *s2 != '\0' && *s1 == *s2)
    {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}


int is_num(char c)
{
    if (c >= '0' && c <= '9')
    {
        return 1;
    }
    return 0;
}

int main(void)
{
    double nums[] = {90.0, 80.5, 76.0, 100.0};
    const char *s1 = "HelloWorld";
    const char *s2 = "AbCdeFG1";
    char buf[32];


    printf("平均值%f\n", average(nums, 4));

    printf("W位置%d\n", find_char(s1, 'W'));

    int_to_string(12345, buf, sizeof(buf));
    printf("整数转字符串%s\n", buf);

    printf("大写字母个数%d\n", intnum(s2));

    printf("比较%d\n", my_strcmp("abf", "abd"));

    printf("7是否数字: %d\n", is_num('7'));


    return 0;
}