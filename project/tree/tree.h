#ifndef __TREE_H
#define __TREE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef int DATA;

typedef struct node
{
    // 数据域
    DATA data;
    // 左右子树指针
    struct node* left;
    struct node* right;
}NODE;

int stree_create(NODE** root, DATA data);

int stree_add(NODE* root, DATA data);

// 前序遍历(根左右)
void stree_preOrderShow(NODE* root);
// 中序遍历(左根右)
int stree_midOrderShow(NODE* root);
// 后序遍历(左右根)
int stree_postOrderShow(NODE* root);

NODE* stree_find(NODE* root, DATA finddata);
int stree_searchData(NODE* root, DATA searchData);
int stree_updateData(NODE* root, DATA oldData, DATA newData);
void stree_delete(NODE** root, DATA delData);
int stree_free(NODE* root);
NODE* findMin(NODE* root);



#endif