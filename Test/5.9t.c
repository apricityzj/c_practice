#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
	int age;
	char name[10];
} Student;

int age(const void *x, const void *y) {
	return ((const Student *)x)->age - ((const Student *)y)->age;
}

int name(const void *x, const void *y) {
	return strcmp(((const Student *)x)->name, ((const Student *)y)->name);
}

void task1(void) {
	Student students[] = {
		{19, "Zhang"},
		{21, "Li"},
		{18, "Wang"},
		{20, "Chen"},
		{18, "Rn"}
	};
	int count = sizeof(students) / sizeof(students[0]);

	qsort(students, count, sizeof(Student), age);
	qsort(students, count, sizeof(Student), name);

	FILE *fp = fopen("a.txt", "w");
	if (!fp) return;

	for (int i = 0; i < count; i++) {
		fprintf(fp, "%s\n", students[i].name);
	}

	fclose(fp);
}

void task2(void) {
	Student students[] = {
		{19, "Zhang"},
		{21, "Li"},
		{18, "Wang"},
		{20, "Chen"}
	};
	int count = sizeof(students) / sizeof(students[0]);

	FILE *fp = fopen("students.txt", "w");
	fwrite(students, sizeof(Student), count, fp);
	fclose(fp);

	fp = fopen("students.txt", "r");
	Student third = {0};
	fseek(fp, 2 * sizeof(Student), SEEK_SET);
	fread(&third, sizeof(Student), 1, fp);
	printf("%d %s\n", third.age, third.name);

	fclose(fp);
}

int main(void) {
	task1();
	task2();

	return 0;
}
