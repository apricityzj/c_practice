#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>
#include <conio.h>

#define BOARD_W 10
#define BOARD_H 20
#define TYPES 7
#define ROTATIONS 4
#define SIZE 4
#define DROP_SPEED 1200  // 毫秒

  /* 方块类型枚举 */
  typedef enum {
      PIECE_I, PIECE_O, PIECE_T, PIECE_S, PIECE_Z, PIECE_J, PIECE_L
  } PieceType;

  /* 玩家信息结构体 */
  typedef struct {
      char name[32];
      int  score;
      int  level;
      int  lines;
  } Player;

  Player current_player = {"", 0, 1, 0};

  int score = 0;              // 当前分数
  int total_lines = 0;        // 累计消行数
  int level = 1;              // 当前等级
  int current_drop_speed = DROP_SPEED;  // 当前下落速度(ms)

// shapes[类型][旋转状态][行][列]
// 每种方块 4 个旋转状态，每个旋转是 4×4 网格，1=有方块 0=空
int shapes[TYPES][ROTATIONS][SIZE][SIZE] = {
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

int board[BOARD_H][BOARD_W] = {0};

int cur_h, cur_w, cur_type, cur_rot;

void draw_board() {
    int temp[BOARD_H][BOARD_W] = {0};

    // 1. 复制已固定的方块
    for(int i = 0; i < BOARD_H; i++){
        for(int j = 0; j < BOARD_W; j++){
            temp[i][j] = board[i][j];
        }
    }
    // 2. 叠加当前活动方块row,column
    for(int r = 0; r < SIZE; r++){
        for(int c = 0; c < SIZE; c++){
            if(shapes[cur_type][cur_rot][r][c]){
                temp[cur_h+r][cur_w+c] = 1;
            }

        }
    }
    // 打印
    system("cls");
    for(int i = 0; i < BOARD_H; i++){
        for(int j = 0; j < BOARD_W; j++){
            if(temp[i][j]){
                printf(" #");
            }else{
                printf(" .");
            }
        }
        printf("\n");
    }
}
// 检查方块(type, rot)放在棋盘(y, x)位置是否合法
// 返回 1=可以放, 0=碰撞
//int shapes[TYPES][ROTATIONS][SIZE][SIZE]
int can_place(int type, int rot, int y, int x){
        for(int r = 0; r < SIZE; r++){
            for(int c = 0; c < SIZE; c++){
                if(shapes[type][rot][r][c]){

                int real_y = y + r;
                int real_x = x + c;
                
                if(real_y >= BOARD_H || real_x < 0 ||real_x >=BOARD_W)
                return 0;

                if(real_y < 0)
                continue;

                if(board[real_y][real_x])
                return 0;
                }
            }
        }
    return 1;
}

void move_left(){
    if(can_place(cur_type, cur_rot, cur_h, cur_w - 1))
    cur_w--;
}
void move_right(){
    if(can_place(cur_type, cur_rot, cur_h, cur_w + 1))
    cur_w++;
}
int move_down(){
    if(can_place(cur_type, cur_rot, cur_h + 1, cur_w)){
        cur_h++;
        return 1;
    }
    return 0;
}

void rotate(){
    int next = (cur_rot + 1) % ROTATIONS;
    if(can_place(cur_type, next, cur_h, cur_w))
    cur_rot = next;
}

void drop(){
    while(can_place(cur_type, cur_rot, cur_h + 1, cur_w))
    cur_h++;
}

//把当前活动方块固定到棋盘上
void lock_piece(){
    for(int r = 0; r < SIZE; r++){
        for(int c = 0; c <SIZE; c++)
            if(shapes[cur_type][cur_rot][r][c])
            board[cur_h + r][cur_w + c] = 1;
    }    
}

void add_score_lines(int cleared) {
    int add = 0;
    if (cleared == 1)      add = 100;       // 消1行
    else if (cleared == 2) add = 300;       // 消2行
    else if (cleared == 3) add = 500;       // 消3行
    else if (cleared >= 4) add = 800;       // 消4行(俄罗斯方块!)

    score += add * level;               // 等级越高分越多
    total_lines += cleared;
    level = total_lines / 10 + 1;       // 每消10行升1级4
    // update_speed_by_level();
}

void speed_level(void) {
    int dec = (level - 1) * 90;
    current_drop_speed = DROP_SPEED - dec;
    if (current_drop_speed < 220)
        current_drop_speed = 220;       // 最快220ms，不至于快到玩不了
}
//检查并清除满行，返回清除的行数
int clear_lines(){
    int cleared = 0;

    for(int i = BOARD_H - 1; i >= 0; i--)
    {
        int full = 1;
        for(int j = 0; j < BOARD_W; j++)
        {
            if(board[i][j] == 0){
                full = 0;
                break;
            }
        }

        //如果i行满了，i行以上往下移
        if(full)
        {
            cleared++;
            //移动i行以上
            for(int y = i; y >0; y--)
            {
                for(int x = 0; x < BOARD_W; x++)
                {
                    board[y][x] = board[y - 1][x];
                }
            }
            //最顶层全放零
            for(int x = 0; x < BOARD_W; x++)
            {
                board[0][x] = 0;
            }
            //因为i行被清除了，所以i行以上都往下移了，所以i行还要再检查一次
            i++;
        }
    }
    if (cleared > 0) {
        add_score_lines(cleared);
    }
    return cleared;
}

//生成方块
int spawn_piece(){
    cur_type = rand() % TYPES;
    cur_rot  = 0;
    cur_h    = -2;
    cur_w    = (BOARD_W - SIZE) / 2;
    return can_place(cur_type, cur_rot, cur_h, cur_w);  
}

//测试
// int main() {
//     // 测试：I 方块旋转0，放在顶部中间
//     cur_type = 0;
//     cur_rot  = 0;
//     cur_h    = 0;
//     cur_w    = 3;

//     draw_board();
//     getchar();  // 按回车退出
//     return 0;
// }


int main() {
    srand((unsigned)time(NULL));

    if (!spawn_piece()) {
        printf("Game Over!\n");
        getchar();
        return 0;
    }

    while (1) {
        draw_board();

        for(int t = 0; t < current_drop_speed / 50; t++)  // 每50ms检查一次输入，直到current_drop_speed时间到
        {
            // 检查输入
            if(_kbhit())
            {
                // 处理输入
                int key = _getch();
                if(key == 224)
                {
                    key = _getch();
                    if(key == 75) // 左箭头
                        move_left();
                    else if(key == 77) // 右箭头
                        move_right();
                    else if(key == 80) // 下箭头
                        move_down();
                    else if(key == 72) // 上箭头
                        rotate();
                }
                else if(key == ' ') // 空格键
                {
                    drop();
                }
                else if(key == 27) // ESC键
                {
                    printf("Game Over!\n");
                    return 0;
                }
            }
            Sleep(10);
        }

        //自动下落
        if (!move_down()) {
            lock_piece();
            clear_lines();
            if (!spawn_piece()) {
                draw_board();
                printf("Game Over!\n");
                break;
            }
        }
    }

    getchar();
    return 0;
}
