#include "../tetris.h"

#ifndef __TETRIS_CLIENT_GUI_H
#define __TETRIS_CLIENT_GUI_H

#define TETRIS_CLIENT_GUI_STAT_OK 1
#define TETRIS_CLIENT_GUI_STAT_ERR 0


typedef struct tetris_gui_context {
} tetris_gui_context;

int gui_start();
int gui_end();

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
