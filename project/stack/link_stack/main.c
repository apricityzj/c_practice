#include "link_stack.h"

int main(void) {
    LinkedStack stack;
    // 初始化栈
    int r;
    r = initStack(&stack);
    // 入栈
    r = push(&stack, 10);
    r = push(&stack, 20);
    r = push(&stack, 30);
    // 出栈
    DATA data = 0;
    pop(&stack, &data);
    printf("pop data: %d\n", data);
    pop(&stack, &data);
    printf("pop data: %d\n", data);
    pop(&stack, &data); 
    printf("pop data: %d\n", data);

    destroy(&stack);

    return 0;
}