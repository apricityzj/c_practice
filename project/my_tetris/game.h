#ifndef GAME_H
#define GAME_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_W 10
#define BOARD_H 20
#define TYPES 7
#define ROTATIONS 4
#define PIECE_SIZE 4
#define DROP_SPEED 1200

// typedef enum {
//     PIECE_I, PIECE_O, PIECE_T, PIECE_S, PIECE_Z, PIECE_J, PIECE_L
// } PieceType;

typedef struct {
    char name[32];
    int  score;
    int  level;
    int  lines;
} Player;

extern int shapes[TYPES][ROTATIONS][PIECE_SIZE][PIECE_SIZE];
extern int board[BOARD_H][BOARD_W];
extern int cur_h, cur_w, cur_type, cur_rot;
extern int score, total_lines, level, current_drop_speed;
extern Player current_player;

void draw_board(void);
int  can_place(int type, int rot, int y, int x);
int  try_move_piece(int *py, int *px, int dy, int dx);
void move_left(void);
void move_right(void);
int  move_down(void);
void drop(void);
void rotate_piece(void);
void add_score_by_lines(int cleared);
void update_speed_by_level(void);
void lock_piece(void);
int  clear_lines(void);
int  spawn_piece(void);

#endif