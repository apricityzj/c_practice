#ifndef SCORE_H
#define SCORE_H
#include "game.h"

//排行榜节点结构体
typedef struct ScoreNode {
    Player data;
    struct ScoreNode *next;
} ScoreNode;

void   rank_add(Player p);//添加玩家成绩到排行榜
void   rank_show(void);//显示排行榜
void   rank_free(void);//释放排行榜内存
void   rank_sort(void);//对排行榜进行排序
ScoreNode *rank_get_head(void);  //获取链表头
//排行榜文件操作
void rank_save_to_file(const char *filename);
void rank_load_from_file(const char *filename);


#endif