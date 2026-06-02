#include "singlelist.h"

//1.初始化头节点
NODE* slist_create(DATA data)
{
    //动态申请内存
    NODE* pNew = (NODE*)malloc(sizeof(NODE));
    //非空校验
    if(pNew == NULL)
    {
        perror("malloc failed");
        return NULL;
    }
    //初始化结构体成员
    pNew->data = data;
    pNew->next = NULL;
    return pNew;
}

//2.新增数据---头插法
int slist_addHead(NODE** head, DATA newData)
{
    //申请内存
     //动态申请内存
    NODE* pNew = (NODE*)malloc(sizeof(NODE));
    //非空校验
    if(pNew == NULL)
    {
        perror("malloc failed");
        return -1;
    }
    //初始化新节点的成员
    pNew->data = newData;
    pNew->next = NULL;

    //判断头节点是否存在
    if(*head == NULL)
    {
        //头指针为空，说明头节点不存在；
        //处理方案有两种：1.新节点作为头节点；2.直接返回失败标记

        // //方案1.新节点作为头节点；
        // *head = pNew;
        // return 0;

        //方案2.直接返回失败标记
        free(pNew);
        pNew = NULL;
        puts("头节点不存在");
        return -1;
    }
    //头节点存在
    //新节点的后驱指针指向原头节点
    pNew->next = *head;
    //新节点作为新的头节点
    *head = pNew;
    return 0;
}

//3.遍历链表中节点上的数据
void slist_showAll(NODE* head)
{
    //判断头节点是否存在
    if(head == NULL)
    {
        //头节点不存在；
        puts("slist is empty");
        return ;
    }
    //头节点存在
    NODE* p = head;
    while (p != NULL)
    {
        //打印p指向的节点上的数据
        printf("%p--%d--%p, ", p, p->data, p->next);
        //移动指针p到下一个节点处
        p = p->next;
    }
    printf("\n");
}

//4.新增数据---尾插法
int slist_addTail(NODE* head, DATA newData)
{
    //1.判断头节点是否存在
    if(head == NULL)
    {
        //头节点不存在
        puts("slist is empty");
        return -1;
    }
    //2.头节点存在
    //查找尾节点
    NODE* p = head;
    while (p->next != NULL)
    {
        //移动p指针到下一个节点处
        p = p->next;
    }
    //p的next为空，表示p指向尾节点
    //创建新节点并初始化
    
    //动态申请内存
    NODE* pNew = (NODE*)malloc(sizeof(NODE));
    //非空校验
    if(pNew == NULL)
    {
        perror("malloc failed");
        return -1;
    }
    //初始化新节点的成员
    pNew->data = newData;
    pNew->next = NULL;

    //新节点链到尾节点上(pNew就作为新的尾节点)
    p->next = pNew;
    return 0; 
}

//5.使用 "指针尾随" 思想实现尾部插入数据--稍微难
int slist_addTail2(NODE* head, DATA newData)
{
    //1.判断头节点是否存在
    if(head == NULL)
    {
        //头节点不存在
        puts("slist is empty");
        return -1;
    }
    //查找尾节点---使用指针尾随思想
    /*
    指针尾随思想：
        定义两个指针变量current, follow;
        让current刚开始指向头节点，follow指向空NULL的位置
        循环移动两个指针：
            follow移动到current的位置
            current移动到它的下一个位置
        循环直达current为空NULL是结束，此时的follow就指向尾节点
    */
    NODE* current = head;
    NODE* follow = NULL;
    while (current != NULL)
    {
        follow = current;
        current = current->next;
    }
    //follow指向尾节点
    //创建新节点并初始化
    NODE* pNew = (NODE*)malloc(sizeof(NODE));
    if(pNew == NULL)
    {
        perror("malloc failed");
        return -1;
    }
    pNew->data = newData;
    pNew->next = NULL;
    //将新节点链到尾节点 
    follow->next = pNew;

    return 0;    
}

//6.新增数据---在指定数据的后方插入新节点
/*
data:
    100 -- 链表中没有
    链表中存在data,-- 两个节点中间插入
    11  
    10
    13
    链表中存在data,-- 尾部插入新节点
    21
*/ 
int slist_addMiddle(NODE* head,DATA data,  DATA newData)
{
    //1.判断头节点是否存在，如果不存在，直接返回
    if(head == NULL)
    {
        //头节点不存在
        puts("slist is empty");
        return -1;
    }
    //创建新节点
    NODE* pNew =  slist_create(newData);
    if(pNew==NULL)
        return -1;    

    //2.指针尾随思想查找data
    NODE* current = head;
    while (current != NULL)
    {
        //判断当前节点上的数据是否等于指定的数据
        // if(current->data == data)
        // if(current.data.age == data.age)
        // if(strcmp(current->data.name, data.name) == 0)
        if(memcmp(&current->data, &data, sizeof(data)) == 0)
        {
            //当前节点上的数据和参数数据相同---找到了插入位置
            if(current->next == NULL)
            {   
                // 链表中存在data： 21,-- 尾部插入新节点
                // current->next = pNew;
                // return 0;
            }
            else
            {
                //链表中存在data： 11， 10， 13-- 两个节点中间插入
                NODE* p = current->next;  //c--p之间插入数据
                pNew->next = p;
                // current->next = pNew;
                // return 0;
            }
            current->next = pNew;
            return 0;
        }
        current = current->next;
    }
    //链表中不存在data， 返回插入失败标记
    free(pNew);
    pNew = NULL;
    puts("指定是数据在链表中不存在，插入失败");
    return -1;
}

//指针尾随思想，在current的前方插入数据即在follow和current之间插入数据
/*
data:
    100 -- 链表中没有
    链表中存在data,-- 两个节点中间插入
    11  
    10
    13
    链表中存在data,-- 尾部插入新节点
    21
*/
//在指定数据的前方插入新节点
int slist_addMiddle2(NODE** head,DATA data,  DATA newData)
{
    //1.判断头节点是否存在，如果不存在，直接返回
    if(*head == NULL)
    {
        //头节点不存在
        puts("slist is empty");
        return -1;
    }
    //创建新节点
    NODE* pNew =  slist_create(newData);
    if(pNew==NULL)
        return -1;    

    //2.指针尾随思想查找data
    NODE* current = *head;
    NODE* follow = NULL;
    while (current != NULL)
    {
        //判断当前节点上的数据是否等于指定的数据
        // if(current->data == data)
        // if(current.data.age == data.age)
        // if(strcmp(current->data.name, data.name) == 0)
        if(memcmp(&current->data, &data, sizeof(data)) == 0)
        {

            if(follow == NULL)
            {
                //要插入的位置在链表头节点的前方
                *head = pNew;
                // pNew->next = current;
                // return 0;   
            }
            else
            {
                //要插入的位置在两个节点的中间或者尾节点的前方
                follow->next = pNew;
                // pNew->next = current;
                //return 0;
            }
            pNew->next = current;
            return 0;
        }
        //指针尾随操作
        follow = current;
        current = current->next;
    }
    //链表中不存在data， 返回插入失败标记
    free(pNew);
    pNew = NULL;
    puts("指定是数据在链表中不存在，插入失败");
    return -1;
}

//7.查询数据---查询指定数据所在节点的地址
NODE* slist_findNode(NODE* head, DATA posData)
{
    //定义变量存储当前头节点的地址
    NODE* current = head;
    //循环遍历链表找指定数据的节点
    while(current != NULL)
    {
        //查找链表中的节点上的数据和指定数据相同
        if(current->data==posData)
        {
            return current;
        }
        //移动当前指针到下一个节点处
        current = current->next;
    }
    //链表中没有招到指定数据的节点
    puts("链表中没有招到指定数据posData的节点");
    return NULL;
}

//8.更新数据---修改指定数据节点上的数据如果找不到给用户提示
int slist_updateNode(NODE* head, DATA posData, DATA newData)
{
    //调用函数查询指定数据的节点地址
    NODE* posNode =  slist_findNode(head, posData);
    if (posNode == NULL)
        return -1;
    //找到要修改的数据节点的地址，用新值替换旧值
    posNode->data = newData;
    return 0;
}

//9.删除数据---删除指定数据的节点
int slist_deleteNode(NODE** head, DATA delData)
{
    //校验链表是否为空
    if(*head == NULL)
    {
        //链表为空，友好提醒后直接返回失败标记-1
        puts("slist is empty");
        return -1;
    }
    //链表不为空
    //使用指针尾随思想遍历链表查找指定数据的节点
    NODE* current = *head;
    NODE* follow = NULL;
    while (current != NULL)
    {
        //判断当前节点上的数据是否等于要删除的数据
        // if(current->data==delData)
        if(memcmp(&current->data, &delData, sizeof(delData)) == 0)
        {
            //在链表中找到要删除的数据了
            if(follow == NULL)
            {
                //要删除的是头节点
                *head = current->next;
                // free(current);
                // current = NULL;
                // return 0;
            }
            else
            {
                //要删除的是中间节点或者尾节点
                follow->next = current->next;
                // free(current);
                // current = NULL;
                // return 0;
            }
            free(current);
            current = NULL;
            //删除成功后返回成功标记0
            return 0;
        }

        //指针尾随
        follow = current;
        current = current->next;
    }
    //要删除的数据在链表中不存在
    puts("要删除的数据在链表中不存在");
    return -1;
}

//10.清空链表中所有节点
void slist_clear(NODE** head)
{
    //初始化当前指针和尾随指针
    NODE* current = *head;
    NODE* follow = NULL;
    //循环遍历
    while (current != NULL)
    {
        //尾随指针移动到当前指针位置
        follow = current;
        //当前指针移动到下一个节点处
        current = current->next;
        //测试代码
        printf("---free--- %d\n", follow->data);
        //回收follow指向的节点
        free(follow);
        follow = NULL;
    }
    //将最后唯一的头指针置为空
    *head = NULL;
}