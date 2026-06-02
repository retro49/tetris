#include "../tetris.h"
#include <stdint.h>

#ifndef __TETRIS_CLIENT_GUI_H
#define __TETRIS_CLIENT_GUI_H

#define TETRIS_CLIENT_GUI_STAT_OK 1
#define TETRIS_CLIENT_GUI_STAT_ERR 0

#define GAME_WINDOW_WIDTH 600
#define GAME_WINDOW_HEIGHT 500

#define TETRIS_GAME_ROW 20
#define TETRIS_GAME_COL 10


typedef struct tetris_gui_context {
  struct {
    uint64_t fps_count;
    uint64_t second;
  } state;
} tetris_gui_context;

int gui_start();

void render_tetris(tetris *t);
void render_block(tetris *t);
void render_highlight(tetris *t);
void render_next_block_hint(tetris *t);
void render_score_state(tetris *t);

// const int TETRIS_BLOCK_WIDTH = 20;
// const int TETRIS_BLOCK_HEIGHT = 20;
// 
// const int tetris_start_x = 50;
// const int tetris_start_y = 50;

#define TETRIS_BLOCK_WIDTH 20
#define TETRIS_BLOCK_HEIGHT 20
#define tetris_start_x 50
#define tetris_start_y  50

#endif
