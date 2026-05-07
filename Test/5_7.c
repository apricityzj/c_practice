#include <stdio.h>

// int binary_search(const int arr[], int n, int key)
// {
// 	int left = 0;
// 	int right = n - 1;

// 	while (left <= right)
// 	{
// 		int mid = left + (right - left) / 2;

// 		if (arr[mid] == key)
// 		{
// 			return mid;
// 		}
// 		if (arr[mid] < key)
// 		{
// 			left = mid + 1;
// 		}
// 		else
// 		{
// 			right = mid - 1;
// 		}
// 	}

// 	return -1;
// }

// int main(void)
// {
// 	int arr[] = {1, 3, 5, 7, 9, 11, 13, 15};
// 	int n = (int)(sizeof(arr) / sizeof(arr[0]));
// 	int key = 9;

// 	int index = binary_search(arr, n, key);

// 	if (index != -1)
// 	{
// 		printf("找到 %d，下标是 %d\n", key, index);
// 	}
// 	else
// 	{
// 		printf("没找到 %d\n", key);
// 	}

// 	return 0;
// }


int midsearch(int str[], int len, int key){
    int left = 0;
    int right = len - 1;

    while(left <= right){
        int mid = left + (right - left) / 2;
        if(str[mid] == key) return mid;
        if(str[mid] < key) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

int main(){
    int arr[] = {1, 2, 4, 5, 8, 12};
    printf("%d", midsearch(arr, 6, 12)+1);


}


