#include "sclist.h"

// 创建新节点
static NODE *sclist_createNewNode(DATA data)
{
    // 动态申请内存
    NODE *pNew = (NODE *)malloc(sizeof(NODE));
    // 非空校验
    if (pNew == NULL)
    {
        perror("malloc failed");
        return NULL;
    }
    // 初始化结构体成员
    pNew->data = data;
    pNew->next = NULL;
    return pNew;
}

// 根据给定的指针获取相对于它的最后一个节点的地址
NODE *sclist_findTail(NODE *node)
{
    if (node == NULL)
    {
        puts("sclist is empty");
        return NULL;
    }
    // 定义当前指针指向node
    NODE *current = node;
    while (current->next != node)
    {
        current = current->next;
    }
    // current就是要找到尾节点
    return current;
}

// 1.初始化头节点
int sclist_create(NODE **head, DATA data)
{
    // 判断头节点是否存在
    if (*head != NULL)
    {
        // 头节点存在，无需创建
        puts("头结点存在，无需创建");
        return -1;
    }
    // 头节点不存在，新节点作为头节点
    NODE *pNew = sclist_createNewNode(data);
    if (pNew == NULL)
        return -1;
    // 头节点的next指向字节
    pNew->next = pNew;
    // 唯一的新节点作为头节点
    *head = pNew;
    return 0;
}

// 3.遍历链表中节点上的数据
void sclist_showAll(NODE *head)
{
    // 判断头节点是否存在
    if (head == NULL)
    {
        // 头节点不存在，就友好提醒并返回
        puts("sclist is empty");
        return;
    }
    // 定义当前指针指向头节点
    NODE *current = head;
    // 循环变量链表中节点
    do
    {
        // 打印当前节点上的数据
        printf("%p--%d--%p, ", current, current->data, current->next);
        // 当前指针移动到下一个节点处
        current = current->next;
    } while (current != head);
    printf("\n");
}

// 4.新增数据---因为是循环链表，所以不分头插还是尾插
int sclist_insert(NODE **head, DATA newData)
{
    // 创建新节点
    NODE *pNew = sclist_createNewNode(newData);
    if (pNew == NULL)
        return -1;

    // 判断头节点是否存在
    if (*head == NULL)
    {
        // 头节点不存在链表为空；有两种处理方案：1.新节点作为头节点；2.友好提醒后返回插入失败的标记
        // 方案1.新节点作为头节点
        //  pNew->next = pNew;
        //  *head = pNew;
        //  return 0;

        // 方案2.友好提醒后返回插入失败的标记
        puts("sclist is empty");
        // 回收pNew
        free(pNew);
        pNew = NULL;
        return -1;
    }

    // 头节点存在； 方案: 在尾节点的后方插入数据
    //  方案: 在尾节点的后方插入数据
    NODE *tailNode = sclist_findTail(*head);

    // 给尾节点的后方插入新节点
    tailNode->next = pNew;
    pNew->next = *head;
    return 0;
}

// 6.新增数据---使用指针尾随思想实现中间插入数据--难
// 在找到数据的前方插入新数据节点
int sclist_addMiddle2(NODE **head, DATA data, DATA newData)
{
    //判断头节点是否存在
    if(*head == NULL)
    {
        puts("sclist is empty");
        return -1;
    }
    //头节点存在
    //创建新节点
    NODE* pNew = sclist_createNewNode(newData);
    //调用函数查找尾节点
    NODE* tailNode = sclist_findTail(*head);

    //初始化当前指针和尾随指针
    NODE* current = *head;
    NODE* follow = NULL;

    //遍历链表中的节点
    while (current != NULL)
    {
        //根据给定的数据查找插入位置
        // if(current->data == data)
        if(memcmp(&current->data, &data, sizeof(data))==0)
        {
            pNew->next = current;
            //在链表中找到要插入的位置
            if(follow == NULL)
            {
                //要插入的位置在头节点的前方
                // pNew->next = current;
                *head = pNew;
                tailNode->next = pNew;
                // return 0;
            }
            else
            {
                //要插入的位置在中间节点或者尾节点的前方
                //  pNew->next = current;
                follow->next = pNew;
                // return 0;
            }
            return 0;
        }

        //指针尾随
        follow = current;
        current = current->next;
        //判断当前指针是否等于头
        if(current == *head)
            //current再次等于头，表示已经遍历了链表中的所有节点
            break;
    }
    //链表中没有招到指定数据的节点
    puts("没有找到插入位置");
    free(pNew);
    pNew = NULL;
    return -1;
}


// 9.删除数据---删除指定数据的节点
int sclist_deleteNode(NODE **head, DATA delData)
{
    //判断头节点是否存在
    if(*head == NULL)
    {
        puts("sclist is empty");
        return -1;
    }
    //头节点存在
    //查找尾节点
    NODE* tailNode = sclist_findTail(*head);
    //初始化当前指针和尾随指针
    NODE* current = *head;
    NODE* follow = tailNode;
    //遍历链表
    while(current != NULL)
    {
        //判断当前节点处的数据和要删除的数据是否相同
        if(memcmp(&current->data, &delData, sizeof(delData)) == 0)
        {
            //链表中找到要删除的数据
            //判断头节点是否是唯一的头节点
            // if(*head == tailNode)
            if(*head == (*head)->next)
            {
                //是唯一的头节点
                free(current);
                current = NULL;
                //头指针置为NULL
                *head = NULL;
                return 0;
            }

            //判断待删除的节点是否是头节点
            if(follow == tailNode && current != tailNode)
            {
                //链表中有1个以上(>1)的节点, 并且要删除的是头节点
                *head = current->next;
                // follow->next = current->next;
                // free(current);
                // current = NULL;
                // return 0;
            }
            //待删除的是中间节点或者尾节点
            follow->next = current->next;
            free(current);
            current = NULL;
            return 0;
        }

        //指针尾随操作，移动当前指针
        follow = current;
        current = current->next;
        //当前指针再次遇到头节点，表示遍历了链表中的所有节点
        if(current == *head)
            break;
    }
    //没有找到要删除的数据
    puts("链表中没有找到要删除的数据");
    return -1;
}


// // 8.删除数据---删除指定数据所在的节点
// int sclist_deleteNode(NODE **head, DATA posData)
// {
//     if (*head == NULL)
//     {
//         // 头指针为空，头节点不存在，链表为空
//         puts("sclist is empty");
//         return -1;
//     }
//     // 调用函数获取尾节点的地址
//     NODE *tailNode = sclist_findTail(*head);
//     // 初始化当前指针和尾随指针
//     NODE *current = *head;
//     // NODE* follow = NULL;
//     NODE *follow = tailNode;
//     // 遍历链表
//     while (current != NULL)
//     {
//         // 判断当前节点上的数据是否等于posData
//         if (memcmp(&current->data, &posData, sizeof(DATA)) == 0)
//         {
//             // 判断待删除的节点是否是头节点
//             if (follow == tailNode)
//             {
//                 // 待删除的就是头节点
//                 // 判断是否是唯一节点
//                 if (current == tailNode)
//                 {
//                     // //唯一的头节点
//                     free(current);
//                     current=NULL;
// //                   将头指针设置为NULL
//                      *head = NULL;
//                     return 0;
//                 }
//                 else
//                 {
//                     // 非唯一的头节点
//                     // 移动头指针到下一个节点处
//                     *head = current->next;
//                     // 尾节点的后驱指针指向新节点
//                     follow->next = *head;
//                     // //回收当前指针指向的节点
//                     free(current);
//                     current=NULL;
//                     return 0;
//                 }
//             }
//             else
//             {
//                 // 待删除的是中间节点或者尾部节点
//                 follow->next = current->next;
//                 free(current);
//                 current=NULL;
//                 return 0;
//             }
//         }
//         // 指针尾随
//         follow = current;
//         current = current->next;
//         // 判断当前指针是否移动到头节点
//         if (current == *head)
//         {
//             break;
//         }
//     }
//     // 要删除的数据在链表中不存在
// puts("删除失败，要删除的数据在链表中不存在");
// return -1;
// }
