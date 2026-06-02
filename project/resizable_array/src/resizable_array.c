#include "resizable_array.h"
#include <stdio.h>
#include <stdlib.h>


// typedef struct{
//     int *array;
//     int size;
// }Array;


Array array_create(int init_size)
{
    Array a;
    a.size = init_size;
    a.array = (int *)malloc(init_size * sizeof(int));
    return a;
}

void array_free(Array *a)
{
    free(a->array);
    a->array = NULL;
    a->size = 0;
}

// 封装
int array_size(const Array *a)
{
    return a->size;
}

int *array_at(Array *a, int index)
{
    if(index > a->size){
        array_inflate(a, index - a->size);
    }
    return &(a->array[index]);
}

int array_get(const Array *a, int index)
{
      return a->array[index];
}

void array_set(Array *a, int index, int value)
{
    a->array[index] = value;
}

 void array_inflate(Array *a,int add_size)
{ 
    int *p = (int*)malloc((sizeof(int))*(a->size + add_size));
    int i;
    for(i = 0; i < a->size; i++){
        p[i] = a->array[i];
    }
    free(a->array);
    a->array = p;
    a->size += add_size;
}
