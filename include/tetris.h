#ifndef __TETRIS_H
#define __TETRIS_H

#include "matrix2d.h"

typedef enum tetris_state {
  TETRIS_STATE_ERROR = -1,
  TETRIS_STATE_EMPTY = 0,
  TETRIS_STATE_FULL = 1,
  TETRIS_STATE_BLOCK_APPENDED,
  TETRIS_STATE_INSUFFICIENT,
  TETRIS_STATE_SLIDING,
} tetris_state;

typedef struct tetris {
  matrix2d *m;
  /// the amount of rows for the matrix
  int16_t row;
  /// the amount of columns for the matrix
  int16_t col;

  /// the blocks status that is currently running
  struct {
    int16_t x;
    int16_t y;
    matrix2d *mat;
  } block;

  tetris_state state;

} tetris;

/// create new tetris
tetris *tetris_new(int16_t r, int16_t c);
// TODO: Working on this one
tetris_state tetris_add_block(tetris *);

/// Helper functions for detecting the current
/// status of the grid and block
/// Checks if the current block can slide down in the grid
bool tetris_state_block_can_slide_down(tetris *);
/// Checks if the current block can slide to the left side
bool tetris_state_block_can_slide_side_left(tetris *);
/// Checks if the current block can slide to the right side
bool tetris_state_block_can_slide_side_right(tetris *);
/// Checks if there is any interception between the tetris grid
/// and block elements
bool tetris_state_block_intercept_grid(tetris *);

bool tetris_block_move_left(tetris *);
bool tetris_block_move_right(tetris *);
bool tetris_block_move_down(tetris *);
bool tetris_block_apply_to_grid(tetris *);

// bool tetris_state_block_clear_current(tetris *);
// bool tetris_state_block_apply_current();
// bool tetris_state_block_slide_down();
// tetris_state tetris_new_block();

// bool teris_save_state();
// void tetris_free(tetris *);

#endif
