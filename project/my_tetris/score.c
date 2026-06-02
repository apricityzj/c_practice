#include "score.h"
#include <string.h>

static ScoreNode *head = NULL;   // 链表头指针

//添加玩家成绩到排行榜 头
void rank_add(Player p) {
    ScoreNode *node = (ScoreNode *)malloc(sizeof(ScoreNode));  // 动态分配
    if (!node) {
        printf("rank_add: malloc failed.\n");
        return;
    }
    node->data = p;
    node->next = head;     // 新节点插入头部
    head = node;
    rank_sort();    // 插入后重新排序
}

// //显示排行榜
// void rank_show(void) {
//     printf("\n========== Leaderboard ==========\n");
//     if (!head) {
//         printf("No records.\n");
//         printf("=================================\n");
//         return;
//     }

//     int rank = 1;
//     for (ScoreNode *cur = head; cur != NULL; cur = cur->next) {
//         printf("%2d. Name:%-12s Score:%-6d Level:%-3d Lines:%-4d\n",
//                rank,
//                cur->data.name,
//                cur->data.score,
//                cur->data.level,
//                cur->data.lines);
//         rank++;
//     }
//     printf("=================================\n");
// }

//释放排行榜内存
void rank_free(void) {
    ScoreNode *cur = head;
    while (cur) {
        ScoreNode *next = cur->next;
        free(cur);
        cur = next;
    }
    head = NULL;
}

//对排行榜冒泡排序
void rank_sort(void) {
    if (!head || !head->next) {
        return;
    }

    int swapped;
    do {                                                                      
        swapped = 0;
        for (ScoreNode *cur = head; cur->next != NULL; cur = cur->next) {
            if (cur->data.score < cur->next->data.score) {
                Player tmp = cur->data;
                cur->data = cur->next->data;
                cur->next->data = tmp;
                swapped = 1;
            }
        }
    } while (swapped);
}

//获取排行榜 外部访问
ScoreNode *rank_get_head(void) {
    return head;
}

// 保存排行榜到文件
void rank_save_to_file(const char *filename) {
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("无法保存排行榜到文件: %s\n", filename);
        return;
    }
    for (ScoreNode *cur = head; cur; cur = cur->next) {
        fprintf(fp, "%s %d %d %d\n", cur->data.name, cur->data.score, cur->data.level, cur->data.lines);
    }
    fclose(fp);
    rank_free();
}

// 从文件加载排行榜
void rank_load_from_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        // 文件不存在不报错，直接返回
        return;
    }
    char name[32];
    int score, level, lines;
    while (fscanf(fp, "%31s %d %d %d", name, &score, &level, &lines) == 4) {
        Player p;
        strncpy(p.name, name, sizeof(p.name)-1);
        p.name[sizeof(p.name)-1] = '\0';
        p.score = score;
        p.level = level;
        p.lines = lines;
        rank_add(p); // 复用已有插入函数
    }
    fclose(fp);
}

