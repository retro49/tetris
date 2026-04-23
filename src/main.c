#include <raylib.h>
#include <stdint.h>
#include <stdio.h>

#include "matrix2d.h"
#include "safety.h"
#include "tetris.h"

static const int TETRIS_BLOCK_WIDTH = 20;
static const int TETRIS_BLOCK_HEIGHT = 20;

static int tetris_start_x = 50;
static int tetris_start_y = 50;

static void render_tetris(tetris *t) {
  CHECK_NULL(t, return);
  CHECK_NULL(t->m, return);

  for (int16_t i = 0; i < t->row; i++) {
    element *tetris_row = *(t->m->m + i);
    for (int16_t j = 0; j < t->col; j++) {
      element tetris = *(tetris_row + j);
      DrawRectangleLines(tetris_start_x + (TETRIS_BLOCK_WIDTH * j),
                         tetris_start_y + (TETRIS_BLOCK_HEIGHT * i),
                         TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT, WHITE);

      DrawRectangle(
          tetris_start_x + (TETRIS_BLOCK_WIDTH * j),
          tetris_start_y + (TETRIS_BLOCK_HEIGHT * i), TETRIS_BLOCK_WIDTH,
          TETRIS_BLOCK_HEIGHT,
          (Color){
              .r = (t->color[i][j] & COLOR_BIT_RED) >> COLOR_BIT_SHIFT_RED,
              .g = (t->color[i][j] & COLOR_BIT_GREEN) >> COLOR_BIT_SHIFT_GREEN,
              .b = (t->color[i][j] & COLOR_BIT_BLUE) >> COLOR_BIT_SHIFT_BLUE,
              .a = (t->color[i][j] & COLOR_BIT_ALPHA) >> COLOR_BIT_SHIFT_ALPHA,
          });
      // if (tetris.occupied) {
      //   DrawRectangle(tetris_start_x + (TETRIS_BLOCK_WIDTH * j),
      //                 tetris_start_y + (TETRIS_BLOCK_HEIGHT * i),
      //                 TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT, WHITE);
      // }
    }
  }
}

static void render_block(tetris *t) {
  CHECK_NULL(t, return);
  CHECK_NULL(t->m, return);
  CHECK_NULL(t->block.mat, return);

  for (int16_t i = 0; i < t->block.mat->row; i++) {
    element *block_row = *(t->block.mat->m + i);
    for (int16_t j = 0; j < t->block.mat->col; j++) {
      if ((block_row + j)->occupied) {
        DrawRectangle((tetris_start_x + (t->block.x * TETRIS_BLOCK_WIDTH)) +
                          (TETRIS_BLOCK_WIDTH * j),
                      (tetris_start_y + (t->block.y * TETRIS_BLOCK_HEIGHT)) +
                          (TETRIS_BLOCK_HEIGHT * i),
                      TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT,
                      tetris_get_color_with_code(t->block.kind));
      } else {
        // Color c = tetris_get_color_with_code(t->block.kind);
        // c.a = 0x1f;
        // DrawRectangle((tetris_start_x + (t->block.x * TETRIS_BLOCK_WIDTH)) +
        //                   (TETRIS_BLOCK_WIDTH * j),
        //               (tetris_start_y + (t->block.y * TETRIS_BLOCK_HEIGHT)) +
        //                   (TETRIS_BLOCK_HEIGHT * i),
        //               TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT, c);
      }
    }
  }
}

#include <stdlib.h>
#include <time.h>

int main(int argc, char **argv) {
  // init the random generator
  srand((unsigned int)time(NULL));

  tetris *t = tetris_new(20, 10);
  if (t == NULL) {
    printf("[+] unable to create tetris game");
    return 0;
  }
  tetris_add_block(t);

  InitWindow(600, 500, "Tetris");
  SetTargetFPS(30);
  while (!WindowShouldClose()) {
    if (IsKeyDown(KEY_LEFT)) {
      tetris_block_move_left(t);
    }
    if (IsKeyDown(KEY_RIGHT)) {
      tetris_block_move_right(t);
    }
    if (IsKeyDown(KEY_DOWN)) {
      tetris_block_move_down(t);
    }
    if (IsKeyPressed(KEY_UP)) {
      tetris_rotate_block_clockwise(t);
    }

    if (IsKeyPressed(KEY_ENTER)) {
      tetris_block_apply_to_grid(t);
      tetris_clear_full_row(t);
      tetris_order_rows(t);
      tetris_add_block(t);
    }

    BeginDrawing();
    ClearBackground(BLACK);
    render_tetris(t);
    render_block(t);
    EndDrawing();
  }
  CloseWindow();
}
