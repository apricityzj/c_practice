#include <stdio.h>
#include <string.h>


typedef struct {
	char line[32];   
	char start[32];  
	char end[32];    
	int km;        
} bus;


int main(void) {
	char in[100] = {0};
	char out[100] = {0};


	printf("输入字符");
	fgets(in, sizeof(in), stdin);

	FILE *fp = fopen("task2.txt", "w");
	fputs(in, fp);
	fclose(fp);

	fp = fopen("task2.txt", "r");
	fgets(out, sizeof(out), fp);
	fclose(fp);

	fputs(out, stdout);
	printf("%s\n", strcmp(in, out) == 0 ? "yes":"no");


	bus a[4] = {
		{"Line1", "A", "B", 12},
		{"Line2", "C", "D", 18},
		{"Line3", "E", "F", 25},
		{"Line4", "G", "H", 30}
	};
	bus b[4] = {0};
	int i;
	int ok = 1;

	fp = fopen("task3.txt", "w");
	for (i = 0; i < 4; i++) {
		fprintf(fp, "%s,%s,%s,%d\n", a[i].line, a[i].start, a[i].end, a[i].km);
	}
	fclose(fp);

	fp = fopen("task3.txt", "r");
	for (i = 0; i < 4; i++) {
		fscanf(fp, "%31[^,],%31[^,],%31[^,],%d\n", b[i].line, b[i].start, b[i].end, &b[i].km);
	}
	fclose(fp);

    for (i = 0; i < 4; i++) {
        if (strcmp(a[i].line, b[i].line) != 0 || strcmp(a[i].start, b[i].start) != 0 ||
            strcmp(a[i].end, b[i].end) != 0 || a[i].km != b[i].km) {
            printf("no\n");
            break;
        }else {
            printf("%dyes\n",i+1);
        }
    }
	return 0;
}
