#include "game.h"

int shapes[TYPES][ROTATIONS][PIECE_SIZE][PIECE_SIZE] = {
    // [0] I
    {{
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0},
        {0,0,0,0}
    },{
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0}
    },{
        {0,0,0,0},
        {0,0,0,0},
        {1,1,1,1},
        {0,0,0,0}
    },{
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0},
        {0,1,0,0}
    }},
    // [1] O
    {{
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },{
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },{
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    },{
        {0,0,0,0},
        {0,1,1,0},
        {0,1,1,0},
        {0,0,0,0}
    }},
    // [2] T
    {{
        {0,0,0,0},
        {0,1,0,0},
        {1,1,1,0},
        {0,0,0,0}
    },{
        {0,0,0,0},
        {0,1,0,0},
        {0,1,1,0},
        {0,1,0,0}
    },{
        {0,0,0,0},
        {0,0,0,0},
        {1,1,1,0},
        {0,1,0,0}
    },{
        {0,0,0,0},
        {0,1,0,0},
        {1,1,0,0},
        {0,1,0,0}
    }},
    // [3] S
    {{
        {0,0,0,0},
        {0,1,1,0},
        {1,1,0,0},
        {0,0,0,0}
    },{
        {0,0,0,0},
        {0,1,0,0},
        {0,1,1,0},
        {0,0,1,0}
    },{
        {0,0,0,0},
        {0,0,0,0},
        {0,1,1,0},
        {1,1,0,0}
    },{
        {0,0,0,0},
        {1,0,0,0},
        {1,1,0,0},
        {0,1,0,0}
    }},
    // [4] Z
    {{
        {0,0,0,0},
        {1,1,0,0},
        {0,1,1,0},
        {0,0,0,0}
    },{
        {0,0,0,0},
        {0,0,1,0},
        {0,1,1,0},
        {0,1,0,0}
    },{
        {0,0,0,0},
        {0,0,0,0},
        {1,1,0,0},
        {0,1,1,0}
    },{
        {0,0,0,0},
        {0,1,0,0},
        {1,1,0,0},
        {1,0,0,0}
    }},
    // [5] J
    {{
        {0,0,0,0},
        {1,0,0,0},
        {1,1,1,0},
        {0,0,0,0}
    },{
        {0,0,0,0},
        {0,1,1,0},
        {0,1,0,0},
        {0,1,0,0}
    },{
        {0,0,0,0},
        {0,0,0,0},
        {1,1,1,0},
        {0,0,1,0}
    },{
        {0,0,0,0},
        {0,1,0,0},
        {0,1,0,0},
        {1,1,0,0}
    }},
    // [6] L
    {{
        {0,0,0,0},
        {0,0,1,0},
        {1,1,1,0},
        {0,0,0,0}
    },{
        {0,0,0,0},
        {0,1,0,0},
        {0,1,0,0},
        {0,1,1,0}
    },{
        {0,0,0,0},
        {0,0,0,0},
        {1,1,1,0},
        {1,0,0,0}
    },{
        {0,0,0,0},
        {1,1,0,0},
        {0,1,0,0},
        {0,1,0,0}
    }}
};

//棋盘
int board[BOARD_H][BOARD_W] = {0};
//当前活动方块的位置和类型
int cur_h, cur_w, cur_type, cur_rot;
//分数、总消行数、等级、当前下落速度    
int score = 0, total_lines = 0, level = 1, current_drop_speed = DROP_SPEED;
//当前玩家信息
Player current_player = {"", 0, 1, 0};

// //绘制棋盘
// void draw_board(void) {
// //当前棋盘
//     int temp[BOARD_H][BOARD_W] = {0};
//     for (int i = 0; i < BOARD_H; i++)
//         for (int j = 0; j < BOARD_W; j++)
//             temp[i][j] = board[i][j];
// //活动方块
//     for (int r = 0; r < PIECE_SIZE; r++)
//         for (int c = 0; c < PIECE_SIZE; c++)
//             if (shapes[cur_type][cur_rot][r][c])
//                 temp[cur_h + r][cur_w + c] = 1;
// //绘制
//     system("cls");
//     for (int i = 0; i < BOARD_H; i++) {
//         for (int j = 0; j < BOARD_W; j++)
//             printf(temp[i][j] ? " #" : " .");
//         printf("\n");
//     }
// }

//碰撞检测
int can_place(int type, int rot, int y, int x) {
    //遍历4*4
    for (int r = 0; r < PIECE_SIZE; r++) {
        for (int c = 0; c < PIECE_SIZE; c++) {
            //只处理方块
            if (!shapes[type][rot][r][c]) continue;
            int ry = y + r, rx = x + c;
            if (rx < 0 || rx >= BOARD_W || ry >= BOARD_H) return 0;
            if (ry < 0) continue;
            if (board[ry][rx]) return 0;
        }
    }
    return 1;
}

//尝试移动方块，成功返回1，失败返回0
//输入当前坐标和移动增量
int try_move_piece(int *py, int *px, int dy, int dx) {
    int ny = *py + dy, nx = *px + dx;
    if (can_place(cur_type, cur_rot, ny, nx)) {
        *py = ny; *px = nx;
        return 1;
    }
    return 0;
}
//移动函数
void move_left(void)  { try_move_piece(&cur_h, &cur_w, 0, -1); }
void move_right(void) { try_move_piece(&cur_h, &cur_w, 0,  1); }
int  move_down(void)  { return try_move_piece(&cur_h, &cur_w, 1, 0); }
void drop(void)       { while (try_move_piece(&cur_h, &cur_w, 1, 0)); }

//旋转函数
void rotate_piece(void) {
    //旋转后状态
    int nxt = (cur_rot + 1) % ROTATIONS;
    if (can_place(cur_type, nxt, cur_h, cur_w))
        cur_rot = nxt;
}

//根据消行数增加分数
void add_score_by_lines(int cleared) {
    int add = 0;
    if (cleared == 1)      add = 100;
    else if (cleared == 2) add = 300;
    else if (cleared == 3) add = 500;
    else if (cleared >= 4) add = 800;
    score += add * level;
    total_lines += cleared;
    level = total_lines / 10 + 1;
    update_speed_by_level();
}

//根据等级调整下落速度
void update_speed_by_level(void) {
    int dec = (level - 1) * 90;
    current_drop_speed = DROP_SPEED - dec;
    if (current_drop_speed < 220)
        current_drop_speed = 220;
}

//把当前活动方块固定到棋盘
void lock_piece(void) {
    for (int r = 0; r < PIECE_SIZE; r++)
        for (int c = 0; c < PIECE_SIZE; c++)
            if (shapes[cur_type][cur_rot][r][c])
                board[cur_h + r][cur_w + c] = 1;
}

//检查并清除满行，返回清除的行数
int clear_lines(void) {
    int cleared = 0;
    for (int i = BOARD_H - 1; i >= 0; i--) {
        int full = 1;
        for (int j = 0; j < BOARD_W; j++)
            if (board[i][j] == 0) { full = 0; break; }
        if (full) {
            cleared++;
            for (int y = i; y > 0; y--)
                for (int x = 0; x < BOARD_W; x++)
                    board[y][x] = board[y - 1][x];
            for (int x = 0; x < BOARD_W; x++) board[0][x] = 0;
            i++;
        }
    }
    if (cleared > 0) add_score_by_lines(cleared);
    return cleared;
}

//生成新方块
int spawn_piece(void) {
    cur_type = rand() % TYPES;
    cur_rot = 0;
    cur_h = -2;
    cur_w = (BOARD_W - PIECE_SIZE) / 2;
    return can_place(cur_type, cur_rot, cur_h, cur_w);
}