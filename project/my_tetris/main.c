#include "render.h"
#include "score.h"
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand((unsigned)time(NULL));
    rank_load_from_file("rank.txt"); 
    int end = run_game_raylib() ? 0 : 1;
    rank_save_to_file("rank.txt");   // 退出时保存并free
    return end;
}