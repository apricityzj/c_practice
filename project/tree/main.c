#include "tree.h"

int main()
{
    int r = 0;
    NODE* root = NULL;

    // 创建根节点
    r = stree_create(&root, 50);
    printf("create root, r = %d\n", r);
    printf("root->data = %d\n\n", root->data);

    // 添加节点
    int datas[] = {30, 70, 20, 40, 60, 80, 10, 25, 35, 90};
    int n = sizeof(datas) / sizeof(datas[0]);
    for(int i = 0; i < n; i++){
        r = stree_add(root, datas[i]);
        printf("add %d, r = %d\n", datas[i], r);
    }

    // 三种遍历
    printf("\npreOrder:  ");
    stree_preOrderShow(root);
    printf("\n");

    printf("midOrder:  ");
    stree_midOrderShow(root);
    printf("\n");

    printf("postOrder: ");
    stree_postOrderShow(root);
    printf("\n\n");

    // 查找
    NODE* found = stree_find(root, 40);
    if(found != NULL)
        printf("find 40: found, data = %d\n", found->data);
    else
        printf("find 40: not found\n");

    found = stree_find(root, 100);
    if(found != NULL)
        printf("find 100: found, data = %d\n", found->data);
    else
        printf("find 100: not found\n");

    // 搜索存在性
    printf("\nsearchData 35: %d\n", stree_searchData(root, 35));
    printf("searchData 99: %d\n", stree_searchData(root, 99));

    // 更新数据
    printf("\nupdate 20 -> 25 (重复, 应失败):\n");
    stree_updateData(root, 20, 25);

    printf("\nupdate 20 -> 45:\n");
    stree_updateData(root, 20, 45);
    printf("midOrder after update: ");
    stree_midOrderShow(root);
    printf("\n");

    // 删除节点
    printf("\ndelete 30 (有两个子节点):\n");
    stree_delete(&root, 30);
    printf("midOrder after delete 30: ");
    stree_midOrderShow(root);
    printf("\n");

    printf("\ndelete 90 (叶子节点):\n");
    stree_delete(&root, 90);
    printf("midOrder after delete 90: ");
    stree_midOrderShow(root);
    printf("\n");

    printf("\ndelete 60 (有一个子节点):\n");
    stree_delete(&root, 60);
    printf("midOrder after delete 60: ");
    stree_midOrderShow(root);
    printf("\n");

    // 释放整棵树
    printf("\nfree tree:\n");
    r = stree_free(root);
    printf("stree_free r = %d\n", r);

    return 0;
}
