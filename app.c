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

enum {
    DEFAULT_ATTR = 7,
    COLOR_I = 11,
    COLOR_O = 14,
    COLOR_T = 13,
    COLOR_S = 10,
    COLOR_Z = 12,
    COLOR_J = 9,
    COLOR_L = 6
};

int type_colors[TYPES + 1] = {
    DEFAULT_ATTR,
    COLOR_I,
    COLOR_O,
    COLOR_T,
    COLOR_S,
    COLOR_Z,
    COLOR_J,
    COLOR_L
};

int score = 0;
int total_lines = 0;
int level = 1;
int current_drop_speed = DROP_SPEED;

void set_color(int attr) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)attr);
}

void print_colored_block(int value) {
    if (value > 0 && value <= TYPES) {
        set_color(type_colors[value]);
        printf("[]");
        set_color(DEFAULT_ATTR);
    } else {
        set_color(8);
        printf(" .");
        set_color(DEFAULT_ATTR);
    }
}

void update_speed_by_level() {
    int dec = (level - 1) * 90;
    current_drop_speed = DROP_SPEED - dec;
    if (current_drop_speed < 220) {
        current_drop_speed = 220;
    }
}

void move_cursor_home() {
    COORD pos = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void init_console_ui() {
    CONSOLE_CURSOR_INFO cursor = {1, FALSE};
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
    system("title Tetris - Console Edition");
    system("cls");
}

void add_score_by_lines(int cleared) {
    int add = 0;
    if (cleared == 1) add = 100;
    else if (cleared == 2) add = 300;
    else if (cleared == 3) add = 500;
    else if (cleared >= 4) add = 800;

    score += add * level;
    total_lines += cleared;
    level = total_lines / 10 + 1;
    update_speed_by_level();
}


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
                int y = cur_h + r;
                int x = cur_w + c;
                if (y >= 0 && y < BOARD_H && x >= 0 && x < BOARD_W) {
                    temp[y][x] = cur_type + 1;
                }
            }

        }
    }
    // 3. 打印
    move_cursor_home();

    set_color(11);
    printf("==================== TETRIS ====================\n");
    set_color(DEFAULT_ATTR);
    printf("+--------------------+   Score : %d\n", score);

    for(int i = 0; i < BOARD_H; i++){
        printf("|");
        for(int j = 0; j < BOARD_W; j++){
            print_colored_block(temp[i][j]);
        }
        printf("|   ");

        if (i == 1) printf("Lines : %d", total_lines);
        else if (i == 2) printf("Level : %d", level);
        else if (i == 4) printf("Speed : %d ms", current_drop_speed);
        else if (i == 7) printf("Key   : <- -> move");
        else if (i == 8) printf("        Up rotate");
        else if (i == 9) printf("        Down soft drop");
        else if (i == 10) printf("        Space hard drop");
        else if (i == 11) printf("        ESC quit");

        printf("\n");
    }

    printf("+--------------------+\n");
    set_color(8);
    printf("Tips: clear more lines in one drop for higher score bonus.\n");
    set_color(DEFAULT_ATTR);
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

int try_move_piece(int *piece_y, int *piece_x, int dy, int dx) {
    int next_y = *piece_y + dy;
    int next_x = *piece_x + dx;

    if (can_place(cur_type, cur_rot, next_y, next_x)) {
        *piece_y = next_y;
        *piece_x = next_x;
        return 1;
    }
    return 0;
}

void move_left(){
    try_move_piece(&cur_h, &cur_w, 0, -1);
}
void move_right(){
    try_move_piece(&cur_h, &cur_w, 0, 1);
}
int move_down(){
    return try_move_piece(&cur_h, &cur_w, 1, 0);
}

void rotate(){
    int next = (cur_rot + 1) % ROTATIONS;
    if(can_place(cur_type, next, cur_h, cur_w))
    cur_rot = next;
}

void drop(){
    while(try_move_piece(&cur_h, &cur_w, 1, 0));
}

//把当前活动方块固定到棋盘上
void lock_piece(){
    for(int r = 0; r < SIZE; r++){
        for(int c = 0; c <SIZE; c++)
            if(shapes[cur_type][cur_rot][r][c])
            board[cur_h + r][cur_w + c] = cur_type + 1;
    }    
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
        add_score_by_lines(cleared);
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
    init_console_ui();
    update_speed_by_level();

    if (!spawn_piece()) {
        printf("Game Over!\n");
        getchar();
        return 0;
    }

    int running = 1;
    DWORD last_drop_tick = GetTickCount();

    while (running) {
        while (_kbhit()) {
            int key = _getch();
            if(key == 224) {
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
                running = 0;
                break;
            }
        }

        DWORD now = GetTickCount();
        if (now - last_drop_tick >= (DWORD)current_drop_speed) {
            last_drop_tick = now;
            if (!move_down()) {
                lock_piece();
                clear_lines();
                if (!spawn_piece()) {
                    draw_board();
                    set_color(12);
                    printf("\nGame Over! Final Score: %d\n", score);
                    set_color(DEFAULT_ATTR);
                    running = 0;
                }
            }
        }

        draw_board();
        Sleep(16); // 约60FPS
    }

    getchar();
    return 0;
}
