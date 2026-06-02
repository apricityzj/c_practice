#include <stdio.h>
#include <stdlib.h>
// /**
//  * Definition for singly-linked list.
//  * struct ListNode {
//  *     int val;
//  *     struct ListNode *next;
//  * };
//  * 
//  * 给你两个 非空 的链表，表示两个非负的整数。它们每位数字都是按照 逆序 的方式存储的，并且每个节点只能存储 一位 数字。

// 请你将两个数相加，并以相同形式返回一个表示和的链表。

// 你可以假设除了数字 0 之外，这两个数都不会以 0 开头。

// 输入：l1 = [2,4,3], l2 = [5,6,4]
// 输出：[7,0,8]
// 解释：342 + 465 = 807.
// 示例 2：

// 输入：l1 = [0], l2 = [0]
// 输出：[0]
// 输入：l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9]
// 输出：[8,9,9,9,0,0,0,1]

// 每个链表中的节点数在范围 [1, 100] 内
// 0 <= Node.val <= 9
// 题目数据保证列表表示的数字不含前导零
//  */

//  struct ListNode {
//      int val;
//      struct ListNode *next;
//   };


/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
// l1 和 l2 为当前遍历的节点，carry 为进位
// struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
//     struct ListNode *head = NULL, *tail = NULL;
//     int carry = 0;
// while(l1||l2){
//     int carry = 0;
//     int n1 = l1 ? l1->val : 0;
//     int n2 = l2 ? l2->val : 0;
    
//     int sum = n1 + n2 + carry;
//     carry = sum / 10;


     
//     if(!head){
//         head = tail = malloc(sizeof(struct ListNode));
//         head->val = sum % 10;
//         tail->next = NULL;
//     }else{
//         tail->next = malloc(sizeof(struct ListNode));
//         tail->next->val = sum % 10;
//         tail = tail->next;
//         tail->next = NULL;
//     }


//     if(l1 != NULL)
//     {
//         l1 = l1->next;
//     }
//     if(l2 != NULL)
//     {
//         l2 = l2->next;
//     }
// }
//     if(carry > 0)
//     {
//         tail->next = malloc(sizeof(struct ListNode));
//         tail->next->val = carry;
//         tail = tail->next;
//         tail->next = NULL;
//     }

//     return head;
// }

















// typedef struct ListNode {
//      int val;
//      struct ListNode *next;
//  }ListNode;

// /**
//  * 从数组快速创建链表
//  * arr: 数组指针
//  * size: 数组大小
//  */
// ListNode* createList(int arr[], int size) {
//     if (size <= 0) return NULL;
//     ListNode *head = malloc(sizeof(ListNode));
//     head->val = arr[0];
//     head->next = NULL;
//     ListNode *current = head;
//     for (int i = 1; i < size; i++) {
//         ListNode *newNode = malloc(sizeof(ListNode));
//         newNode->val = arr[i];
//         newNode->next = NULL;
//         current->next = newNode;
//         current = newNode;
//     }
//     return head;
// }

// /**
//  * 释放链表内存
//  */
// void freeList(ListNode *head) {
//     while (head) {
//         ListNode *temp = head;
//         head = head->next;
//         free(temp);
//     }
// }

// struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
//     struct ListNode *head = NULL, *tail = NULL;
//     int carry = 0;
//     while (l1 || l2) {
//         int n1 = l1 ? l1->val : 0;
//         int n2 = l2 ? l2->val : 0;
//         int sum = n1 + n2 + carry;
//         if (!head) {
//             head = tail = malloc(sizeof(struct ListNode));
//             tail->val = sum % 10;
//             tail->next = NULL;
//         } else {
//             tail->next = malloc(sizeof(struct ListNode));
//             tail->next->val = sum % 10;
//             tail = tail->next;
//             tail->next = NULL;
//         }
//         carry = sum / 10;
//         if (l1) {
//             l1 = l1->next;
//         }
//         if (l2) {
//             l2 = l2->next;
//         }
//     }
//     if (carry > 0) {
//         tail->next = malloc(sizeof(struct ListNode));
//         tail->next->val = carry;
//         tail->next->next = NULL;
//     }
//     return head;
// }

// int main(){
//     // 快速定义链表示例
//     int arr1[] = {2, 4, 3};
//     int arr2[] = {5, 6, 4};
    
//     ListNode *l1 = createList(arr1, 3);
//     ListNode *l2 = createList(arr2, 3);

//     ListNode *result = addTwoNumbers(l1, l2);
    
//     // 打印结果
//     printf("结果: ");
//     while (result) {
//         printf("%d ", result->val);
//         result = result->next;
//     }
//     printf("\n");

//     // 释放内存
//     freeList(l1);
//     freeList(l2);

//     return 0;
// }


int main(){
    printf("我的");
    printf("我去饿");
}
