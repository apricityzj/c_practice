#include <stdio.h>


#define nums 6


void print_array(int *array, int size) {
	int i;

	for (i = 0; i < size; i++) {
		printf("%d ", array[i]);
	}
	printf("\n");
}

void flower(int start, int end) {
	int n;

	for (n = start; n <= end; n++) {
		int hundreds = n / 100;
		int tens = (n / 10) % 10;
		int ones = n % 10;

		if (n == hundreds * hundreds * hundreds +
				 tens * tens * tens +
				 ones * ones * ones) {
			printf("%d ", n);
		}
	}
	printf("\n");
}

void bubble_sort(int *source, int size) {
	int arr[nums];
	int i;
	int j;

	for (i = 0; i < size; i++) {
		arr[i] = source[i];
	}

	for (i = 0; i < size - 1; i++) {
		for (j = 0; j < size - 1 - i; j++) {
			if (arr[j] > arr[j + 1]) {
				int temp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp;
			}
		}
	}

	print_array(arr, size);
}

void selection_sort(const int source[], int size) {
	int arr[nums];
	int i;

	for (i = 0; i < size; i++) {
		arr[i] = source[i];
	}

	for (i = 0; i < size - 1; i++) {
		int idx = i;
		int j;

		for (j = i + 1; j < size; j++) {
			if (arr[j] < arr[idx]) {
				idx = j;
			}
		}

		if (idx != i) {
			int temp = arr[i];
			arr[i] = arr[idx];
			arr[idx] = temp;
		}
	}

	print_array(arr, size);
}

void multipletable(int max) {
	int x;

	for (x = 1; x <= max; x++) {
		int y;

		for (y = 1; y <= x; y++) {
			printf("%d*%d=%-2d ", y, x, y * x);
		}
		printf("\n");
	}
}

int main(void) {
	int a[nums] = {23, 8, 15, 42, 4, 16};

	print_array(a, nums);
	flower(0, 500);
	bubble_sort(a, nums);
	selection_sort(a, nums);
	multipletable(6);

	return 0;
}
