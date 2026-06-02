#include "tree.h"


int stree_create(NODE** root, DATA data)
{
    if(*root != NULL)
    {
        puts("tree exists");
        return -1;
    }
    NODE* pNew = (NODE*)malloc(sizeof(NODE));
    if(pNew == NULL){
        perror("malloc failed");
        return -1;
    }
    pNew->data = data;
    pNew->left = NULL;
    pNew->right = NULL;
    *root = pNew;

    return 0;
}

int stree_add(NODE* root, DATA data)
{
    if(root == NULL)
        return -1;
    if(data < root->data){
        if(root->left == NULL){
            NODE* pNew = (NODE*)malloc(sizeof(NODE));
            if(pNew == NULL){
                perror("malloc failed");
                return -1;
            }
            pNew->data = data;
            pNew->left = NULL;
            pNew->right = NULL;
            root->left = pNew;
            return 0;
        }
        return stree_add(root->left, data);
    }
    else if(data > root->data){
        if(root->right == NULL){
            NODE* pNew = (NODE*)malloc(sizeof(NODE));
            if(pNew == NULL){
                perror("malloc failed");
                return -1;
            }
            pNew->data = data;
            pNew->left = NULL;
            pNew->right = NULL;
            root->right = pNew;
            return 0;
        }
        return stree_add(root->right, data);
    }
    return -1;
}

// 前序遍历
void stree_preOrderShow(NODE* root)
{
    if(root == NULL)
        return;
    printf("%d ", root->data);
    stree_preOrderShow(root->left);
    stree_preOrderShow(root->right);
}

int stree_midOrderShow(NODE* root)
{
    if(root == NULL)
        return -1;
    stree_midOrderShow(root->left);
    printf("%d ", root->data);
    stree_midOrderShow(root->right);
    return 0;
}

int stree_postOrderShow(NODE* root)
{
    if(root == NULL)
        return -1;
    stree_postOrderShow(root->left);
    stree_postOrderShow(root->right);
    printf("%d ", root->data);
    return 0;
}



int stree_free(NODE* root)
{
    if(root == NULL)
        return -1;
    stree_free(root->left);
    stree_free(root->right);
    free(root);
    return 0;
}

NODE* stree_find(NODE* root, DATA finddata)
{   

if(root == NULL)
    return NULL;
int flag = root->data -finddata;
if(flag == 0)//找到了
    return root;
else if(flag > 0)//应该在左子树找
    return stree_find(root->left, finddata);
else//应该在右子树找
    return stree_find(root->right, finddata);
}

NODE* findMin(NODE* root)
{
    if(root == NULL)
        return NULL;
    while(root->left != NULL)
    {
        root = root->left;
    }
    return root;
}
    
// 删除节点
void stree_delete(NODE** root, DATA delData)
{
    if(*root == NULL)
    {
        puts("not found");
        return;
    }
    //
    int flag = (*root)->data - delData;

    if(flag > 0)
    {
        // 应该在左子树找
        stree_delete(&(*root)->left, delData);
    }
    else if(flag < 0)
    {
        // 应该在右子树找
        stree_delete(&(*root)->right, delData);
    }
    else
    {
        //
        NODE* nodeToDelete = *root;
        if(nodeToDelete->left == NULL)
        {
            // 没有左子树
            *root = (*root)->right;
            printf("delete %d\n", nodeToDelete->data);
            free(nodeToDelete);
        }
        else if(nodeToDelete->right == NULL)
        {
            // 只有左子树
            *root = (*root)->left;
            printf("delete %d\n", nodeToDelete->data);
            free(nodeToDelete);
        }
        else
        {
            // 有左右子树
            //查找右子树的最小节点，或左子树的最大节点
            NODE* minNode = findMin((*root)->right);
            // 用最小节点的数据替换当前节点的数据
            (*root)->data = minNode->data;
            // 删除最小节点
            stree_delete(&(*root)->right, minNode->data);
        }
    }
}

int stree_searchData(NODE* root, DATA searchData)
{
    if(root == NULL)
        return -1;
    int flag = root->data - searchData;
    if(flag == 0)
        return 0;
    else if(flag > 0)
        return stree_searchData(root->left, searchData);
    else
        return stree_searchData(root->right, searchData);
}

// int stree_upDate(NODE* root, DATA olaData, DATA findData)
// {
//     NODE* findNode = stree_searchData(root, olaData);
//     if(findNode == NULL)
//     {
//         puts("not found");
//         return -1;
//     }
//     // 删除旧数据
//     findNode->data = newData;
//     return 0;

// }

//旧数据删除 新数据添加
int stree_updateData(NODE* root, DATA oldData, DATA newData)
{
    NODE* findNode = stree_find(root, oldData);
    if(findNode == NULL)
    {
        puts("not found");
        return -1;
    }
    // 删除旧数据
    stree_delete(&root, oldData);
    // 添加新数据
    stree_add(root, newData);
    return 0;
}
