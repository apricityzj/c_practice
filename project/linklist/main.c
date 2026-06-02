#include <stdio.h>

#include "linked_list.h"

int main(void)
{
    LinkedList list;
    list_init(&list);

    list_push_back(&list, 10);
    list_push_back(&list, 20);
    list_push_front(&list, 5);
    list_insert_at(&list, 2, 15);

    list_print(&list);

    // Node *found = list_find(&list, 20);
    // if (found != NULL) {
    //     printf("found: %d\n", found->value);
    // } else {
    //     printf("not found\n");
    // }

    // list_remove_value(&list, 15);
    // list_remove_value(&list, 5);

    // list_print(&list);

    // list_clear(&list);
    // list_print(&list);

    return 0;
}
