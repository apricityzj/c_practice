#include <stdio.h>


enum hi{hello,hey,hii,num};


struct point{
    int x;
    int y;
    char name[100];
};

struct point data[10] ={ {1,2,"apri"},
                         {3,4,"banana"},
                         {5,6,"cat"} };      


struct point *getstruct(struct point *p);
void output(struct point p);

int main(){
    // struct point p1;
    // getstruct(&p1);
    // output(*getstruct(&p1));
    for(int i = 0; i < 3; i++)
        printf("%d %d %s\n", data[i].x, data[i].y, data[i].name);

}

struct point *getstruct(struct point *p){
    scanf("%d", &p -> x);
    scanf("%d", &p -> y);
    scanf("%s", p -> name);
    printf("%d %d %s\n", p -> x, p -> y, p -> name);
    return p;
}
    
void output(struct point p){
    printf("%d %d %s\n", p.x, p.y, p.name);
}