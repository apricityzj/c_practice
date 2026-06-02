#include "render.h"
#include "game.h"
#include "score.h"
#include <string.h>
#include <raylib.h>



// GetCharPressed()         // 读取文本输入字符（用于名字输入）。
// IsKeyPressed(KEY_*)      // 检测某个按键在当前帧是否被按下。

//BeginDrawing() -> ClearBackground() -> Draw...-> EndDrawing()
// BeginDrawing()           // 开始一帧绘制。
// ClearBackground(color)   // 用指定颜色清空背景。
// DrawText(text, x, y, s,c)// 在窗口绘制文本。
// TextFormat(fmt, ...)     // 生成格式化字符串，常和 DrawText 配合使用。

// DrawRectangleRec(rc,c)   // 按矩形区域绘制图形（方块格子）。
// EndDrawing()             // 结束一帧绘制并提交显示。
// InitWindow(w,h,title)    // 创建窗口。
// SetTargetFPS(fps)       // 设置目标帧率。
// WindowShouldClose()     // 判断窗口是否请求关闭。
// GetFrameTime()          //获取上一帧耗时（秒）。
// CloseWindow()         // 关闭窗口并释放资源。

//重置游戏状态
static void reset_game(void) {
    memset(board, 0, sizeof(board));
    cur_h = 0;
    cur_w = 0;
    cur_type = 0;
    cur_rot = 0;

    score = 0;
    total_lines = 0;
    level = 1;
    //速度
    current_drop_speed = DROP_SPEED;
    update_speed_by_level();
}

//开始游戏，重置状态生成方块
static int start_new_round(void) {
    reset_game();
    //返回是否成功生成第一个方块
    return spawn_piece();
}

//函数输入三个参数：输入名字缓冲区、名字长度指针、缓冲区容量
static void handle_name_input(char *name_buf, int *name_len, int cap) {
    int key = GetCharPressed();
    //循环读取所有按下的字符，直到没有更多输入
    while (key > 0) {
        if (key >= 32 && key <= 126 && *name_len < cap - 1) {
            //将字符添加到名字缓冲区后
            name_buf[*name_len] = (char)key;
            (*name_len)++;
            name_buf[*name_len] = '\0';
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && *name_len > 0) {
        (*name_len)--;
        name_buf[*name_len] = '\0';
    }
}

//绘制排行榜面板
static void draw_rank_panel(void) {
    DrawText("rank", 350, 370, 26, RAYWHITE);

    ScoreNode *cur = rank_get_head();
    if (!cur) {
        DrawText("No records", 350, 405, 20, LIGHTGRAY);
        return;
    }

    int rank = 1;
    int y = 405;
    while (cur && rank <= 3) {
        DrawText(TextFormat("%d. %-8s %d", rank, cur->data.name, cur->data.score), 350, y, 20, LIGHTGRAY);
        cur = cur->next;
        rank++;
        y += 26;
    }
}

//绘制开始界面
static void draw_start_screen(void) {
    BeginDrawing();
    ClearBackground((Color){20, 24, 28, 255});

    DrawText("Tetris", 60, 70, 64, BLUE);
//RAYWHITE
    DrawText("Press Enter to Start", 65, 250, 30, YELLOW);


    DrawText("Keys:", 65, 360, 24, RAYWHITE);
    DrawText("Left/Right: move", 65, 395, 22, LIGHTGRAY);
    DrawText("Up: rotate", 65, 425, 22, LIGHTGRAY);
    DrawText("Down: drop", 65, 455, 22, LIGHTGRAY);
    DrawText("Space: hard drop", 65, 485, 22, LIGHTGRAY);

    draw_rank_panel();
    EndDrawing();
}

//绘制游戏界面
static void draw_board_raylib(int game_over, int score_saved, const char *name_buf) {
    // 格子的大小，棋盘左上角偏移。
    const int cell = 28;
    const int ox = 30;
    const int oy = 30;

    BeginDrawing();
    
    //{R,G,B,A透明}
    ClearBackground((Color){20, 24, 28, 255});

    DrawText("Tetris", ox, 6, 20, RAYWHITE);
    //绘制棋盘方格
    for (int y = 0; y < BOARD_H; y++) {
        for (int x = 0; x < BOARD_W; x++) {
            //方块结构体
            // typedef struct Rectangle {
            // float x;                // Rectangle top-left corner position x
            // float y;                // Rectangle top-left corner position y
            // float width;            // Rectangle width
            // float height;           // Rectangle height
            // } Rectangle;
            Rectangle rc = {(float)(ox + x * cell), (float)(oy + y * cell), (float)(cell - 1), (float)(cell - 1)};
            Color color = board[y][x] ? (Color){80, 210, 255, 255} : (Color){45, 53, 61, 255};
            DrawRectangleRec(rc, color);
        }
    }
    //绘制下落方块
    for (int r = 0; r < PIECE_SIZE; r++) {
        for (int c = 0; c < PIECE_SIZE; c++) {
            //空位跳过
            if (!shapes[cur_type][cur_rot][r][c]) {
                continue;
            }
            //计算方块在棋盘上的坐标
            int y = cur_h + r;
            int x = cur_w + c;
            //越界跳过
            if (y < 0 || y >= BOARD_H || x < 0 || x >= BOARD_W) {
                continue;
            }
            Rectangle rc = {(float)(ox + x * cell), (float)(oy + y * cell), (float)(cell - 1), (float)(cell - 1)};
            DrawRectangleRec(rc, (Color){255, 197, 61, 255});
        }
    }

    DrawText(TextFormat("Score: %d", score), 350, 70, 24, RAYWHITE);
    DrawText(TextFormat("Level: %d", level), 350, 105, 24, RAYWHITE);
    DrawText(TextFormat("Lines: %d", total_lines), 350, 140, 24, RAYWHITE);

    DrawText("Left/Right: move", 350, 220, 20, LIGHTGRAY);
    DrawText("Up: rotate", 350, 250, 20, LIGHTGRAY);
    DrawText("Down: soft drop", 350, 280, 20, LIGHTGRAY);
    DrawText("Space: hard drop", 350, 310, 20, LIGHTGRAY);
    DrawText("Esc: exit", 350, 340, 20, LIGHTGRAY);

    draw_rank_panel();

    //游戏结束界面
    if (game_over) {
        DrawText("GAME OVER", 350, 510, 32, ORANGE);
        if (!score_saved) {
            DrawText("Input name:", 350, 545, 22, RAYWHITE);
            DrawText(TextFormat("%s_", name_buf), 480, 545, 22, YELLOW);
            DrawText("Press Enter to save score", 350, 575, 20, RAYWHITE);
        } else {
            DrawText("Score saved", 350, 545, 22, GREEN);
            DrawText("Press Enter to menu", 350, 575, 20, RAYWHITE);
        }
    }

    EndDrawing();
}

//主游戏循环 
int run_game_raylib(void) {

    const int width = 1640;
    const int height = 1620;

    // 初始化窗口
    InitWindow(width, height, "My Tetris ");
    SetTargetFPS(60);

    //标志位：游戏开始，结束，分数保存
    int started = 0;
    int game_over = 0;
    int score_saved = 0;

    char name_buf[32] = "Player";
    int name_len = 6;
    float drop_ms = 0.0f;

    //主循环 判断窗口是否关闭
    while (!WindowShouldClose()) {
        //如果游戏未开始，显示开始界面，循环等待enter
        if (!started) {
            if (IsKeyPressed(KEY_ESCAPE)) {
                break;
            }
            if (IsKeyPressed(KEY_ENTER)) {
                //重置游戏状态
                start_new_round();
                started = 1;
                game_over = 0;
                score_saved = 0;
                //重置名字输入
                strncpy(name_buf, "Player", sizeof(name_buf) - 1);
                name_buf[sizeof(name_buf) - 1] = '\0';
                name_len = 6;
                drop_ms = 0.0f;
            }
            draw_start_screen();
            continue;
        }
        //游戏进行中
        if (!game_over) {
            if (IsKeyPressed(KEY_ESCAPE)) {
                break;
            }
            if (IsKeyPressed(KEY_LEFT)) move_left();
            if (IsKeyPressed(KEY_RIGHT)) move_right();
            if (IsKeyPressed(KEY_UP)) rotate_piece();
            if (IsKeyPressed(KEY_DOWN)) move_down();
            if (IsKeyPressed(KEY_SPACE)) drop();

            drop_ms += GetFrameTime() * 1000.0f;
            if (drop_ms >= (float)current_drop_speed) {
                drop_ms = 0.0f;
                //执行下落直到无法下落
                if (!move_down()) {
                    lock_piece();
                    //清行
                    clear_lines();
                    if (!spawn_piece()) {
                        //结束
                        game_over = 1;
                    }
                }
            }
        //游戏结束但分数未保存，处理名字输入和保存
        } else if (!score_saved) {
            //读取名字输入
            handle_name_input(name_buf, &name_len, (int)sizeof(name_buf));
            if (IsKeyPressed(KEY_ENTER)) {
                //定义一个玩家并初始化
                Player p;
                memset(&p, 0, sizeof(p));
                //将输入名字复制到玩家结构体中
                strncpy(p.name, name_buf, sizeof(p.name) - 1);
                
                p.score = score;
                p.level = level;
                p.lines = total_lines;

                rank_add(p);
                score_saved = 1;
            }
        //游戏结束且分数已保存，等待enter返回菜单
        } else if (IsKeyPressed(KEY_ENTER)) {
            started = 0;
            strncpy(name_buf, "Player", sizeof(name_buf) - 1);
            name_buf[sizeof(name_buf) - 1] = '\0';
            name_len = 6;
            drop_ms = 0.0f;
        }

        //根据状态绘制界面
        draw_board_raylib(game_over, score_saved, name_buf);
    }

    CloseWindow();
    return 1;

}






























                // if (name_len == 0) {
                //     strncpy(p.name, "Player", sizeof(p.name) - 1);
                // } else {
                                // }

