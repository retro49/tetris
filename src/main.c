#include "block_map.h"
#include "matrix2d.h"
#include "safety.h"
#include "tetris.h"

#include <raylib.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GAME_WINDOW_WIDTH 600
#define GAME_WINDOW_HEIGHT 500

#define TETRIS_GAME_ROW 20
#define TETRIS_GAME_COL 10

static const int TETRIS_BLOCK_WIDTH = 20;
static const int TETRIS_BLOCK_HEIGHT = 20;

static int tetris_start_x = 50;
static int tetris_start_y = 50;

static void render_tetris(tetris *t);
static void render_block(tetris *t);
static void render_highlight(tetris *t);
static void render_next_block_hint(tetris *t);
static void render_score_state(tetris *t);

static void render_tetris(tetris *t) {
  CHECK_NULL(t, return);
  CHECK_NULL(t->m, return);

  for (int16_t i = 0; i < t->row; i++) {
    element *tetris_row = *(t->m->m + i);
    for (int16_t j = 0; j < t->col; j++) {
      element tetris = *(tetris_row + j);
      DrawRectangleGradientH(
          tetris_start_x + (TETRIS_BLOCK_WIDTH * j),
          tetris_start_y + (TETRIS_BLOCK_HEIGHT * i), TETRIS_BLOCK_WIDTH,
          TETRIS_BLOCK_HEIGHT,
          (Color){.r = 0x1f, .g = 0x0f, .b = 0xac, .a = 0x5f},
          (Color){.r = 0x0f, .g = 0xaf, .b = 0x0c, .a = 0x9f});

      Color grad_color = (Color){
          .r = (t->color[i][j] & COLOR_BIT_RED) >> COLOR_BIT_SHIFT_RED,
          .g = (t->color[i][j] & COLOR_BIT_GREEN) >> COLOR_BIT_SHIFT_GREEN,
          .b = (t->color[i][j] & COLOR_BIT_BLUE) >> COLOR_BIT_SHIFT_BLUE,
          .a = (t->color[i][j] & COLOR_BIT_ALPHA) >> COLOR_BIT_SHIFT_ALPHA,
      };

      DrawRectangleGradientH(
          tetris_start_x + (TETRIS_BLOCK_WIDTH * j),
          tetris_start_y + (TETRIS_BLOCK_HEIGHT * i), TETRIS_BLOCK_WIDTH,
          TETRIS_BLOCK_HEIGHT,
          (Color){.r = grad_color.r,
                  .g = grad_color.g,
                  .b = grad_color.b,
                  .a = grad_color.a},
          (Color){.r = ((float)grad_color.r) * 0.1 + grad_color.r,
                  .g = ((float)grad_color.g) * 0.1 + grad_color.g,
                  .b = ((float)grad_color.b) * 0.1 + grad_color.b,
                  .a = ((float)grad_color.a)});

      if (tetris.occupied) {
        DrawRectangleLines(tetris_start_x + (TETRIS_BLOCK_WIDTH * j),
                           tetris_start_y + (TETRIS_BLOCK_HEIGHT * i),
                           TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT,
                           (Color){.r = 0x1f, .g = 0x0f, .b = 0x0f, .a = 0xff});
      } else {
        DrawRectangleLines(tetris_start_x + (TETRIS_BLOCK_WIDTH * j),
                           tetris_start_y + (TETRIS_BLOCK_HEIGHT * i),
                           TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT,
                           (Color){.r = 0xff, .g = 0xff, .b = 0xff, .a = 0xff});
      }
    }
  }
}

static void render_block(tetris *t) {
  CHECK_NULL(t, return);
  CHECK_NULL(t->m, return);
  CHECK_NULL(t->block->mat, return);

  Color block_color = tetris_get_color_with_code(t->block->kind);
  block_color.a = 0xdf;

  for (int16_t i = 0; i < t->block->mat->row; i++) {
    element *block_row = *(t->block->mat->m + i);
    for (int16_t j = 0; j < t->block->mat->col; j++) {
      if ((block_row + j)->occupied) {
        DrawRectangleGradientH(
            (tetris_start_x + (t->block->x * TETRIS_BLOCK_WIDTH)) +
                (TETRIS_BLOCK_WIDTH * j),
            (tetris_start_y + (t->block->y * TETRIS_BLOCK_HEIGHT)) +
                (TETRIS_BLOCK_HEIGHT * i),
            TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT,

            (Color){.r = ((float)block_color.r) * 0.6 + block_color.r,
                    .g = ((float)block_color.g) * 0.6 + block_color.g,
                    .b = ((float)block_color.b) * 0.6 + block_color.b,
                    .a = ((float)block_color.a)},
            (Color){.r = block_color.r,
                    .g = block_color.g,
                    .b = block_color.b,
                    .a = block_color.a});

        DrawRectangleLines(
            (tetris_start_x + (t->block->x * TETRIS_BLOCK_WIDTH)) +
                (TETRIS_BLOCK_WIDTH * j),
            (tetris_start_y + (t->block->y * TETRIS_BLOCK_HEIGHT)) +
                (TETRIS_BLOCK_HEIGHT * i),
            TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT, BLACK);
      }
    }
  }
}

static void render_highlight(tetris *t) {

  CHECK_NULL(t, return);
  CHECK_NULL(t->m, return);
  CHECK_NULL(t->block->mat, return);

  int16_t cy = t->block->dropzone;

  Color block_color = tetris_get_color_with_code(t->block->kind);
  block_color.a = 0x8f;

  for (int16_t i = 0; i < t->block->mat->row; i++) {
    element *block_row = *(t->block->mat->m + i);
    for (int16_t j = 0; j < t->block->mat->col; j++) {
      if ((block_row + j)->occupied) {
        DrawRectangleGradientH(
            (tetris_start_x + (t->block->x * TETRIS_BLOCK_WIDTH)) +
                (TETRIS_BLOCK_WIDTH * j),
            (tetris_start_y + (cy * TETRIS_BLOCK_HEIGHT)) +
                (TETRIS_BLOCK_HEIGHT * i),
            TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT,
            (Color){.r = block_color.r,
                    .g = block_color.g,
                    .b = block_color.b,
                    .a = block_color.a},
            (Color){.r = block_color.b,
                    .g = block_color.r,
                    .b = block_color.g,
                    .a = block_color.a});

        DrawRectangleLines(
            (tetris_start_x + (t->block->x * TETRIS_BLOCK_WIDTH)) +
                (TETRIS_BLOCK_WIDTH * j),
            (tetris_start_y + (t->block->y * TETRIS_BLOCK_HEIGHT)) +
                (TETRIS_BLOCK_HEIGHT * i),
            TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT, BLACK);
      }
    }
  }
}

static void render_next_block_hint(tetris *t) {
  CHECK_NULL(t, return);
  CHECK_NULL(t->m, return);
  CHECK_NULL(t->block->mat, return);

  Color block_color = (Color){.r = 0x01, .g = 0x02, .b = 0xaf, .a = 0xff};

  for (int16_t i = 0; i < TETRIS_BLOCK_MAP_DEFAULT_SIZE_ROW; i++) {
    for (int16_t j = 0; j < TETRIS_BLOCK_MAP_DEFAULT_SIZE_COL; j++) {
      if (DEFAULT_TETRIS_MAP[t->next_tetris_block].map[i][j]) {
        DrawRectangle(
            ((tetris_start_x * 2) + (TETRIS_BLOCK_WIDTH * TETRIS_GAME_COL)) +
                (TETRIS_BLOCK_WIDTH * j),
            (tetris_start_y + (TETRIS_BLOCK_HEIGHT)) +
                (TETRIS_BLOCK_HEIGHT * i),
            TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT, WHITE);

        DrawRectangleLines(
            ((tetris_start_x * 2) + (TETRIS_BLOCK_WIDTH * TETRIS_GAME_COL)) +
                (TETRIS_BLOCK_WIDTH * j),
            (tetris_start_y + (TETRIS_BLOCK_HEIGHT)) +
                (TETRIS_BLOCK_HEIGHT * i),
            TETRIS_BLOCK_WIDTH, TETRIS_BLOCK_HEIGHT, RED);
      }
    }
  }
}

static void render_score_state(tetris *t) {
  CHECK_NULL(t, return);
  CHECK_NULL(t->m, return);
  CHECK_NULL(t->block->mat, return);

  DrawText(TextFormat("TOTAL: %d", t->scoring_state.rows_cleaned_total), 450, 200, 14, RED);
}

int main(int argc, char **argv) {
  // init the random generator
  srand((unsigned int)time(NULL));

  tetris *t = tetris_new(TETRIS_GAME_ROW, TETRIS_GAME_COL);
  if (t == NULL) {
    printf("[+] unable to create tetris game");
    return 0;
  }

  tetris_add_block(t);

  InitWindow(GAME_WINDOW_WIDTH, GAME_WINDOW_HEIGHT, "Tetris");
  SetTargetFPS(30);
  while (!WindowShouldClose()) {
    if (IsKeyPressed(KEY_LEFT)) {
      tetris_block_move_left(t);
    }
    if (IsKeyPressed(KEY_RIGHT)) {
      tetris_block_move_right(t);
    }
    if (IsKeyPressed(KEY_DOWN)) {
      tetris_block_move_down(t);
    }
    if (IsKeyPressed(KEY_UP)) {
      tetris_block_rotate_clockwise(t);
    }

    if (IsKeyPressed(KEY_ENTER)) {
      tetris_block_drop_down(t);
      tetris_block_apply_to_grid(t);
      if (tetris_add_block(t) == TETRIS_STATE_FULL) {
        // game over kinda logic...
      }
    }

    tetris_clear_full_row(t);
    tetris_order_rows(t);
    (void)tetris_block_calculate_dropzone(t);

    BeginDrawing();
    ClearBackground(BLACK);

    render_tetris(t);
    render_highlight(t);
    render_block(t);
    render_next_block_hint(t);
    render_score_state(t);

    EndDrawing();
  }
  CloseWindow();
}
