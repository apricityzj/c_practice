#include "seq_stack.h"

int main()
{
    SeqStack stack;
    int r = 0;

    r = init_stack(&stack, 2);
    printf("%d", r);

    
    return 0;
}