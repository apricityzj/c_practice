#include "node.h"

struct _node node1 = {10, NULL};
struct _node node2 = {20, NULL};
struct _node node3 = {30, NULL};
struct _node node4 = {40, NULL};
struct _node node5 = {50, NULL};
struct _node node6 = {60, NULL};
struct _node *pcurrent = &node1;

void pnode_init(void) {
    node1.next = &node2;
    node2.next = &node3;
    node3.next = &node4;
    node4.next = &node5;
    node5.next = &node6;
    node6.next = NULL;
}